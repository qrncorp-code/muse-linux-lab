"""Desktop launch requests. Only fixed handlers with typed arguments."""
from urllib.parse import urlsplit
from pathlib import Path
import base64,os,re,subprocess,time,threading

def checked_url(value):
 if not isinstance(value,str) or len(value.encode())>4096 or not value.startswith('https://'):raise ValueError
 if not value.isprintable() or any(c.isspace() for c in value) or '\\' in value:raise ValueError
 parts=urlsplit(value)
 if not parts.hostname or parts.username is not None or parts.port not in (None,443):raise ValueError
 host=parts.hostname.encode('idna').decode('ascii')
 if len(host)>253 or not re.fullmatch(r'(?:[a-zA-Z0-9](?:[a-zA-Z0-9-]{0,61}[a-zA-Z0-9])?\.)+[a-zA-Z]{2,63}',host):raise ValueError
 return parts._replace(netloc=host).geturl()

def take_link(tracker,line):
 stamp=tracker.pop('click75',None)
 if not stamp or not 0<=time.monotonic()-stamp<2.5 or len(line)>5600:return
 try:return checked_url(base64.b64decode(line[7:].strip(),validate=True).decode())
 except (ValueError,UnicodeError):return

def panel107(tracker,line):
 if not tracker.get('desktop75') or line!=b'WINDOW107\n':return False
 stamp=tracker.pop('click75',None)
 now=time.monotonic()
 if stamp is None or not 0<=now-stamp<2.5 or now-tracker.get('panel107',-10)<1:return False
 tracker['panel107']=now
 launch('windows')
 return True

def probe139(notices):
 import json
 result=32
 try:
  reply=subprocess.run(['bash','desk','/usr/local/bin/linux-windows','--probe'],cwd='..',stdout=subprocess.PIPE,timeout=8,check=True)
  data=json.loads(reply.stdout)
  keys=('atspi','x11','project')
  if isinstance(data,dict) and all(type(data.get(k)) is bool for k in keys):
   result=40+sum(1<<i for i,k in enumerate(keys) if data[k])
 except (OSError,ValueError,subprocess.SubprocessError):pass
 notices.put(result)

def feedback207(tracker,child):
 # The only data returned from the local window are four fixed outcomes.
 codes={b'ON207\n':48,b'OFF207\n':49,b'UNKNOWN207\n':50,b'CANCEL207\n':51}
 try:
  with child.stdout as stream:
   while True:
    line=stream.readline(32)
    if not line or tracker.get('after140') is not child:return
    if line not in codes:return
    tracker['notices'].put(codes[line])
 except OSError:pass
 finally:child.wait()

def action125(tracker,line):
 kind={b'DESK125 screen209\n':'screen209',b'DESK125 access209\n':'access209',b'DESK125 linuxReadiness207\n':'readiness',b'DESK125 linuxAfter140\n':'after',b'DESK125 linuxProbe139\n':'probe',b'DESK125 linuxProject125\n':'project',b'DESK125 linuxFolder125\n':'downloads',b'DESK125 linuxWindows125\n':'windows'}.get(line)
 if not kind or not tracker.get('desktop75'):return False
 stamp=tracker.pop('click75',None)
 now=time.monotonic()
 if stamp is None or not 0<=now-stamp<2.5 or now-tracker.get('last125',-10)<1:return False
 tracker['last125']=now
 if kind=='after':
  close140(tracker)
  try:
   child=subprocess.Popen(['bash','desk','env','-u','NO_AT_BRIDGE','/usr/bin/python3','-I','-c',Path('picker66.py').read_text(),'after140','feedback207'],cwd='..',stdin=subprocess.PIPE,stdout=subprocess.PIPE,bufsize=0)
   tracker['after140']=child
   os.set_blocking(child.stdin.fileno(),False)
   threading.Thread(target=feedback207,args=(tracker,child),daemon=True).start()
  except OSError:tracker['notices'].put(8)
 elif kind=='probe':
  if now-tracker.get('probe139',-10)<9:return False
  tracker['probe139']=now
  tracker['notices'].put(33)
  threading.Thread(target=probe139,args=(tracker['notices'],),daemon=True).start()
 else:launch(kind)
 return True

def command(kind,value):
 if kind=='project' and value=='':return ['/usr/local/bin/linux-project-notes']
 if kind in ('screen209','access209') and value=='':return ['/usr/local/bin/linux-windows','--'+kind]
 if kind=='readiness' and value=='':return ['/usr/local/bin/linux-windows','--readiness']
 if kind=='windows' and value=='':return ['/usr/local/bin/linux-windows']
 if kind=='link':return ['/usr/bin/google-chrome-stable',checked_url(value)]
 if kind=='downloads' and not value:return ['/usr/bin/thunar',str(Path.home()/'Downloads'/'Muse')]
 raise ValueError

def launch(kind,value=''):
 # Separate service so closing the viewer cannot kill a running browser.
 def worker():
  code=Path('desktop75.py').read_text()
  args=['systemd-run','--quiet','--wait','--collect','--pipe','--uid=desktop','-p','Wants=user-runtime-dir@1000.service','-p','After=user-runtime-dir@1000.service','-E','XDG_RUNTIME_DIR=/run/user/1000','-p','LimitCORE=0','-E','DISPLAY=:1','-E','HOME=/home/desktop','-E','XAUTHORITY=/home/desktop/.Xauthority','/usr/bin/python3','-I','-c',code,kind]
  result=subprocess.run(args,input=value.encode(),stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  if result.returncode:print('Browser desktop launch-failed',flush=True)
 threading.Thread(target=worker,daemon=True).start()

if __name__=='__main__':
 import sys
 if os.getuid()==0:raise SystemExit(2)
 args=command(sys.argv[1],sys.stdin.buffer.read(4097).decode())
 if sys.argv[1]=='downloads':
  from linux_projects90 import Projects
  try:args[-1]=str(Projects().active())
  except (OSError,ValueError):args[-1]=str(Projects().base())
 os.chdir(Path.home())
 os.execv(args[0],args)

def close140(tracker):
 child=tracker.pop('after140',None)
 if child:child.stdin.close()

def turn140(tracker,line):
 child=tracker.get('after140')
 if child and line in (b'TURN140 B\n',b'TURN140 F\n',b'TURN140 C\n',b'TURN140 1\n',b'TURN140 2\n',b'TURN140 3\n'):
  try:os.write(child.stdin.fileno(),line[8:9])
  except OSError:close140(tracker)
