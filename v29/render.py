import task78
import desktop75
import time
import threading,struct,subprocess,socket,os,base64
def readn(sock,n):
 data=sock.recv(n,socket.MSG_WAITALL)
 if len(data)!=n:raise EOFError
 return data
receive58=None
prefs73=None
drafts135=None
if os.getenv('MUSE_PROFILE')=='desktop' and os.getenv('MUSE_DESK')=='1':
 from composer135 import Drafts
 try:drafts135=Drafts('/var/lib/muse-linux24/composer135')
 except Exception:print('Browser drafts unavailable',flush=True)
 from prefs73 import Preferences
 try:prefs73=Preferences('/var/lib/muse-linux24/layout73')
 except Exception:print('Browser layout unavailable',flush=True)
def picker66(queue,mode):
 try:
  with open('picker66.py') as f:code=f.read()
  result=subprocess.run(['bash','desk','/usr/bin/python3','-I','-c',code,mode],cwd='..',stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,timeout=300)
  payload=result.stdout if result.returncode==0 and len(result.stdout)<=64*1024*1024 else b''
 except (OSError,subprocess.TimeoutExpired):payload=b''
 queue.put(payload)
def voice138(t,stop):
 q=t['speech138']
 click=t.pop('click75',None)
 now=time.monotonic()
 if t.get('voiceOpen138'):return
 if not t.get('desktop75') or click is None or not 0<=now-click<3 or t.get('busy') or t.get('paste86'):
  q.put(b'');return
 t['voiceOpen138']=True
 def worker():
  payload=b''
  try:
   with subprocess.Popen(['bash','desk','/usr/bin/python3','-I','/usr/local/libexec/voice138.py'],cwd='..',stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,start_new_session=True) as p:
    import signal
    while True:
     try:
      out=p.communicate(timeout=.5)[0]
      if p.returncode==0 and len(out)<=65536:payload=out
      break
     except subprocess.TimeoutExpired:
      if stop.is_set() or time.monotonic()-now>600:
       os.killpg(p.pid,signal.SIGKILL);break
  except OSError:pass
  finally:
   t['voiceOpen138']=False
   q.put(payload)
 threading.Thread(target=worker,daemon=True).start()

def feed(sock,pipe,stop,tracker):
 try:
  import live,select
  early88=False
  verified126=False
  started125=time.monotonic()
  while not stop.is_set():
   if not tracker['results78'].empty():
    pipe.write(struct.pack('<IIB',0xfffffffd,*tracker['results78'].get()));pipe.flush()
   if not tracker['notices'].empty():
    pipe.write(bytes(4)+struct.pack('<BHHI',10,0,0,tracker['notices'].get()));pipe.flush()
   if 'speech138' in tracker and not tracker['speech138'].empty():
    raw=tracker['speech138'].get()
    pipe.write(struct.pack('<II',0xfffffffa,len(raw))+raw);pipe.flush()
   if 'clip86' in tracker and not tracker['clip86'].empty():
    data=tracker['clip86'].get()
    pipe.write(struct.pack('<II',0xfffffffb,len(data))+data);pipe.flush()
    tracker['paste86']=False
    del data
   if not tracker['picks'].empty():
    payload=tracker['picks'].get()
    pipe.write(struct.pack('<II',0xfffffffe,len(payload))+payload);pipe.flush()
    tracker['busy']=False
    del payload
   readable,_,_=select.select([sock,live.events]+([receive58] if receive58 else []),[],[],0.25)
   if stop.is_set():continue
   if (not readable and early88 and verified126 and tracker.get('desktop75') and tracker['next']==7
       and time.monotonic()-started125>=12 and not any(tracker.get(k) for k in ('pending','active84','busy','gesture'))):
    try:live.events.send(b'profile83',socket.MSG_DONTWAIT)
    except OSError:pass
    else:
     print('Startup deferred profile126',flush=True)
     early88=verified126=False
   if not readable:continue
   if receive58 in readable:
    value=receive58.recv(4097)
    if value in (b'\x00profile83',b'\x00check88',b'\x00failed88'):
     if value==b'\x00failed88':early88=verified126=False
     elif tracker.get('desktop75'):
      if value==b'\x00profile83':early88=True
      if value==b'\x00check88' and early88:verified126=True
      settled125=(value==b'\x00check88' and tracker['next']==7 and time.monotonic()-started125>=12
                  and not tracker.get('pending') and not tracker.get('active84') and not tracker.get('busy'))
      if early88 and (settled125 or tracker['next']>=(8 if value==b'\x00check88' else 6)) and not tracker.get('gesture'):
       try:live.events.send(b'profile83',socket.MSG_DONTWAIT)
       except OSError:pass
       else:early88=verified126=False
    elif 0<len(value)<=4096:
     pipe.write(struct.pack('<II',0xffffffff,len(value))+value)
     pipe.flush()
    if sock not in readable and live.events not in readable:continue
   if live.events in readable:
    event=live.events.recv(32778)
    if event==b'idle84' and os.getenv('MUSE_START_ATTEMPT')=='1' and tracker.get('desktop75') and not tracker.get('active84') and tracker['next']==7 and not tracker['pending'] and not tracker['busy'] and not tracker.get('gesture'):
     try:live.events.send(b'retry84',socket.MSG_DONTWAIT)
     except OSError:pass
    if len(event)==9 and event[0] in (2,4):tracker['gesture']=time.monotonic()
    if len(event)==9 and event[0]==4 and int.from_bytes(event[5:],'little')==1:tracker['click75']=time.monotonic()
    if event==bytes([11])+bytes(8) and tracker.get('desktop75'):
     now=time.monotonic()
     if now-tracker.get('last75',0)>1:
      tracker['last75']=now
      desktop75.launch('downloads')
    if len(event)==9 and event[0]==12 and tracker.get('desktop75'):
     if event[5:]==b'\x02\0\0\0' and time.monotonic()-tracker.get('poll80',0)>1:
      tracker['poll80']=time.monotonic()
      node=task78.node80()
      if node:
       pipe.write(struct.pack('<IIB',0xfffffffc,2,len(node))+node);pipe.flush()
       continue
     pipe.write(bytes(4)+event);pipe.flush()
    if event in (bytes([13])+bytes(8),bytes([14])+bytes(8)) and tracker.get('desktop75') and not tracker.get('paste86') and not tracker['busy']:
     tracker['stamp86' if event[0]==13 else 'stamp95']=time.monotonic()
     print('Clipboard86 shortcut',flush=True)
     pipe.write(bytes(4)+event);pipe.flush()
    if event in (bytes([16])+bytes(8),bytes([17])+bytes(8),bytes([18])+bytes(8)) and tracker.get('desktop75'):
     if event[0]==18:
      now=time.monotonic()
      if tracker.get('panel136') or now-tracker.get('at136',-10)<1:continue
      tracker['at136']=tracker['stamp136']=now
     elif event[0]==16:tracker['reply122']=time.monotonic()
     else:
      now=time.monotonic()
      if now-tracker.get('toggle123',0)<.65:continue
      tracker['toggle123']=now
      option=tracker['option123']
      try:option.set(not tracker['auto122'])
      except OSError:
       tracker['notices'].put(6)
       continue
      tracker['auto122']=not tracker['auto122']
     pipe.write(bytes(4)+event);pipe.flush()
    if event==bytes([15])+bytes(8) and tracker.get('desktop75'):
     now=time.monotonic()
     if now-tracker.get('draft96',0)>.75:
      tracker['draft96']=now
      pipe.write(bytes(4)+event);pipe.flush()
    if event==bytes([9])+bytes(8):tracker['copy74']=time.monotonic()
    if (len(event)==9 and event[0] in (2,3,4,5,6,9)) or (9<len(event)<=({7:1025,8:32777}.get(event[0],0)) and int.from_bytes(event[5:9],'little')==len(event)-9):
     pipe.write(bytes(4)+event)
     pipe.flush()
    if sock not in readable:continue
   h=readn(sock,4)
   n,=struct.unpack('<I',h)
   if not 0<n<=4194304:return
   payload=readn(sock,n)
   idx=tracker['next']
   tracker['next']=(idx+1)&0xffffffff
   tracker['pending'].add(idx)
   pipe.write(h+payload)
   pipe.flush()
 except (OSError,EOFError,ValueError):pass
 finally:
  try:pipe.close()
  except OSError:pass
def handle(sock):
 with sock:
  try:
   origin=readn(sock,2048)
   from urllib.parse import urlsplit
   url=urlsplit(origin.split(b'\0')[0].decode('ascii'))
   if url.scheme!='https' or not url.hostname or url.username or url.password or url.query or url.fragment or url.port not in (None,443):return
   header=readn(sock,4)
   n,=struct.unpack('<I',header)
   if n>4194304:return
   scripts=readn(sock,n) if n else b''
   with open('/opt/mac-launcher/Muse.app/Contents/Resources/hatch/index.html','rb') as page:
    html=page.read(65*1024*1024)
   if os.getenv('MUSE_DESK') and url.hostname=='muse.ai' and url.path=='/':
    import hashlib
    from pathlib import Path
    if hashlib.sha256(html).hexdigest()!=Path('hatch62.sha256').read_text().split()[0]:raise ValueError('Unexpected document')
    import catalog88
    html=catalog88.adapt(html)
    import tempfile
    with tempfile.TemporaryDirectory(dir='/run') as private:
     endpoint=private+'/socket'
     with socket.socket(socket.AF_UNIX) as listener:
      listener.bind(endpoint);os.chmod(endpoint,0o666);listener.listen(24)
      helper=open('link57.py').read()+'\nserve57(socket.socket(fileno=int(sys.argv[1])),tunnel57)'
      with subprocess.Popen(['setpriv','--reuid=nobody','--regid=nogroup','--clear-groups','--no-new-privs','/usr/bin/python3','-I','-c',helper,str(listener.fileno())],pass_fds=(listener.fileno(),),env={}) as proxy:
       try:run57(sock,origin,header,scripts,html,dict(os.environ,LINK57=endpoint))
       finally:proxy.terminate()
   else:run57(sock,origin,header,scripts,html,os.environ)
  except (OSError,EOFError):return
def save96(tracker,line):
 reply=line.startswith((b'TEXT122 ',b'AUTO122 '))
 if line.startswith(b'AUTO122 '):
  stamp=time.monotonic()
  if not tracker.get('auto122') or stamp-tracker.get('last122',0)<2:return False
  tracker['last122']=stamp
 else:stamp=tracker.pop('reply122' if reply else 'draft96',None)
 if stamp is None or not 0<=time.monotonic()-stamp<4 or len(line)>87400:return False
 try:
  data=base64.b64decode(line[8:].strip(),validate=True)
  if not data.strip() or len(data)>65536 or any(x<32 and x not in (9,10,13) for x in data):return False
  data.decode('utf8')
  name=time.strftime('Ответ %Y-%m-%d %H-%M-%S.txt' if reply else 'Черновик %Y-%m-%d %H-%M-%S.txt').encode()
  packet=base64.b64encode(name)+b' '+base64.b64encode(data)
  with open('save67.py') as f:code=f.read()
  result=subprocess.run(['bash','desk','/usr/bin/python3','-I','-c',code],cwd='..',input=packet,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=8)
  return result.returncode==0
 except (ValueError,OSError,subprocess.TimeoutExpired):return False

def preview136(tracker,line):
 import re
 stamp=tracker.pop('stamp136',None)
 if not tracker.get('desktop75') or stamp is None or not 0<=time.monotonic()-stamp<3 or tracker.get('panel136'):return
 try:
  if len(line)>23000:raise ValueError
  raw=base64.b64decode(line[8:].strip(),validate=True)
  if not re.fullmatch(r'Linux(?:Button:[0-9a-f]{24}:[0-9a-f]{24}|Field:[0-9a-f]{24}:[0-9a-f]{24}:.{1,4096}|:[0-9a-f]{24})',raw.decode(),re.S) or b'\0' in raw:raise ValueError
 except ValueError:
  tracker['notices'].put(7)
  return
 def panel():
  try:
   with open('picker66.py') as f:code=f.read()
   subprocess.run(['bash','desk','env','-u','NO_AT_BRIDGE','/usr/bin/python3','-I','-c',code,'preview136'],cwd='..',input=raw,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,check=True)
  except (OSError,subprocess.SubprocessError):tracker['notices'].put(8)
  finally:tracker['panel136']=False
 tracker['panel136']=True
 threading.Thread(target=panel,daemon=True).start()

def clipboard74(tracker,line):
 stamp=tracker.pop('copy74',None)
 if not stamp or time.monotonic()-stamp>3 or len(line)>43710:return
 try:
  raw=base64.b64decode(line[7:].strip(),validate=True)
  if not 0<len(raw)<=32768 or b'\0' in raw:return
  raw.decode('utf8')
  with open('clip74.py') as f:code=f.read()
  old=tracker.pop('owner74',None)
  if old:old.stdin.close()
  child=subprocess.Popen(['bash','desk','env','NO_AT_BRIDGE=1','/usr/bin/python3','-I','-c',code],cwd='..',stdin=subprocess.PIPE,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
  tracker['owner74']=child
  child.stdin.write(struct.pack('<I',len(raw))+raw)
  child.stdin.flush()
 except (OSError,ValueError):return

def run57(sock,origin,header,scripts,html,env):
 tracker={'next':0,'pending':set()}
 for attempt in range(3):
  import queue
  tracker['speech138']=queue.SimpleQueue()
  tracker['clip86']=queue.SimpleQueue()
  tracker['stamp86']=None
  tracker['paste86']=False
  tracker['picks']=queue.SimpleQueue()
  tracker['notices']=queue.SimpleQueue()
  tracker['results78']=queue.SimpleQueue()
  tracker['gate78']=threading.Lock()
  tracker['busy']=False
  tracker['gesture']=None
  tracker.pop('copy74',None)
  tracker.pop('click75',None)
  tracker.pop('reply122',None)
  tracker['auto122']=False
  tracker['desktop75']=bool(env.get('LINK57') and env.get('MUSE_DESK')=='1' and origin.rstrip(b'\0')==b'https://muse.ai/')
  if tracker['desktop75']:
   if not attempt and os.getenv('MUSE_PROFILE')=='desktop' and not os.getenv('MUSE_OFFLINE'):
    from start176 import wait_for_gateway
    print('Browser startup native-first' if wait_for_gateway('status24.log') else 'Browser startup bounded-wait',flush=True)
   from linux_options123 import ReplyPreference
   tracker['option123']=ReplyPreference('/var/lib/muse-linux24')
   tracker['auto122']=tracker['option123'].enabled()
  stop=threading.Event()
  rc=once65(sock,origin,header,scripts,html,dict(env,MUSE_INDEX=str(tracker['next'])),stop,tracker)
  if not rc or not env.get('LINK57') or attempt==2:return
  for idx in sorted(tracker['pending']):
   sock.sendall(struct.pack('<IBIB',6,0,idx,2))
  tracker['pending'].clear()
  import live
  while True:
   try:live.events.recv(4097,socket.MSG_DONTWAIT)
   except BlockingIOError:break
  print('Browser recovery',attempt+1,flush=True)
def once65(sock,origin,header,scripts,html,env,stop,tracker):
  try:
   with subprocess.Popen(['bash','isolated'],env=dict(env,MUSE_SAVE_REPLIES='1' if tracker.get('auto122') else '0'),stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL) as p:
    ui=prefs73 if env.get('LINK57') and origin.rstrip(b'\0')==b'https://muse.ai/' else None
    if ui:
     if drafts135:
      import composer135
      html=composer135.adapt(html)
      scripts=drafts135.inject(scripts)
     scripts=ui.inject(scripts)
     header=struct.pack('<I',len(scripts))
     if ui.data:print('Browser layout restored',flush=True)
    p.stdin.write(origin+header+scripts+struct.pack('<I',len(html))+html)
    p.stdin.flush()
    del html,scripts
    t=threading.Thread(target=feed,args=(sock,p.stdin,stop,tracker),daemon=True)
    t.start()
    for line in p.stdout:
     if line.startswith((b'Browser state ',b'Browser subagents ',b'Browser skeleton False',b'Messages action registerDictationComposer',b'Browser connection ')):tracker['active84']=True
     if line.strip() in (b'PICK66 multi',b'PICK66 single') and env.get('LINK57') and not tracker['busy']:
      tracker['busy']=True
      threading.Thread(target=picker66,args=(tracker['picks'],line.split()[1].decode()),daemon=True).start()
     if line.strip() in (b'PICK86',b'NOTE95') and tracker['desktop75'] and not tracker['paste86']:
      note=line.strip()==b'NOTE95'
      stamp=tracker.pop('stamp95' if note else 'stamp86',None)
      if stamp and 0<=time.monotonic()-stamp<3 and not tracker['busy']:
       tracker['paste86']=True
       print('Clipboard86 preview',flush=True)
       threading.Thread(target=picker66,args=(tracker['clip86'],'note' if note else 'clipboard'),daemon=True).start()
      else:tracker['clip86'].put(b'')
      continue
     if line.startswith(b'TASK78 '):
      if tracker['desktop75']:task78.deliver(tracker,line)
      continue
     if line==b'WINDOW107\n':
      if desktop75.panel107(tracker,line):print('Browser Linux panel requested',flush=True)
      continue
     if line.startswith(b'OPEN75 '):
      if tracker['desktop75']:
       url=desktop75.take_link(tracker,line)
       if url:desktop75.launch('link',url)
      continue
     if line.strip()==b'VOICE138':
      voice138(tracker,stop)
      continue
     if line.startswith(b'VIEW136 '):
      preview136(tracker,line)
      continue
     if line.startswith((b'TEXT122 ',b'AUTO122 ')) and tracker['desktop75']:
      tracker['notices'].put(4 if save96(tracker,line) else 5)
      continue
     if line.startswith(b'TURN140 '):
      if ui and line in (b'TURN140 B\n',b'TURN140 F\n',b'TURN140 C\n',b'TURN140 1\n',b'TURN140 2\n',b'TURN140 3\n'):
       print('Browser scenario event',line[8:9].decode(),flush=True)
       desktop75.turn140(tracker,line)
      continue
     if line.startswith(b'DESK125 '):
      desktop75.action125(tracker,line)
      continue
     if line.startswith(b'DRAFT96 ') and tracker['desktop75']:
      tracker['notices'].put(2 if save96(tracker,line) else 3)
      continue
     if line.startswith(b'COPY74 '):
      if env.get('LINK57'):clipboard74(tracker,line)
      continue
     if line.startswith(b'DRAFT135 '):
      if ui and drafts135 and len(line)<300000:print('Browser draft', 'stored' if drafts135.receive(line[9:].strip()) else 'ignored',flush=True)
      continue
     if line.startswith(b'PREF73 '):
      if ui and len(line)<24000:print('Browser layout', 'stored' if ui.receive(line[7:].strip()) else 'ignored',flush=True)
      continue
     if line.startswith(b'PLAY120 ') and env.get('LINK57'):
      clicked=tracker.pop('click75',None)
      if clicked and time.monotonic()-clicked<15 and len(line)<90000500 and tracker.get('desktop75'):
       try:
        with open('player120.py') as f:helper=f.read()
        proc=subprocess.Popen(['bash','desk','/usr/bin/python3','-I','-c',helper],cwd='..',stdin=subprocess.PIPE,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
        threading.Thread(target=proc.communicate,args=(line.split()[2],),daemon=True).start()
        print('Browser Linux video launched',flush=True)
       except (OSError,IndexError):print('Browser video launch failed',flush=True)
      continue
     if line.startswith(b'SAVE67 ') and env.get('LINK57'):
      gesture=tracker.get('gesture')
      tracker['gesture']=None
      if gesture and time.monotonic()-gesture<=30 and len(line)<90000500:
       try:
        with open('save67.py') as f:helper=f.read()
        done=subprocess.run(['bash','desk','/usr/bin/python3','-I','-c',helper],cwd='..',input=line[7:].rstrip(b'\n'),stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=40)
        ok=int(done.returncode==0)
       except (OSError,subprocess.TimeoutExpired):ok=0
       tracker['notices'].put(ok)
       print('Browser saved',ok,flush=True)
      continue
     if line.startswith(b'PIXELS '):
      raw=base64.b64decode(line[7:].strip(),validate=True)
      if len(raw) in (900*628*3,900*628*4):
       from PIL import Image
       im=Image.frombytes('RGB' if len(raw)==900*628*3 else 'RGBA',(900,628),raw)
       import live
       live.publish(im)
       if os.getenv("MUSE_DESK")!="1":im.save('engine-preview.png')
       print("Browser image",im.size,im.getextrema(),flush=True)
     if line.startswith(b'RELAY '):
      try:
       data=base64.b64decode(line[6:].strip(),validate=True)
       if len(data)>=6 and data[0]==0:tracker['pending'].discard(struct.unpack_from('<I',data,1)[0])
       if 0<len(data)<=16384:sock.sendall(struct.pack('<I',len(data))+data)
      except (ValueError,OSError):pass
     if line.startswith((b'Browser ',b'DOM ',b'Messages ',b'Terminated')):print(line[:120].strip().decode(errors='replace'),flush=True)
    stop.set()
    t.join(timeout=2)
    rc=p.wait()
    print('Engine exit',rc,flush=True)
    return rc if not t.is_alive() else 0
  except (OSError,EOFError):return
  finally:desktop75.close140(tracker)
def start():
 tx,rx=socket.socketpair()
 t=threading.Thread(target=handle,args=(rx,))
 t.start()
 return tx
