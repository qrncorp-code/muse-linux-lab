"""Dedicated local application storage. The guest never receives the encryption key."""
import socket,struct,os,tempfile,threading,fcntl
from pathlib import Path
from cryptography.hazmat.primitives.ciphers.aead import AESGCM
LIMIT=1<<20
class Vault:
 def __init__(self,path):
  self.path=Path(path)
  self.path.mkdir(mode=0o700,exist_ok=True)
  self.lock=(self.path/'lock').open('a+b')
  fcntl.flock(self.lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
  self.file=self.path/'profile.aead'
  key=self.path/'local.key'
  if not key.exists() and not self.file.exists():
   self.put(key,AESGCM.generate_key(bit_length=256))
  self.box=AESGCM(key.read_bytes())
  self.context=b'Muse Linux v24/'+self.path.name.encode()
  self.raw=b''
  if self.file.exists():
   data=self.file.read_bytes()
   self.raw=self.box.decrypt(data[:12],data[12:],self.context)
   if not 0<len(self.raw)<=LIMIT: raise ValueError('Invalid profile size')
 def put(self,path,data):
  fd,tmp=tempfile.mkstemp(dir=self.path)
  try:
   with os.fdopen(fd,'wb') as f:
    f.write(data);f.flush();os.fsync(f.fileno())
   os.replace(tmp,path)
   d=os.open(self.path,os.O_DIRECTORY)
   try:os.fsync(d)
   finally:os.close(d)
  finally:Path(tmp).unlink(missing_ok=True)
 def save(self,data):
  if not 0<len(data)<=LIMIT:raise ValueError()
  nonce=os.urandom(12)
  self.put(self.file,nonce+self.box.encrypt(nonce,data,self.context))
  self.raw=data
 def serve(self,s):
  with s,s.makefile('rb') as f:
   while True:
    h=f.read(4)
    if len(h)!=4:return
    n=struct.unpack('<I',h)[0]
    if n>LIMIT:return
    if not n:s.sendall(struct.pack('<I',len(self.raw))+self.raw);continue
    b=f.read(n)
    if len(b)!=n:return
    self.save(b)
    s.sendall(b'Y')
 def start(self):
  a,b=socket.socketpair()
  threading.Thread(target=self.serve,args=(b,),daemon=True).start()
  return a
