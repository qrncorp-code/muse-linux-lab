"""Small UTF-8 documents in the selected Linux project."""
import base64,os,stat,hashlib,json
from pathlib import Path
from linux_projects90 import Projects
from save67 import save67
SUFFIXES=('.txt','.md','.markdown')
def token(x):
 return hashlib.sha256(json.dumps(x).encode()).hexdigest()[:32]
def validate(value):
 if not isinstance(value,str) or not value.strip() or len(value.encode())>65536 or any(ord(c)<32 and c not in '\r\n\t' for c in value):raise ValueError
 return value
def valid_name(name,suffixes=SUFFIXES,limit=210):
 if not isinstance(name,str) or not name.casefold().endswith(suffixes) or name!=name.strip() or not name.isprintable() or name.startswith(('.','-')) or '/' in name or chr(92) in name or len(name.encode())>limit:raise ValueError
 return name
def identity(st):
 if not stat.S_ISREG(st.st_mode) or st.st_uid!=os.getuid() or st.st_nlink!=1 or not 0<st.st_size<=65536:raise ValueError
 return [st.st_dev,st.st_ino,st.st_size,st.st_mtime_ns,st.st_ctime_ns]
class Notes:
 suffixes=SUFFIXES
 def __init__(self,project=None):
  self.project=project or Projects()
  self.folder,self.key=self.project.destination()
  self.id=token([str(self.folder),self.key])
 def check(self):
  if self.project.destination()!=(self.folder,self.key):raise ValueError
 def info(self,name,st):
  return dict(name=valid_name(name,self.suffixes,255),size=st.st_size,note_id=token([self.id,name,identity(st)]))
 def list(self,offset=0,query=""):
  if not isinstance(query,str) or len(query)>255:raise ValueError
  query=query.casefold()
  if type(offset)!=int or offset<0:raise ValueError
  rows=[]
  with os.scandir(self.folder) as entries:
   for e in entries:
    try:
     if query not in e.name.casefold():continue
     st=e.stat(follow_symlinks=False)
     rows.append((st.st_mtime_ns,e.name,self.info(e.name,st)))
    except (ValueError,OSError):continue
  self.check()
  return dict(project_id=self.id,project=self.folder.name,total=len(rows),notes=[r[2] for r in sorted(rows,reverse=True)[offset:offset+50]])
 def read(self,name,note_id):
  self.check()
  d=os.open(self.folder,os.O_DIRECTORY|os.O_NOFOLLOW|os.O_RDONLY)
  try:
   st=os.fstat(d)
   if [st.st_dev,st.st_ino]!=self.key:raise ValueError
   with os.fdopen(os.open(valid_name(name,self.suffixes,255),os.O_RDONLY|os.O_NOFOLLOW|os.O_NONBLOCK,dir_fd=d),'rb') as f:
    def verify():
     if self.info(name,os.fstat(f.fileno()))['note_id']!=note_id:raise ValueError
    verify()
    text=validate(f.read(65537).decode('utf-8'))
    verify()
   if self.info(name,os.stat(name,dir_fd=d,follow_symlinks=False))['note_id']!=note_id:raise ValueError
   self.check()
   return text
  finally:os.close(d)
 def save(self,name,text):
  self.check()
  packet=base64.b64encode(valid_name(name,self.suffixes).encode())+b' '+base64.b64encode(validate(text).encode())
  actual=save67(self.folder,packet,self.key)
  info=self.info(actual,(self.folder/actual).lstat())
  if self.read(actual,info['note_id'])!=text:raise ValueError
  return dict(info,verified=True)
