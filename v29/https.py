import http.client,socket,ssl,struct,sys
from urllib.parse import urlsplit,urljoin

def check_feed(data,mime):
 import xml.etree.ElementTree as ET
 if mime not in ('text/xml','application/xml','application/rss+xml') or b'<!DOCTYPE' in data.upper():raise ValueError
 root=ET.fromstring(data.decode('utf8'))
 if root.tag!='rss' or root.find('channel') is None:raise ValueError
 print('Appcast XML verified, items',len(root.findall('channel/item')),flush=True)

def get(raw,depth=0):
 u=urlsplit(raw.decode('ascii'))
 if u.scheme!='https' or u.netloc!='www.facebook.com' or u.fragment:raise ValueError
 if any(ch<33 or ch>=127 for ch in raw) or b'\\' in raw:raise ValueError
 target=(u.path or '/')+('?' + u.query if u.query else '')
 if target.startswith('//'):raise ValueError
 c=http.client.HTTPSConnection('www.facebook.com',timeout=5,context=ssl.create_default_context())
 try:
  c.request("GET",target,headers={'Accept-Encoding':'identity','User-Agent':'Muse/18.2 (Linux; compatibility layer)'})
  r=c.getresponse()
  if r.status in (301,302,303,307,308) and r.getheader("Location"):
   dest=urljoin(raw.decode("ascii"),r.getheader("Location"))
   host=urlsplit(dest).hostname
   print("Redirect host",host if host and host.endswith((".meta.com",".facebook.com")) else "other",file=sys.stderr,flush=True)
   if depth>=4:raise ValueError
   c.close()
   return get(dest.encode("ascii"),depth+1)
  data=r.read(2**20+1)
  if len(data)>2**20 or r.getheader('Content-Encoding','identity')!='identity':raise ValueError
  if depth==0 and u.path=='/endo/release/appcast.xml' and r.status==200:
   check_feed(data,r.getheader('Content-Type','').split(';')[0].strip().lower())
  if len(raw)>=8192:raise ValueError
  fields=[]
  for key in ('Content-Type','Content-Language','Date','Cache-Control'):
   v=r.getheader(key,'')
   fields.append(v.encode('ascii') if len(v)<256 and v.isascii() and v.isprintable() else b'')
  return struct.pack('<II8192s8s',r.status,len(data),raw,b'1.1' if r.version==11 else b'1.0')+struct.pack('<256s256s256s256s',*fields)+data
 finally:c.close()

def run():
 s=socket.socket(fileno=int(sys.argv[1]))
 while True:
  raw=s.recv(8192)
  if not raw:return
  try:reply=get(raw)
  except Exception as exc:
   print("HTTPS error",type(exc).__name__,file=sys.stderr,flush=True)
   reply=bytes(8+8192+8+1024)
  print("Transport result",struct.unpack("<II",reply[:8]),file=sys.stderr,flush=True)
  s.sendall(reply)
if __name__=='__main__':run()
