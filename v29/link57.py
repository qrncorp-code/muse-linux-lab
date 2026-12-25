# CONNECT only. TLS stays end-to-end between WebKit and the selected service.
import socket,threading,select,os,sys,ipaddress
HOSTS={b'vm.muse.ai:443',b'vm.meta.ai:443',b'hatch.metaaivm.com:443',b'api.muse.ai:443',b'genai-hatch-realtime.facebook.com:443',b'muse.ai:443',b'gateway.meta.ai:443',b'hatch-api.meta.ai:443'}
import re
def cdn82(target):
 return re.fullmatch(rb'(?:scontent(?:-[a-z0-9-]{1,34})?|static|lookaside)(?:\.(?:xx|f?[a-z]{3}[0-9]{1,3}-[0-9]{1,3}))?\.fbcdn\.net:443',target) is not None
def relay57(a,b):
 for _ in range(10000000):
  ready=select.select([a,b],[],[],180)[0]
  if not ready:return
  for f in ready:
   v=f.recv(65536)
   if not v:return
   (b if f is a else a).sendall(v)
def tunnel57(s):
 with s:
  s.settimeout(10)
  header=b''
  while not header.endswith(b'\r\n\r\n'):
   data=s.recv(1024)
   if not data or len(header)+len(data)>8192:return
   header+=data
  parts=header.split(b'\r\n',1)[0].split(b' ')
  if len(parts)!=3 or parts[0]!=b'CONNECT' or (parts[1] not in HOSTS and not cdn82(parts[1])) or parts[2] not in (b'HTTP/1.0',b'HTTP/1.1'):
   target=parts[1] if len(parts)>1 else b''
   kind=next((tail.decode() for tail in (b'.hatch.metaaivm.com:443',b'.metaaivm.com:443',b'.muse.ai:443',b'.meta.ai:443',b'.facebook.com:443',b'.museai.com:443') if target.endswith(tail)),'other')
   print('WebKit tunnel denied',kind,flush=True)
   s.sendall(b'HTTP/1.1 403 Forbidden\r\nConnection: close\r\n\r\n');return
  host=parts[1][:-4].decode()
  ip=socket.gethostbyname(host)
  if not ipaddress.ip_address(ip).is_global:return
  with socket.create_connection((ip,443),timeout=8) as remote:
   print('WebKit tunnel','cdn-fbcdn.net' if cdn82(parts[1]) else host,flush=True)
   s.sendall(b'HTTP/1.1 200 Connection Established\r\n\r\n')
   relay57(s,remote)
def inside57(s):
 with s,socket.socket(socket.AF_UNIX) as out:
  out.settimeout(10);s.settimeout(10)
  out.connect('/run/muse57.sock')
  relay57(s,out)
def serve57(listener,action):
 limit=threading.BoundedSemaphore(32)
 def handle(s):
  try:action(s)
  except OSError:pass
  finally:limit.release()
 while True:
  s,_=listener.accept()
  if not limit.acquire(False):s.close();continue
  threading.Thread(target=handle,args=(s,),daemon=True).start()
def configure57(context,W):
 if os.getenv('MUSE_PROXY57')!='1':return
 listener=socket.socket()
 listener.bind(('127.0.0.1',0));listener.listen(20)
 threading.Thread(target=serve57,args=(listener,inside57),daemon=True).start()
 proxy=W.NetworkProxySettings.new('http://127.0.0.1:%d'%listener.getsockname()[1],None)
 context.set_network_proxy_settings(W.NetworkProxyMode.CUSTOM,proxy)
