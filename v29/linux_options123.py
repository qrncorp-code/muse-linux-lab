"""Atomic, application-scoped desktop preferences. No conversation content."""
from pathlib import Path
import os,stat,tempfile

class ReplyPreference:
 def __init__(self,root):
  self.root=Path(root)
  self.path=self.root/'save-replies'
 def verify(self):
  st=self.root.lstat()
  if not stat.S_ISDIR(st.st_mode) or st.st_uid!=os.getuid() or st.st_mode&0o077:raise PermissionError
 def enabled(self):
  try:
   self.verify()
   fd=os.open(self.path,os.O_RDONLY|os.O_NOFOLLOW|os.O_NONBLOCK)
   with os.fdopen(fd,'rb') as f:
    st=os.fstat(fd)
    return (stat.S_ISREG(st.st_mode) and st.st_uid==os.getuid() and st.st_nlink==1 and
            not st.st_mode&0o077 and f.read(3)==b'1\n')
  except OSError:return False
 def set(self,value):
  if type(value)!=bool:raise ValueError
  self.verify()
  fd,name=tempfile.mkstemp(dir=self.root,prefix='.reply-')
  try:
   with os.fdopen(fd,'wb') as f:
    f.write(b'1\n' if value else b'0\n')
    f.flush();os.fsync(f.fileno())
   os.replace(name,self.path)
   directory=os.open(self.root,os.O_RDONLY|os.O_DIRECTORY)
   try:os.fsync(directory)
   finally:os.close(directory)
  finally:Path(name).unlink(missing_ok=True)
  if self.enabled()!=value:raise OSError('Preference verification failed')
