import base64,os,stat,sys,secrets
from pathlib import Path
MAX=64*1024*1024
def save67(directory,packet,expected=None):
 import io
 source=io.BytesIO(packet) if isinstance(packet,(bytes,bytearray,memoryview)) else packet
 code=bytearray()
 while True:
  char=source.read(1)
  if char==b' ':break
  if not char or len(code)>=280:raise ValueError
  code.extend(char)
 name=base64.b64decode(code,validate=True).decode('utf-8')
 if not name.isprintable() or not name.strip() or name[0] in '.-' or '/' in name or chr(92) in name or len(name.encode())>210:raise ValueError
 if expected is None:directory.mkdir(mode=0o700,exist_ok=True)
 d=os.open(directory,os.O_RDONLY|os.O_DIRECTORY|os.O_NOFOLLOW)
 try:
  info=os.fstat(d)
  if expected is not None and expected!=[info.st_dev,info.st_ino]:raise ValueError
  if info.st_uid!=os.getuid() or info.st_mode&0o022:raise ValueError
  ext=Path(name).suffix
  temporary='.partial-'+secrets.token_hex(16)
  fd=os.open(temporary,os.O_CREAT|os.O_EXCL|os.O_WRONLY|os.O_NOFOLLOW,0o600,dir_fd=d)
  try:
   with os.fdopen(fd,'wb') as f:
    total=0
    padded=False
    tail=b''
    while True:
     chunk=source.read(256*1024)
     if not chunk:break
     if padded:raise ValueError
     block=tail+chunk
     end=len(block)//4*4
     tail=block[end:]
     if not end:continue
     data=base64.b64decode(block[:end],validate=True)
     padded=block[end-1]==61
     total+=len(data)
     if total>MAX:raise ValueError
     f.write(data)
    if tail:raise ValueError
    f.flush()
    os.fsync(f.fileno())
   if expected is not None:
    info=directory.lstat()
    if expected!=[info.st_dev,info.st_ino]:raise ValueError
   for i in range(1000):
    path=name
    if i:
     suffix=f' ({i})'+ext
     room=210-len(suffix.encode())
     if room<=0:raise FileExistsError
     stem=Path(name).stem.encode()[:room].decode('utf-8','ignore')
     if not stem:raise FileExistsError
     path=stem+suffix
    try:os.link(temporary,path,src_dir_fd=d,dst_dir_fd=d,follow_symlinks=False)
    except FileExistsError:continue
    return path
   raise FileExistsError
  finally:
   os.unlink(temporary,dir_fd=d)
   os.fsync(d)
 finally:os.close(d)
if __name__=='__main__':
 if os.getuid()==0:raise SystemExit(2)
 from linux_projects90 import Projects
 try:
  directory,expected=Projects().destination()
  save67(directory,sys.stdin.buffer,expected)
 except Exception:raise SystemExit(1)
