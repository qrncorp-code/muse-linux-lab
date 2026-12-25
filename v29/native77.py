#!/usr/bin/python3 -I
"""Local Linux companion for Muse's Chrome extension. No web or shell endpoint."""
import json,os,sys,time,struct,subprocess,tempfile,stat
from pathlib import Path

EXT='jnakhhjmpmoohbjgfccbccfoifnmbdjd'
ORIGIN='chrome-extension://'+EXT+'/'
LAUNCH='/usr/local/bin/muse24-open'
STATES=('ready','connecting','unavailable','signed_out')
def read_frame(stream):
 header=stream.read(4)
 if not header:return
 if len(header)!=4:raise ValueError
 size,=struct.unpack('<I',header)
 if not 0<size<=1048576:raise ValueError
 data=stream.read(size)
 if len(data)!=size:raise ValueError
 msg=json.loads(data.decode())
 if not isinstance(msg,dict) or type(msg.get('version'))!=int or msg['version']!=1:raise ValueError
 return msg

def send_frame(stream,msg):
 data=json.dumps(msg,separators=(',',':')).encode()
 stream.write(struct.pack('<I',len(data))+data)
 stream.flush()

import socket,threading,queue,secrets
class TaskLink:
 def __init__(self,path,sink):
  self.path=path
  self.sink=sink
  self.ready=False
  self.node80=None
  self.waiting=None
  self.s=socket.socket(socket.AF_UNIX,socket.SOCK_SEQPACKET)
  self.s.bind(str(path))
  os.chmod(path,0o600)
  self.s.listen(3)
  threading.Thread(target=self.listen,daemon=True).start()
 def close(self):
  self.s.close()
  self.path.unlink(missing_ok=True)
 def listen(self):
  while True:
   try:conn,_=self.s.accept()
   except OSError:return
   with conn:
    try:
     conn.settimeout(2)
     _,uid,_=struct.unpack("3i",conn.getsockopt(socket.SOL_SOCKET,socket.SO_PEERCRED,12))
     if uid!=0:continue
     req=json.loads(conn.recv(8193))
     if req=={'op':'node80'}:
      node=self.node80
      conn.send(node.encode() if self.ready and node else b'\0')
      continue
     if not self.ready or not isinstance(req,dict) or set(req)!={'browserTaskId','targetId'}:conn.send(b'0');continue
     ids=(req['browserTaskId'],req['targetId'])
     if not all(isinstance(v,str) and 0<len(v)<=2048 and v.isprintable() for v in ids if v is not None) or not ids[0]:conn.send(b'0');continue
     token=secrets.token_hex(12)
     reply=queue.Queue(1)
     self.waiting=(token,reply)
     try:
      send_frame(self.sink,dict(type='task.show',version=1,requestId=token,control=False,**req))
      conn.send(b'1' if reply.get(timeout=6) else b'0')
     finally:self.waiting=None
    except (ValueError,OSError,queue.Empty,RecursionError):continue
 def receive(self,msg):
  if msg['type']=='link.state':
   node=msg.get('nodeId')
   self.node80=node if msg.get('status')=='ready' and isinstance(node,str) and 0<len(node)<=128 and node.isascii() and node.isprintable() else None
   self.ready=msg.get('status')=='ready'
  current=self.waiting
  if current and (not self.ready or (msg['type']=='task.shown' and msg.get('requestId')==current[0])):
   try:current[1].put_nowait(self.ready and msg.get('shown') is True)
   except queue.Full:pass

def serve(origin,source,sink,report,show,link=None):
 if origin!=ORIGIN:raise ValueError
 msg=read_frame(source)
 if not msg or msg.get('type')!='endo.hello':raise ValueError
 report('handshake')
 send_frame(sink,{'type':'endo.ready','version':1})
 last=-10
 while True:
  msg=read_frame(source)
  if msg is None:return
  if link and 'type' in msg:link.receive(msg)
  if msg.get('type')=='link.state' and msg.get('status') in STATES:
   report(msg['status'])
  elif msg.get('type')=='endo.show' and time.monotonic()-last>2:
   last=time.monotonic()
   show()

def main():
 if os.getuid()==0 or sys.argv[1:]!=[ORIGIN]:return 2
 if not os.access(LAUNCH,os.X_OK) or not Path('/run/muse24.sock').is_socket():return 3
 folder=Path('/run/user')/str(os.getuid())/'muse-chrome'
 folder.mkdir(mode=0o700,exist_ok=True)
 st=folder.lstat()
 if st.st_uid!=os.getuid() or st.st_mode&0o077 or not stat.S_ISDIR(st.st_mode):return 4
 path=folder/str(os.getpid())
 def report(state):
  with tempfile.NamedTemporaryFile('w',dir=folder,delete=False) as f:f.write(state)
  os.replace(f.name,path)
 def show():
  subprocess.Popen([LAUNCH],stdin=subprocess.DEVNULL,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,start_new_session=True)
 os.umask(0o077)
 link=TaskLink(folder/(str(os.getpid())+'.sock'),sys.stdout.buffer)
 try:serve(ORIGIN,sys.stdin.buffer,sys.stdout.buffer,report,show,link)
 finally:
  link.close()
  path.unlink(missing_ok=True)
 return 0

if __name__=='__main__':
 try:sys.exit(main())
 except (ValueError,OSError,RecursionError):sys.exit(1)
