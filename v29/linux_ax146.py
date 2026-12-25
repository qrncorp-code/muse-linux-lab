"""Desktop metadata and optional press grant for one AT-SPI window."""
import os,time,json,struct,mmap,tempfile,stat,secrets,sys,select
from pathlib import Path
SIZE=40960
ROW=struct.Struct('<IIiiII256s')
HEADER=struct.Struct('<IIQIIII')
WINDOW=struct.Struct('<IIiiIIIII')
def path(scope='muse'):
 if not scope.isalnum():raise ValueError
 return Path('/run/user')/str(os.getuid())/('linux-ax-'+scope+'.json')
def identity(win):
 pid=win.get_process_id()
 proc=Path('/proc')/str(pid)
 if pid<2 or proc.stat().st_uid!=os.getuid() or not win.path or not win.app.bus_name:raise ValueError
 return [pid,(proc/'stat').read_text().rsplit(')',1)[1].split()[19],win.app.bus_name,win.path]
def grant(win,scope='muse',seconds=1800,*,press=False):
 p=path(scope)
 record=[identity(win),time.monotonic()+seconds,('press:' if press else '')+secrets.token_hex(12)]
 with tempfile.NamedTemporaryFile(dir=p.parent,mode='w',delete=False) as f:
  json.dump(record,f)
 os.replace(f.name,p)
def may_press(auth):
 return bool(auth and isinstance(auth[2],str) and auth[2].startswith('press:'))
def revoke(scope='muse'):
 path(scope).unlink(missing_ok=True)
def permission(scope='muse'):
 try:
  with os.fdopen(os.open(path(scope),os.O_NOFOLLOW|os.O_RDONLY|os.O_NONBLOCK)) as f:
   st=os.fstat(f.fileno())
   if st.st_uid!=os.getuid() or st.st_mode&0o077 or not stat.S_ISREG(st.st_mode) or st.st_size>1024:return
   record=json.load(f)
  who,expiry,token=record
  if len(who)==4 and type(expiry) in (int,float) and time.monotonic()<expiry<=time.monotonic()+1801:return record
 except (OSError,ValueError,TypeError,RecursionError):return

def rect(o,A):
 r=o.get_extents(A.CoordType.SCREEN)
 return (r.x,r.y,r.width,r.height)

class Reader:
 def __init__(self):
  import gi
  gi.require_version('Atspi','2.0')
  from gi.repository import Atspi as A
  from Xlib import display
  self.A=A
  A.set_timeout(250,600)
  self.root=A.get_desktop(0)
  self.d=display.Display()
  self.atom=self.d.intern_atom('_NET_FRAME_EXTENTS')
 def find(self,who):
  for i in range(min(self.root.get_child_count(),160)):
   app=self.root.get_child_at_index(i)
   if not app or app.app.bus_name!=who[2]:continue
   for j in range(min(64,app.get_child_count())):
    win=app.get_child_at_index(j)
    if win and win.path==who[3] and identity(win)==who:return win
  raise ValueError
 def match(self,win,buf,pid):
  from Xlib import Xatom
  seq,count,stamp=struct.unpack_from('<IIQ',buf)
  if not seq or seq&1 or count>500 or not 0<=time.monotonic_ns()-stamp<2500000000:raise ValueError
  target=rect(win,self.A)
  matches=[]
  for i in range(count):
   xid,owner,x,y,w,h,visible,desktop,generation=WINDOW.unpack_from(buf,16+WINDOW.size*i)
   if pid!=owner or not visible or desktop:continue
   prop=self.d.create_resource_object('window',xid).get_full_property(self.atom,Xatom.CARDINAL)
   l,r,t,b=prop.value if prop else (0,0,0,0)
   if target in ((x,y,w,h),(x-l,y-t,w+l+r,h+t+b)):matches.append((pid,xid,generation))
  if struct.unpack_from('<I',buf)[0]!=seq:raise ValueError
  result,=matches
  return result
 def collect(self,who,buf,press=False,targets=None):
  A=self.A
  win=self.find(who)
  match=self.match(win,buf,who[0])
  roles={A.Role.PUSH_BUTTON:1,A.Role.CHECK_BOX:2,A.Role.RADIO_BUTTON:3,A.Role.TOGGLE_BUTTON:4,A.Role.PAGE_TAB:5,A.Role.ENTRY:6,A.Role.TEXT:6,A.Role.COMBO_BOX:7}
  nodes=[];paths=[];todo=[win];limit=time.monotonic()+.45
  for _ in range(400):
   if not todo:break
   if time.monotonic()>limit:raise ValueError
   o=todo.pop()
   if not o or o.app.bus_name!=who[2]:continue
   o.clear_cache()
   state=o.get_state_set()
   role=o.get_role()
   if role==A.Role.PASSWORD_TEXT or not state.contains(A.StateType.SHOWING):continue
   editable=state.contains(A.StateType.EDITABLE)
   if role in roles and (not editable or roles[role]==6):
    # Never query the value, text, name or descendants of editable controls.
    name='' if editable else ' '.join((o.get_name() or '').split())
    if roles[role]==6 and not editable:continue
    if len(name.encode())>255:continue
    x,y,w,h=rect(o,A)
    if not 0<w<65536 or not 0<h<65536:continue
    enabled=int(state.contains(A.StateType.ENABLED))
    if roles[role] in (2,3,4) and state.contains(A.StateType.CHECKED):enabled|=4
    action=None
    if press and enabled&1 and name and roles[role]<=4 and state.contains(A.StateType.SENSITIVE) and 'Action' in o.get_interfaces():
     choices=[i for i in range(min(16,o.get_n_actions())) if o.get_action_name(i) in ('click','press','activate')]
     if len(choices)==1:
      action=(o,choices[0])
      enabled|=2
    if targets is not None:targets.append(action)
    paths.append(o.path)
    nodes.append(ROW.pack(roles[role],enabled,x,y,w,h,name.encode()))
    if len(nodes)>128:raise ValueError
   if editable:continue
   n=o.get_child_count()
   if n>100:raise ValueError
   todo.extend(o.get_child_at_index(j) for j in reversed(range(n)))
  if todo or match!=self.match(win,buf,who[0]):raise ValueError
  return match,paths,b''.join(nodes)

def dispatch(reader,buf,scope,previous,epoch,request):
 import socket
 expected,index,pid,xid,generation,deadline=request
 if not previous or expected!=epoch:return False
 auth,result=previous
 if not may_press(auth) or result[0]!=(pid,xid,generation) or index>=len(result[1]):return False
 with socket.socket(socket.AF_UNIX,socket.SOCK_DGRAM) as guard:
  guard.bind('\0linux-windows-109-'+str(os.getuid()))
  targets=[]
  if permission(scope)!=auth or reader.collect(auth[0],buf,True,targets)!=result:return False
  if not targets[index]:return False
  obj,action=targets[index]
  if permission(scope)!=auth or not 0<deadline-time.monotonic_ns()<=1500000000:return False
  return obj.do_action(action)

def serve(fd,source,scope,channel):
 cmd=mmap.mmap(channel,4096)
 ack=None
 previous=None;reader=None;epoch=0;seq=0
 with mmap.mmap(source,20480,access=mmap.ACCESS_READ) as buf,mmap.mmap(fd,SIZE) as out:
  while True:
   auth=permission(scope)
   result=None
   if auth:
    try:
     if reader is None:reader=Reader()
     result=reader.collect(auth[0],buf,may_press(auth))
     if permission(scope)!=auth:result=None
    except Exception:result=None
   current=(auth,result) if result else None
   if current!=previous:epoch+=1
   previous=current
   match,_,rows=result or ((0,0,0),[],b'')
   seq+=2
   struct.pack_into('<I',out,0,seq-1)
   out[HEADER.size:HEADER.size+128*ROW.size]=rows.ljust(128*ROW.size,b'\0')
   struct.pack_into('<IQIIII',out,4,len(rows)//ROW.size,time.monotonic_ns(),*match,epoch)
   struct.pack_into('<I',out,0,seq)
   if ack is not None:
    struct.pack_into('<I',cmd,24,int(ack))
    struct.pack_into('<I',cmd,0,4)
    ack=None
   until=time.monotonic()+(.25 if auth else .5)
   while time.monotonic()<until:
    if struct.unpack_from('<I',cmd)[0]==2:
     struct.pack_into('<I',cmd,0,3)
     request=struct.unpack_from('<IIIII8xQ',cmd,4)
     try:ack=bool(dispatch(reader,buf,scope,previous,epoch,request))
     except Exception:ack=False
     epoch+=1
     break
    if select.select([sys.stdin],[],[],.025 if may_press(auth) else .1)[0]:return

def connect(source,scope):
 import atexit,subprocess,fcntl
 fd=os.memfd_create('linux-ax',os.MFD_CLOEXEC|os.MFD_ALLOW_SEALING)
 os.ftruncate(fd,SIZE)
 fcntl.fcntl(fd,fcntl.F_ADD_SEALS,fcntl.F_SEAL_SHRINK|fcntl.F_SEAL_GROW|fcntl.F_SEAL_SEAL)
 ro=os.open('/proc/self/fd/'+str(fd),os.O_RDONLY)
 channel=os.memfd_create('linux-ax-action',os.MFD_CLOEXEC|os.MFD_ALLOW_SEALING)
 os.ftruncate(channel,4096)
 fcntl.fcntl(channel,fcntl.F_ADD_SEALS,fcntl.F_SEAL_SHRINK|fcntl.F_SEAL_GROW|fcntl.F_SEAL_SEAL)
 p=subprocess.Popen(['bash','desk','env','-u','NO_AT_BRIDGE','/usr/bin/python3','-I','-c',Path(__file__).read_text(),str(fd),str(source),scope,str(channel)],cwd='..',pass_fds=(fd,source,channel),stdin=subprocess.PIPE)
 os.close(fd)
 def close():
  p.stdin.close()
  try:p.wait(timeout=3)
  except subprocess.TimeoutExpired:p.terminate()
 atexit.register(close)
 return ro,channel
if __name__=='__main__':serve(int(sys.argv[1]),int(sys.argv[2]),sys.argv[3],int(sys.argv[4]))
