"""Persistent local workspace selector shared by desktop adapters."""
import os,stat,tempfile,json
from pathlib import Path

class Projects:
 def __init__(self,app='Muse',home=None):
  self.home=Path(home or Path.home())
  self.root=self.home/'Downloads'/self.name(app)
  self.config=self.home/('.'+app+'-project90.json')

 @staticmethod
 def name(value):
  if not isinstance(value,str) or not value or not value.isprintable() or value!=value.strip() or value[0] in '.-' or '/' in value or chr(92) in value or len(value.encode())>120:raise ValueError
  return value

 def verify(self,path,create=False):
  if create:path.mkdir(mode=0o700,exist_ok=True)
  info=path.lstat()
  if not stat.S_ISDIR(info.st_mode) or info.st_uid!=os.getuid() or info.st_mode&0o022:raise ValueError
  return [info.st_dev,info.st_ino]

 def base(self):
  self.verify(self.root.parent,True)
  self.verify(self.root,True)
  return self.root

 def active(self):return self.destination()[0]

 def destination(self):
  root=self.base()
  try:fd=os.open(self.config,os.O_RDONLY|os.O_NOFOLLOW|os.O_NONBLOCK)
  except FileNotFoundError:return root,self.verify(root)
  with os.fdopen(fd,'rb') as f:
   st=os.fstat(fd)
   if not stat.S_ISREG(st.st_mode) or st.st_uid!=os.getuid() or st.st_mode&0o077 or st.st_size>1024:raise ValueError
   try:data=json.loads(f.read(1025))
   except RecursionError:raise ValueError
  if not isinstance(data,dict):raise ValueError
  path=root/self.name(data.get('name'))
  if self.verify(path)!=data.get('identity'):raise ValueError
  return path,data["identity"]

 def choose(self,name):
  root=self.base()
  if name is None:
   self.config.unlink(missing_ok=True)
   path=root
  else:
   path=root/self.name(name)
   identity=self.verify(path,True)
   fd,tmp=tempfile.mkstemp(dir=self.home,prefix='.project90-')
   try:
    with os.fdopen(fd,'w') as out:
     json.dump(dict(name=name,identity=identity),out,ensure_ascii=False)
     out.flush();os.fsync(out.fileno())
    os.replace(tmp,self.config)
   finally:Path(tmp).unlink(missing_ok=True)
  d=os.open(self.home,os.O_RDONLY|os.O_DIRECTORY)
  try:os.fsync(d)
  finally:os.close(d)
  return path

 def existing(self):
  names=[]
  for item in self.base().iterdir():
   try:
    self.verify(item)
    names.append(self.name(item.name))
   except (OSError,ValueError):continue
  return sorted(names,key=str.casefold)
