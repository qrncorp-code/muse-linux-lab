"""Same-user X11 window metadata. No window titles, inputs or image data."""
import os,sys,struct,time
SIZE=20480
ROW=struct.Struct('<IIiiIIIII')
def connect():
 import atexit,fcntl,subprocess
 from pathlib import Path
 fd=os.memfd_create('desktop-window-metadata',os.MFD_ALLOW_SEALING|os.MFD_CLOEXEC)
 os.ftruncate(fd,SIZE)
 fcntl.fcntl(fd,fcntl.F_ADD_SEALS,fcntl.F_SEAL_SHRINK|fcntl.F_SEAL_GROW|fcntl.F_SEAL_SEAL)
 reader=os.open('/proc/self/fd/'+str(fd),os.O_RDONLY)
 with open('windows144.py') as source:
  p=subprocess.Popen(['bash','desk','/usr/bin/python3','-I','-c',source.read(),str(fd),os.environ['MUSE_XID']],cwd='..',pass_fds=(fd,),stdin=subprocess.PIPE,stdout=subprocess.PIPE)
 os.close(fd)
 def close():
  p.stdin.close()
  try:p.wait(timeout=3)
  except subprocess.TimeoutExpired:p.terminate()
 atexit.register(close)
 import select
 if select.select([p.stdout],[],[],4)[0] and p.stdout.readline()==b'ready\n':
  return reader
 os.close(reader)
 close()
 return None

class Windows:
 def __init__(self,pix):
  from Xlib import display,error
  self.d=display.Display()
  self.root=self.d.screen().root
  self.own=self.pid(pix) if pix else None
  self.identities={}
  self.generation=0
  self.stack=self.d.intern_atom('_NET_CLIENT_LIST_STACKING')
  self.kind=self.d.intern_atom('_NET_WM_WINDOW_TYPE')
  self.desktop=self.d.intern_atom('_NET_WM_WINDOW_TYPE_DESKTOP')
 def pid(self,x):
  ids=self.d.res_query_client_ids([dict(client=x,mask=2)]).ids
  if len(ids)==1 and len(ids[0].value)==1:
   pid=ids[0].value[0]
   if pid>1 and os.stat('/proc/%d'%pid).st_uid==os.getuid():return pid
 def snapshot(self):
  from Xlib import X,Xatom,error
  prop=self.root.get_full_property(self.stack,Xatom.WINDOW)
  if prop is None:prop=self.root.get_full_property(self.d.intern_atom("_NET_CLIENT_LIST"),Xatom.WINDOW)
  if prop is None or len(prop.value)>500:raise ValueError
  rows=[];current={}
  for x in reversed(prop.value):
   try:
    pid=self.pid(x)
    if not pid:continue
    w=self.d.create_resource_object('window',x)
    g=w.get_geometry()
    loc=self.root.translate_coords(w,0,0)
    visible=w.get_attributes().map_state==X.IsViewable
    kinds=w.get_full_property(self.kind,Xatom.ATOM)
    desktop=bool(kinds and self.desktop in kinds.value)
    key=(x,pid)
    if key not in self.identities:self.generation+=1
    current[key]=self.identities.get(key,self.generation)
    rows.append(ROW.pack(x,0 if pid==self.own else pid,loc.x,loc.y,g.width,g.height,visible,desktop,current[key]))
   except (error.XError,OSError):continue
  self.identities=current
  return struct.pack('<IQ',len(rows),time.monotonic_ns())+b''.join(rows)

def serve(fd,pix):
 import select,mmap
 windows=Windows(pix)
 seq=0
 with mmap.mmap(fd,SIZE) as buf:
  while True:
   try:data=windows.snapshot()
   except ValueError:data=None
   if data is not None:
    seq+=2
    struct.pack_into('<I',buf,0,seq-1)
    buf[4:4+len(data)]=data
    struct.pack_into('<I',buf,0,seq)
    if seq==2:print('ready',flush=True)
   if select.select([sys.stdin],[],[],0.6)[0]:return
if __name__=='__main__':serve(int(sys.argv[1]),int(sys.argv[2]))
