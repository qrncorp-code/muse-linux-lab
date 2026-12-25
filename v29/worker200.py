"""Supervise the worker for the selected mode. Only smoke tests use scripted F10."""
import os,sys,subprocess as sp,atexit,signal,re
from pathlib import Path
os.chdir(Path(__file__).resolve().parent)
sp.run(['sha256sum','-c','loader200.sha256'],check=True)
mode=os.environ['MODE179']
assert mode in ('smoke','desktop')
env={k:v for k,v in os.environ.items() if k in ('LANG','PATH','HOME','TZ','LC_ALL')}
env.update(MUSE_DESK='1')
if mode=='desktop':
 os.fstat(98)
 env.update(MODE179=mode,MUSE_PROFILE='desktop',MUSE_START_ATTEMPT=os.environ['MUSE_START_ATTEMPT'])
if mode=='smoke':
 test_path=Path(os.environ['VAULT182'])
 assert test_path.resolve()==test_path and test_path.name=='empty182' and test_path.parent.parent==Path('/tmp')
 assert test_path.is_dir() and test_path.stat().st_uid==0 and not test_path.stat().st_mode&0o077
 env.update(MODE179=mode,MUSE_PROFILE='test',VAULT182=str(test_path))
 display=sp.Popen(['bash','../desk','xvfb-run','-a','-s','-screen 0 1366x768x24 -nolisten tcp','sh','-c','echo "$DISPLAY $XAUTHORITY"; cat >/dev/null'],stdin=sp.PIPE,stdout=sp.PIPE,text=True)
 @atexit.register
 def stop():
  display.stdin.close();display.wait(timeout=6)
 x,a=display.stdout.readline().split()
 assert re.fullmatch(r':[1-9][0-9]{2,}',x) and a.startswith('/tmp/')
 env.update(TEST197='1',SCREEN179=x,AUTH179=a)
 monitor=sp.Popen(['bash','../desk','env','DISPLAY='+x,'XAUTHORITY='+a,'python3','-c','''
import time
from Xlib import X,display,protocol
d=display.Display()
root=d.screen().root
for i in range(180):
 for w in root.query_tree().children:
  if not (w.get_wm_name() or '').startswith('Muse 18.2 - '):continue
  if w.get_attributes().map_state!=X.IsViewable:continue
  print("Private screen: Muse window visible",flush=True)
  time.sleep(6)
  w.send_event(protocol.event.KeyPress(time=X.CurrentTime,root=root,window=w,child=X.NONE,root_x=1,root_y=1,event_x=1,event_y=1,state=0,detail=d.keysym_to_keycode(0xffc7),same_screen=1),event_mask=X.KeyPressMask)
  d.sync()
  raise SystemExit(0)
 time.sleep(.25)
raise SystemExit(1)
'''])
worker=['bash','../desk','env','DPREFIX='+os.environ['TEST_PREFIX170'],'darling','shell','/Volumes/SystemRoot/opt/mac-launcher/muse18-compat/exp/trust-check173']
with sp.Popen(worker,stdin=sp.PIPE,stdout=sp.PIPE,start_new_session=True) as w:
 tx,rx=w.stdin.fileno(),w.stdout.fileno()
 env.update(SEND164=str(tx),RECV164=str(rx))
 cmd=['python3','-u','launch200.py']
 if mode=='smoke':cmd=['timeout','-k','3','65']+cmd
 verified197=False;closed=False;clean=False;stored=False
 try:
  with sp.Popen(cmd,env=env,pass_fds=((tx,rx,98) if mode=="desktop" else (tx,rx)),stdout=sp.PIPE,stderr=sp.STDOUT) as app:
   for line in app.stdout:
    if mode=='desktop':
     sys.stdout.buffer.write(line);sys.stdout.buffer.flush();continue
    hit=re.fullmatch(rb'Vault active=1 restored=([0-9]+) commits=([0-9]+) failed=0',line.strip())
    if hit:
     restored,commits=map(int,hit.groups())
     stored=(restored==0 and commits>0) if os.environ['PASS182']=='1' else restored>0
    verified197|=line.strip()==b'TLV197 reverse=1'
    if line.startswith((b'TLV197 ',b'Vault active=',b'Queue173 ',b'Views=',b'Window closed frames=',b'Exceptions=',b'Muse trial status=',b'Native153 trustError=',b'Native152 SecTrustEvaluateWithError')):
     print(line.decode(errors='replace').strip()[:130],flush=True)
    closed|=bool(re.match(rb'Window closed frames=[1-9]',line))
    clean|=b'broken=0 busy=0 timeouts=0' in line
   result=app.wait()
 finally:
  w.stdin.close()
  try:w.wait(timeout=10)
  except sp.TimeoutExpired:
   os.killpg(w.pid,signal.SIGTERM)
   raise
 if mode=='desktop':sys.exit(result or w.returncode)
 assert monitor.wait(timeout=4)==0 and stored
 if result or w.returncode or not verified197 or not closed or not clean:raise SystemExit(1)
 print('Isolated session and worker closed cleanly')
