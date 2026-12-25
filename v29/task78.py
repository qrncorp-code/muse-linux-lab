"""Request display of an existing task only, without browser control."""
import json,socket,struct,os,time,threading
from pathlib import Path
def request(task,target=None,folder=Path('/run/user/1000/muse-chrome'),uid=1000):
 return exchange80(folder,uid,task,target,False)
def node80(folder=Path('/run/user/1000/muse-chrome'),uid=1000):
 return exchange80(folder,uid,None,None,True) or b''
def exchange80(folder,uid,task,target,query):
 try:
  packet=json.dumps(dict(browserTaskId=task,targetId=target),ensure_ascii=False).encode()
  if len(packet)>8192:return False
  peers=[]
  for p in folder.glob('*.sock'):
   if not p.stem.isdigit() or not p.is_socket() or p.is_symlink():continue
   proc=Path('/proc')/p.stem
   try:
       if proc.stat().st_uid!=uid or (proc/'comm').read_text().strip()!='muse-chrome77':continue
   except OSError:continue
   peers.append(p)
  if len(peers)!=1:return False
  with socket.socket(socket.AF_UNIX,socket.SOCK_SEQPACKET) as client:
   client.settimeout(0.05 if query else 7)
   client.connect(str(peers[0]))
   pid,user,_=struct.unpack('3i',client.getsockopt(socket.SOL_SOCKET,socket.SO_PEERCRED,12))
   if user!=uid or pid!=int(peers[0].stem):return False
   if query:
    client.sendall(b'{"op":"node80"}')
    value=client.recv(129)
    return value if 0<len(value)<=128 and all(32<=c<127 for c in value) else b''
   client.sendall(packet)
   return client.recv(2)==b'1'
 except (OSError,ValueError):return False

def deliver(tracker,line):
 if len(line)>16600:return
 try:
  serial,task,target=json.loads(line[7:])
  if type(serial)!=int or not 0<serial<2**32:return
 except (ValueError,RecursionError):return
 replies=tracker['results78']
 stamp=tracker.pop('click75',None)
 if not stamp or not 0<=time.monotonic()-stamp<2.5 or not tracker['gate78'].acquire(False):
  replies.put((serial,False));return
 gate=tracker['gate78']
 def run():
  try:replies.put((serial,request(task,target)))
  finally:gate.release()
 threading.Thread(target=run,daemon=True).start()
