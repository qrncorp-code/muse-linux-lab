import os
desk=['bash','desk']
if os.environ.get('SCREEN179'):
 desk+=['env','DISPLAY='+os.environ['SCREEN179'],'XAUTHORITY='+os.environ['AUTH179']]
import re,subprocess,os
def configure():
 os.environ.pop('MUSE_SCREEN',None)
 try:
  text=subprocess.check_output(desk+['env','LC_ALL=C','xdpyinfo'],cwd='..',text=True,timeout=4)
  root=int(re.search(r'root window id:\s*(0x[\da-f]+)',text)[1],16)
  dims=re.search(r'dimensions:\s*(\d+)x(\d+) pixels \((\d+)x(\d+) millimeters\)',text).groups()
  os.environ['MUSE_SCREEN']=' '.join([str(root),*dims])
  print('X11 display',*dims,flush=True)
 except (OSError,TypeError,subprocess.SubprocessError):
  print('No X11 display',flush=True)

def connect():
 import atexit
 from pathlib import Path
 os.environ.pop('MUSE_XID',None)
 if 'MUSE_SCREEN' not in os.environ:return
 import live
 reader=os.open(f"/proc/self/fd/{live.fd}",os.O_RDONLY)
 client=subprocess.Popen(desk+['python3','-c',Path('xclient.py').read_text(),str(reader),str(live.send_events.fileno())]+(['desk'] if os.getenv('MUSE_DESK')=='1' else []),pass_fds=(reader,live.send_events.fileno()),cwd='..',stdin=subprocess.PIPE,stdout=subprocess.PIPE)
 os.close(reader)
 def close():
  client.stdin.close()
  client.wait(timeout=5)
 atexit.register(close)
 xid=int(client.stdout.readline())
 if xid>0:
  print('X11 client token',xid,flush=True)
  os.environ['MUSE_XID']=str(xid)
  return (client.stdout.fileno(),client.stdin.fileno())
 raise RuntimeError("X display unavailable")
