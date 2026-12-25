import subprocess as sp,os,sys
os.chdir(os.path.dirname(os.path.abspath(__file__)))
import resource
resource.setrlimit(resource.RLIMIT_CORE,(0,0))
os.environ.pop("PROFILEFD",None)
pfds=(int(os.environ['SEND164']),int(os.environ['RECV164']))
if os.environ.get('MUSE_DESK')!='1':raise RuntimeError('desktop required')
if os.environ.get('MUSE_PROFILE')=='desktop':
 if os.getenv('MODE179')!='desktop' or os.getenv('SCREEN179'):raise RuntimeError('profile mode mismatch')
 os.fstat(98)
elif os.getenv('MUSE_PROFILE')!='test' or os.getenv('MODE179')!='smoke' or not os.getenv('SCREEN179'):
 raise RuntimeError('isolated test required')
mode=os.getenv("MUSE_PROFILE")
if mode:
 from vault24 import Vault
 path={"test":os.getenv("VAULT182"),"desktop":"/var/lib/muse-linux24"}[mode]
 if mode=="desktop" and os.getenv("MUSE_DESK")!="1":raise RuntimeError('Desktop only')
 profile=Vault(path).start()
 pfds+=(profile.fileno(),)
 os.environ["PROFILEFD"]=str(profile.fileno())
os.environ.pop('DEFAULTS137',None)
if mode=='desktop':
 fd137=os.open('/var/lib/muse-linux24/first-run137',os.O_RDWR|os.O_CREAT|os.O_NOFOLLOW,0o600)
 os.environ['DEFAULTS137']=str(fd137)
 pfds+= (fd137,)
import screen179 as screen
screen.configure()
xr,xw=screen.connect()
os.environ.pop('GATEWAY150',None)
os.environ.pop('TCP151',None)
os.environ.pop('COMPARE154',None)
if mode in ('test','desktop') and not os.getenv('MUSE_OFFLINE'):
 import resolver150
 dns150=resolver150.connect()
 import reach194
 fd194=reach194.connect(dns150)
 os.environ['REACH194']=str(fd194)
 pfds+=(fd194,)
 os.environ['GATEWAY150']=str(dns150)
 import transport151
 fd151=transport151.connect(dns150)
 os.environ["TCP151"]=str(fd151)
 import compare154
 fd154=compare154.connect()
 os.environ["COMPARE154"]=str(fd154)
 pfds+=(dns150,fd151,fd154)
os.environ.pop('WINDOWS144',None)
os.environ.pop('AX146FD',None)
os.environ.pop('AX147FD',None)
if mode=='desktop' or os.getenv('TEST144'):
 import windows144
 fd144=windows144.connect()
 if fd144 is not None:
  os.environ['WINDOWS144']=str(fd144)
  pfds+=(fd144,)
  if mode=='desktop' or os.getenv('TEST146'):
   import linux_ax146
   scope146='muse' if mode=='desktop' else os.environ['TEST146']
   fd146,fd147=linux_ax146.connect(fd144,scope146)
   os.environ['AX146FD']=str(fd146)
   os.environ['AX147FD']=str(fd147)
   pfds+=(fd146,fd147)
import socket,atexit
import render
net,other=socket.socketpair()
http=sp.Popen(["setpriv","--reuid=nobody","--regid=nogroup","--clear-groups","--no-new-privs","/usr/bin/python3","-I","-c",open("https.py").read(),str(other.fileno())],env={},pass_fds=(other.fileno(),))
other.close()
atexit.register(http.wait)
atexit.register(net.close)
posts=[]
render.receive58,send58=socket.socketpair(socket.AF_UNIX,socket.SOCK_DGRAM)
send58.setblocking(False)
for i in range(4):
 post,other=socket.socketpair()
 offline=os.getenv("MUSE_OFFLINE")=="1"
 if offline and mode:raise ValueError("Separate diagnostic profile required")
 worker22=sp.Popen(["setpriv","--reuid=nobody","--regid=nogroup","--clear-groups","--no-new-privs","/usr/bin/python3","-I","-c",open("post22.py").read(),str(other.fileno()),"offline" if offline else "online",str(send58.fileno())],env={},pass_fds=(other.fileno(),send58.fileno()))
 other.close()
 atexit.register(worker22.wait)
 atexit.register(post.close)
 posts.append(post.fileno())
from broker153 import receive
with sp.Popen(['bash','desk','env','DPREFIX=/home/desktop/.muse-bootstrap153','timeout','-k','2','0' if os.getenv('MUSE_DESK') else '105','darling','shell','/Volumes/SystemRoot/opt/mac-launcher/muse18-compat/exp/v29-broker155'],cwd='..',stdin=sp.PIPE,stdout=sp.PIPE,bufsize=0) as broker:
 out,inp=broker.stdin,broker.stdout
 try:
  out.write(b'B0123456')
  res=receive(inp,8,10)
  print('Darling bootstrap, iokitd, notification, prefs, prefs agent, WS active, WS, LS:',res,flush=True)
  if not res.startswith(b'BY'):raise RuntimeError('broker failed')
  import struct
  out.write(b"H")
  priority=struct.unpack("<8i",receive(inp,32))
  print("Darling host priority",priority,flush=True)
 except (EOFError,OSError,RuntimeError) as exc:
  print("Native153 bootstrapFailure="+type(exc).__name__,flush=True)
  out.close()
  if broker.poll() is None:
   broker.terminate()
   try:broker.wait(timeout=3)
   except sp.TimeoutExpired:broker.kill()
  raise
 engine=render.start()
 env=dict(os.environ,**{"POSTFD%d"%i:str(fd) for i,fd in enumerate(posts)},ENGINEFD=str(engine.fileno()),NETFD=str(net.fileno()),XREAD=str(xr),XWRITE=str(xw),MUSE_HOST=",".join(map(str,priority)),MUSE_RX=str(inp.fileno()),MUSE_TX=str(out.fileno()))
 try:rc=sp.call(['bash','fast200'],env=env,pass_fds=(*pfds,*posts,engine.fileno(),net.fileno(),xr,xw,out.fileno(),inp.fileno()))
 finally:out.close();engine.close()
sys.exit(rc)
