"""Local bounded history. Only typed metadata, never application content."""
import fcntl,json,os,re,stat,tempfile
from pathlib import Path
LIMIT=30
def valid(r):
 return (type(r)==dict and set(r)=={'job_id','scenario_id','state','sent','total','finished_utc','confirmed'}
  and all(type(r[k])==str and re.fullmatch('[0-9a-f]{24}',r[k]) for k in ('job_id','scenario_id'))
  and type(r['finished_utc'])==int and 0<r['finished_utc']<4102444800
  and type(r['confirmed'])==bool and r['state'] in ('completed','interrupted','stopped')
  and type(r['sent'])==int and 0<=r['sent']<=20
  and (r['total'] is None or type(r['total'])==int and max(1,r['sent'])<=r['total']<=20))
def folder():
 p=Path.home()/'.local/state/linux-scenario-reports'
 p.mkdir(mode=0o700,parents=True,exist_ok=True)
 st=p.lstat()
 if not stat.S_ISDIR(st.st_mode) or st.st_uid!=os.getuid() or st.st_mode&0o077:raise PermissionError
 return p
def read():
 try:fd=os.open(folder()/'recent.json',os.O_RDONLY|os.O_NOFOLLOW|os.O_NONBLOCK)
 except FileNotFoundError:return []
 with os.fdopen(fd,'rb') as f:
  st=os.fstat(fd)
  if not stat.S_ISREG(st.st_mode) or st.st_uid!=os.getuid() or st.st_mode&0o077 or st.st_size>16384:raise ValueError
  rows=json.loads(f.read(16385))
  if type(rows)!=list or len(rows)>LIMIT or not all(map(valid,rows)):raise ValueError
  return rows
def save(record):
 if not valid(record):raise ValueError
 base=folder()
 d=os.open(base,os.O_DIRECTORY|os.O_RDONLY|os.O_NOFOLLOW)
 try:
  import time
  for attempt in range(51):
   try:fcntl.flock(d,fcntl.LOCK_EX|fcntl.LOCK_NB);break
   except BlockingIOError:
    if attempt==50:raise
    time.sleep(.01)
  rows=[record]+[r for r in read() if r['job_id']!=record['job_id']]
  fd,name=tempfile.mkstemp(dir=base)
  try:
   with os.fdopen(fd,'w') as f:
    json.dump(rows[:LIMIT],f);f.flush();os.fsync(f.fileno())
   os.replace(name,base/'recent.json');os.fsync(d)
  finally:Path(name).unlink(missing_ok=True)
 finally:os.close(d)
