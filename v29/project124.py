#!/usr/bin/python3 -I
"""One temporary project window. Small local text files."""
import hashlib,re,fcntl,stat,sqlite3
from contextlib import closing,contextmanager
from cryptography.fernet import Fernet,InvalidToken
from linux_notes118 import validate,valid_name
import os,sys,time,subprocess,json,secrets,threading
from http.server import BaseHTTPRequestHandler,ThreadingHTTPServer
from linux_notes118 import Notes as BaseNotes,Projects
class Notes(BaseNotes):
 suffixes=BaseNotes.suffixes+(".csv",".tsv",".json")
from pathlib import Path
class ChangedSource(ValueError):pass
class ChangedCopy(ValueError):pass
class Uncertain(ValueError):pass
class Session(ThreadingHTTPServer):
 def __init__(self,notes,seconds=1800):
  super().__init__(('127.0.0.1',0),Handler)
  self.notes=notes
  self.key=secrets.token_urlsafe(32)
  self.host='127.0.0.1:'+str(self.server_port)
  self.origin='http://'+self.host
  self.end=time.monotonic()+seconds
  self.lock=threading.Lock()
  self.writes=0
  self.slot=secrets.token_hex(16)
  self.sequence=0
  self.page=Path(__file__).resolve().with_name("project124.html").read_bytes()
  self.timeout=1
 def get_request(self):
  c,a=super().get_request();c.settimeout(5);return c,a
 def run(self):
  while self.end>time.monotonic():self.handle_request()
 def sources(self,q):
  refs=q.get('sources',[])
  if not isinstance(refs,list) or len(refs)>9:raise ValueError
  docs=[]
  for ref in refs:
   if not isinstance(ref,dict) or not isinstance(ref.get('name'),str) or not isinstance(ref.get('id'),str):raise ValueError
   try:text=self.notes.read(ref['name'],ref['id'])
   except (ValueError,OSError):raise ChangedSource
   docs.append(dict(name=ref['name'],text=text))
  return docs
 def act(self,q):
  with self.lock:
   if self.end<=time.monotonic():raise ValueError
   if q=={'action':'close'}:
    self.end=0;return {}
   self.notes.check()
   if q.get('action') in ('draft-put','draft-list','draft-get','draft-delete'):
    return self.drafts(q)
   if q.get('action')=='list':
    offset=q.get('offset',0)
    if type(offset)!=int or not 0<=offset<=1000000:raise ValueError
    return self.notes.list(offset,q.get("query",""))
   if q.get('action')=='read':
    return {'text':self.notes.read(q['name'],q['id'])}
   if q.get('action')=='compare':
    if not 1<=len(q['sources'])<=8:raise ValueError
    return {'docs':self.sources(q)}
   if q.get('action')=='save':
    if 'request_id' in q:return self.durable(q)
    if self.writes>=100:raise ValueError
    self.sources(q)
    result=self.notes.save(q['name'],q['text'])
    self.writes+=1
    return result
   raise ValueError
 def durable(self,q):
  rid=q['request_id']
  if not isinstance(rid,str) or not re.fullmatch('[0-9a-f]{32}',rid):raise ValueError
  validate(q['text']);valid_name(q['name'],self.notes.suffixes)
  digest=hashlib.sha256(json.dumps(q,sort_keys=True).encode()).digest()
  with self.database() as (db,fd,now):
    key=(self.notes.id,rid)
    old=db.execute('SELECT digest,result FROM receipts WHERE project=? AND id=?',key).fetchone()
    if old:
     if digest!=old[0]:raise ValueError
     if old[1] is None:raise Uncertain
     result=json.loads(old[1])
     try:text=self.notes.read(result['name'],result['note_id'])
     except (OSError,ValueError):raise ChangedCopy
     if text!=q['text']:raise ChangedCopy
     return dict(result,replayed=True)
    if self.writes>=100 or time.monotonic()>=self.end:raise ValueError
    self.sources(q)
    db.execute('INSERT INTO receipts VALUES(?,?,?,?,NULL)',(*key,digest,now))
    result=self.notes.save(q['name'],q['text'])
    self.writes+=1
    db.execute('UPDATE receipts SET result=? WHERE project=? AND id=?',(json.dumps(result),*key))
    return result
 @contextmanager
 def database(self):
  folder=self.notes.project.home/'.linux-project-receipts'
  folder.mkdir(mode=0o700,exist_ok=True)
  fd=os.open(folder,os.O_DIRECTORY|os.O_NOFOLLOW|os.O_RDONLY)
  try:
   st=os.fstat(fd)
   if st.st_uid!=os.getuid() or st.st_mode&0o077:raise ValueError
   # Serialise sessions sharing the same project. A crash releases the lock.
   fcntl.flock(fd,fcntl.LOCK_EX)
   self.notes.check()
   path=f'/proc/self/fd/{fd}/receipts.db'
   dbfd=os.open(path,os.O_CREAT|os.O_RDWR|os.O_NOFOLLOW|os.O_NONBLOCK,0o600)
   try:
    info=os.fstat(dbfd)
    if not stat.S_ISREG(info.st_mode) or info.st_nlink!=1 or info.st_uid!=os.getuid() or info.st_mode&0o077:raise ValueError
   finally:os.close(dbfd)
   with closing(sqlite3.connect(path,isolation_level=None)) as db:
    db.execute('PRAGMA synchronous=FULL')
    db.execute('CREATE TABLE IF NOT EXISTS receipts(project TEXT,id TEXT,digest BLOB,stamp INTEGER,result TEXT,PRIMARY KEY(project,id))')
    now=int(time.time())
    db.execute('DELETE FROM receipts WHERE stamp<?',(now-7*86400,))
    db.execute('CREATE TABLE IF NOT EXISTS drafts(project TEXT,slot TEXT,stamp INTEGER,body BLOB,PRIMARY KEY(project,slot))')
    db.execute('DELETE FROM drafts WHERE stamp<=?',(now-86400,))
    yield db,fd,now
  finally:os.close(fd)
 def draft_cipher(self,fd):
  flags=os.O_NOFOLLOW|os.O_NONBLOCK
  try:k=os.open('draft.key',os.O_RDONLY|flags,dir_fd=fd)
  except FileNotFoundError:
   k=os.open('draft.key',os.O_CREAT|os.O_EXCL|os.O_RDWR|flags,0o600,dir_fd=fd)
   with os.fdopen(k,'wb') as out:
    key=Fernet.generate_key()
    out.write(key);out.flush();os.fsync(out.fileno())
   os.fsync(fd)
   return Fernet(key)
  with os.fdopen(k,'rb') as f:
   st=os.fstat(k)
   if not stat.S_ISREG(st.st_mode) or st.st_uid!=os.getuid() or st.st_mode&0o077 or st.st_nlink!=1:raise ValueError
   return Fernet(f.read(45))
 def drafts(self,q):
  with self.database() as (db,fd,now):
   pid=self.notes.id
   action=q['action']
   if action=='draft-put':
    seq=q['seq']
    if type(seq)!=int or seq<=self.sequence:raise ValueError
    data=q['data']
    if data is None:
     db.execute('DELETE FROM drafts WHERE project=? AND slot=?',(pid,self.slot))
    else:
     if not isinstance(data,dict) or data.get('project')!=pid or data.get('version')!=1:raise ValueError
     validate(data['text'])
     if not isinstance(data['name'],str) or len(data['name'].encode())>210:raise ValueError
     raw=json.dumps([self.slot,data],ensure_ascii=False).encode()
     if len(raw)>160000:raise ValueError
     encrypted=self.draft_cipher(fd).encrypt(raw)
     db.execute('INSERT OR REPLACE INTO drafts VALUES(?,?,?,?)',(pid,self.slot,now,encrypted))
    self.sequence=seq
    return {'saved':data is not None}
   if action=='draft-list':
    items=[]
    for k,t,body in db.execute('SELECT slot,stamp,body FROM drafts WHERE project=? AND slot!=? ORDER BY stamp DESC LIMIT 50',(pid,self.slot)):
     try:
      saved,data=json.loads(self.draft_cipher(fd).decrypt(body,ttl=86400))
      if saved!=k or data.get('project')!=pid:continue
     except (InvalidToken,ValueError):continue
     items.append(dict(slot=k,stamp=t,name=data['name'],revision=hashlib.sha256(body).hexdigest()))
    return {'items':items}
   slot=q['slot']
   if not isinstance(slot,str) or not re.fullmatch('[0-9a-f]{32}',slot):raise ValueError
   row=db.execute('SELECT body FROM drafts WHERE project=? AND slot=?',(pid,slot)).fetchone()
   if not row:raise ValueError
   if q.get('revision')!=hashlib.sha256(row[0]).hexdigest():raise ChangedSource
   if action=='draft-delete':
    db.execute('DELETE FROM drafts WHERE project=? AND slot=?',(pid,slot))
    return {}
   try:k,data=json.loads(self.draft_cipher(fd).decrypt(row[0],ttl=86400))
   except InvalidToken:raise ValueError
   if k!=slot or data.get('project')!=pid:raise ValueError
   return data
class Handler(BaseHTTPRequestHandler):
 def log_message(self,*a):pass
 def reply(self,status,data,kind='application/json'):
  self.send_response(status)
  for k,v in [('Content-Type',kind+'; charset=utf-8'),('Content-Length',str(len(data))),('Cache-Control','no-store'),('Referrer-Policy','no-referrer'),('X-Content-Type-Options','nosniff'),('Content-Security-Policy',"default-src 'none'; frame-ancestors 'none'; connect-src 'self'; style-src 'unsafe-inline'; script-src 'unsafe-inline'; base-uri 'none'; form-action 'none'")]:self.send_header(k,v)
  self.end_headers();self.wfile.write(data)
 def do_GET(self):
  if self.path!='/' or self.headers.get('Host')!=self.server.host:return self.reply(404,b'{}')
  self.reply(200,self.server.page,'text/html')
 def do_POST(self):
  h=self.headers;s=self.server
  if (self.path!='/notes' or h.get('Host')!=s.host or h.get('Origin')!=s.origin or
      h.get('Content-Type')!='application/json' or not secrets.compare_digest(h.get('X-Project','').encode(),s.key.encode())):
   return self.reply(403,b'{}')
  try:
   size=int(h.get('Content-Length','0'))
   if not 0<size<=400000:raise ValueError
   q=json.loads(self.rfile.read(size))
   if not isinstance(q,dict):raise ValueError
   result=s.act(q)
  except (Uncertain,sqlite3.Error):return self.reply(503,b'{}')
  except ChangedCopy:return self.reply(410,b'{}')
  except ChangedSource:return self.reply(412,b'{}')
  except (ValueError,TypeError,KeyError,OSError,RecursionError,OverflowError):return self.reply(409,b'{}')
  try:self.reply(200,json.dumps(result).encode())
  except (BrokenPipeError,ConnectionResetError):pass
if __name__=='__main__':
 if not os.getuid():sys.exit('Use the desktop account')
 with Session(Notes(Projects(sys.argv[1] if len(sys.argv)==2 else 'Muse'))) as session:
  subprocess.Popen(['/usr/bin/google-chrome-stable',session.origin+'/#'+session.key],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  session.run()
