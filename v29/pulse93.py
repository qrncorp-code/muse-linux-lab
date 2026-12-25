"""Read only frame counters and selected events. No application input."""
from pathlib import Path
import os,time,re,json
ROOT=Path('/sys/fs/cgroup/system.slice/system-muse24.slice')
OUT=Path('/run/muse-pulse/status.json')
def read_events(text):
 state='unknown';agents=None;api=None
 for line in text.splitlines():
  if line.startswith(('Browser refresh ','Engine exit ','Muse trial status=','Browser recovery ')):
   state='unknown';agents=api=None
  if re.fullmatch(r'Browser state (connected|connecting|offline|idle|waiting|disconnected|error|reconnecting|online)',line):
   state=line.split()[-1];agents=None
  if re.fullmatch(r'Browser subagents [0-9]{1,6}',line):agents=int(line.split()[2])
  if re.fullmatch(r'Browser API [0-9]{1,10} .*',line):api=int(line.split()[2])
 return state,agents,api
SIZE=900*628*4
def consumer103(pids,shared):
 # Match the same frame buffer in the desktop process, never read its pixels.
 for pid in pids:
  p=Path('/proc')/pid
  try:
   if p.stat().st_uid==0 or (p/'comm').read_text().strip()!='python3':continue
   for f in (p/'fd').iterdir():
    if str(f.readlink())!='/memfd:muse-view (deleted)':continue
    st=f.stat()
    if (st.st_dev,st.st_ino)!=shared:continue
    return int(pid),int((p/'io').read_text().split('rchar: ')[1].split()[0])
  except (OSError,IndexError,ValueError):continue
 return None

class Access205:
 # Keep only explicit capability flags. No conversation data in the pulse file.
 def __init__(self):
  self.key=None
  self.reset()
 def reset(self):
  self.values={}
  self.counts={}
 def update(self,f,pid):
  st=os.fstat(f.fileno())
  key=(pid,st.st_dev,st.st_ino)
  if self.key!=key or st.st_size<self.offset:
   self.reset();self.key=key;self.offset=0
  f.seek(self.offset)
  for raw in f:
   if not raw.endswith(b'\n'):break
   self.offset+=len(raw)
   if len(raw)>160:continue
   line=raw[:-1].decode('ascii','replace')
   if line.startswith(('Engine exit ','Muse trial status=','Browser refresh ','Browser recovery ')):
    self.reset();continue
   if line.startswith('Browser extension '):
    self.values['extension']=line=='Browser extension ready'
   m=re.fullmatch(r'Browser init149 node=([01]) authorized=([01]|unknown) gateway=([01])',line)
   if m:
    for k,v in zip(('node','authorization_at_init','gateway'),m.groups()):
     self.values[k]=None if v=='unknown' else v=='1'
   m=re.fullmatch(r'Native143 (AXIsProcessTrusted|CGPreflightScreenCaptureAccess) count=(\d{1,10}) true=(\d{1,10})',line)
   if m:
    k='accessibility' if m[1]=='AXIsProcessTrusted' else 'screen'
    n,y=map(int,m.groups()[1:])
    a,b=self.counts.get(k,(0,0))
    if n<a:a=b=0
    if n==a and y==b:continue
    self.values[k]=(y>b) if n>a and y<=n and y-b in (0,n-a) else None
    self.counts[k]=n,y
  return dict(self.values)
access205=Access205()

def counters():
 units=list(ROOT.glob('muse24@*.service'))
 if len(units)!=1:return None
 c=units[0]
 maps={};frames=None;launcher=None
 pids=(c/'cgroup.procs').read_text().split()
 for pid in pids:
  p=Path('/proc')/pid
  try:
   comm=(p/'comm').read_text().strip()
   if comm in ('map','map179','map196','map197','map200'):
    maps[int(pid)]=int((p/'io').read_text().split('wchar: ')[1].split()[0])
   if comm=='python3' and p.stat().st_uid==0 and not launcher:
    for f in (p/'fd').iterdir():
     if str(f.readlink())!='/memfd:muse-view (deleted)':continue
     with f.open('rb',buffering=0) as h:
      if os.fstat(h.fileno()).st_size==900*628*4+8:
       frames=int.from_bytes(h.read(8),'little')//2
       st=os.fstat(h.fileno());shared=(st.st_dev,st.st_ino)
       launcher=int(pid)
       break
  except (OSError,ValueError,IndexError):continue
 if not launcher:return None
 with open('status24.log','rb') as log:
  flags=access205.update(log,launcher)
  log.seek(max(0,os.fstat(log.fileno()).st_size-524288))
  state,agents,api=read_events(log.read(524288).decode(errors='replace'))
 return launcher,maps,frames,state,agents,api,consumer103(pids,shared),flags
class Pulse:
 def __init__(self):self.pid=None
 def step(self,sample,now):
  if sample is None:
   self.pid=None
   return dict(time=now,mode='waiting')
  pid,maps,frames,state,agents,api=sample[:6]
  client=sample[6] if len(sample)>6 else None
  if self.pid!=pid:
   self.pid=pid
   self.started=self.draw=self.web=now
   self.frames=frames;self.maps=maps
   self.seen=[False,False]
   self.client=client;self.read=None
  if not client or not self.client or self.client[0]!=client[0]:
   self.read=None
  elif client[1]-self.client[1]>=SIZE:
   self.read=now
  self.client=client
  if any(n-self.maps.get(k,n)>=900*628*4 for k,n in maps.items()):
   self.draw=now;self.seen[0]=True
  if frames!=self.frames:
   self.web=now;self.seen[1]=True
  self.maps=maps;self.frames=frames
  draw=int(now-self.draw);web=int(now-self.web)
  read=int(now-self.read) if self.read is not None else None
  if read is not None and read<12 and web<12 and draw>=12:mode='direct'
  elif read is not None and read>=12 and web<12:mode='reader'
  elif not all(self.seen) and now-self.started<60:mode='starting'
  elif draw>=12 and web>=12:mode='both'
  elif draw>=12:mode='display'
  elif web>=12:mode='webkit'
  else:mode='moving'
  return dict(time=now,mode=mode,reader=read,display=draw,webkit=web,state=state,agents=agents,api=api)
def main():
 pulse=Pulse();last=None
 while True:
  try:sample=counters()
  except (OSError,ValueError):sample=None
  now=time.monotonic()
  result=pulse.step(sample,now)
  if sample and len(sample)>7:result["access"]=sample[7]
  key=(result['mode'],result.get('state'))
  if key!=last:
   print('mode=%s state=%s api=%s display=%s webkit=%s'%(*key,result.get('api'),result.get('display'),result.get('webkit')),flush=True)
   last=key
  tmp=OUT.with_suffix('.new')
  tmp.write_text(json.dumps(result))
  os.replace(tmp,OUT)
  time.sleep(2)
if __name__=='__main__':main()
