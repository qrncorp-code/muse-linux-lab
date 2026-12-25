# Only process-generated background requests, with fresh isolated storage.
import json,socket,ssl,struct,http.client,sys
from urllib.parse import urlsplit,urljoin
jar58=None
def post(raw,fields,body,hops=0):
 # Only bodyless GETs are encoded with zero payload by the guest.
 if any(ch<33 or ch>=127 for ch in raw) or b'\\' in raw or b'#' in raw:raise ValueError
 u=urlsplit(raw.decode('ascii'))
 if hops and u.scheme=='https' and u.netloc in ('auth.meta.com','www.facebook.com') and not body:
  fields=bytes(len(fields))
 elif u.scheme!='https'  or u.netloc not in ('hatch-api.meta.ai','meta.graph.meta.com','api.meta.ai','muse.ai'):raise ValueError
 if body and u.netloc=='muse.ai':raise ValueError
 if not body and u.netloc not in ('hatch-api.meta.ai','muse.ai','auth.meta.com','www.facebook.com'):raise ValueError
 if raw==b'https://muse.ai/api/auth/check':
  if hops or body or fields[:4096].rstrip(b'\0')!=b'https://muse.ai/':raise ValueError
  value=fields[20480:24576].rstrip(b'\0')
  if not value or not all(32<=ch<127 for ch in value):raise ValueError
  c=http.client.HTTPSConnection('muse.ai',timeout=5,context=ssl.create_default_context())
  try:
   c.request('POST','/api/auth/check',b'',{'Cookie':value.decode('ascii'),'Origin':'https://muse.ai','Accept':'*/*','Cache-Control':'no-cache','Pragma':'no-cache',
    'Referer':'https://muse.ai/','Sec-Fetch-Dest':'empty','Sec-Fetch-Mode':'cors','Sec-Fetch-Site':'same-origin'})
   r=c.getresponse()
   print('HTTP service muse.ai',r.status,'check',flush=True)
   if 300<=r.status<400:raise ValueError
   data=r.read(1048577)
   if len(data)>1048576:raise ValueError
   if jar58 is not None:
    try:jar58.send(b'\x00check88' if r.status==200 else b'\x00failed88')
    except OSError:pass
   return struct.pack('<II256s',r.status,len(data),b'application/json')+data
  finally:c.close()
 target=(u.path or '/')+('?' +u.query if u.query else '')
 if target.startswith('//') or len(body)>262144:raise ValueError
 headers={'Accept-Encoding':'identity'}
 for i,key in enumerate(('Content-Type','Content-Encoding','Accept','User-Agent','Authorization','X-FB-Friendly-Name')):
  v=fields[i*4096:(i+1)*4096].rstrip(b'\0')
  if not v:continue
  if not all(32<=c<127 for c in v):raise ValueError
  if key=='X-FB-Friendly-Name' and u.netloc=='muse.ai' and u.path=='/oidc/callback' and not hops:key='Cookie'
  headers[key]=v.decode('ascii')
 c=http.client.HTTPSConnection(u.netloc,timeout=5,context=ssl.create_default_context())
 try:
  c.request("POST" if body else "GET",target,body or None,headers)
  r=c.getresponse()
  if not body:
   kind='start' if u.path=='/api/oidc/start' else 'callback' if u.path=='/oidc/callback' else 'bootstrap' if u.path=='/hatch/session/bootstrap' else 'root' if u.path=='/' else 'other'
   flags='-'.join([kind,'cookie' if r.getheader('Set-Cookie') else 'none','auth' if 'Authorization' in headers else 'anon','query' if u.query else 'plain','sent' if 'Cookie' in headers else 'empty'])
   print('GET35 HTTP',r.status,u.netloc,flags,flush=True)
   if jar58 is not None and u.netloc=='hatch-api.meta.ai' and r.status==200 and u.query and 'Authorization' in headers:
    try:jar58.send(b'\x00profile83')
    except OSError:pass
  if u.netloc=="api.meta.ai":print("API31 HTTP",r.status,flush=True)
  if not body and u.netloc in ('muse.ai','auth.meta.com','www.facebook.com') and r.status in (301,302,303,307,308) and hops<3:
   location=r.getheader("Location")
   if not location or len(location)>8192 or any(ord(ch)<33 for ch in location):raise ValueError
   new=urljoin(u.geturl(),location)
   dest=urlsplit(new)
   if dest.scheme!="https" or not (dest.netloc in ("muse.ai","auth.meta.com") or (u.netloc in ("auth.meta.com","www.facebook.com") and dest.netloc=="www.facebook.com")):
    print('GET35 HTTP',r.status,'external-blocked',dest.hostname if dest.hostname in ('www.muse.ai','auth.muse.ai','agent.meta.ai','www.meta.ai','meta.ai','auth.meta.com','hatch-api.meta.ai','accountscenter.meta.com','www.meta.com','api.meta.ai','www.facebook.com','facebook.com','www.instagram.com','accounts.meta.com','accountscenter.facebook.com','auth.meta.ai','work.meta.com','login.meta.com','account.meta.com','secure.oculus.com','www.oculus.com','messenger.com','accountscenter.instagram.com') else ('non-https' if dest.scheme!='https' else 'other'),flush=True)
    raise ValueError
   # This API supplies the authorization URL to the native login delegate.
   if not hops and u.netloc=='muse.ai' and u.path in ('/api/oidc/start','/oidc/callback'):
    if dest.netloc!=('muse.ai' if u.path=='/oidc/callback' else 'auth.meta.com') or not new.isascii() or len(new)>8192 or any(ord(ch)<33 or ord(ch)>126 or ch==chr(92) for ch in new):raise ValueError
    values=r.headers.get_all('Set-Cookie',[])
    cookies=[]
    for value in values:
     if not value.isascii() or not value.isprintable() or len(value)>4096:raise ValueError
     parts=[part.strip().lower() for part in value.split(';')[1:]]
     if 'secure' in parts and all(part.partition('=')[2].strip().lstrip('.')=='muse.ai' for part in parts if part.partition('=')[0].strip()=='domain'):
      cookies.append(value)
    meta=(new+chr(0)+', '.join(cookies)+chr(0)).encode('ascii')
    if len(meta)>32768:raise ValueError
    if u.path=='/oidc/callback' and jar58 is not None:
     for value in cookies:
      try:jar58.send(value.encode('ascii'))
      except OSError:pass
    return struct.pack('<II256s',r.status,len(meta),b'')+meta
   c.close()
   return post(new.encode("ascii"),fields if dest.netloc==u.netloc else bytes(len(fields)),body,hops+1)
  if 300<=r.status<400 or r.getheader('Content-Encoding','identity')!='identity':raise ValueError
  data=r.read(1048577)
  if len(data)>1048576:raise ValueError
  if r.status>=400:
   kind="unknown"
   try:
    doc=json.loads(data)
    err=doc.get("error") or (doc.get("errors") or [{}])[0]
    code=err.get("code")
    kind="json error "+(str(code) if type(code)==int else "other")
   except Exception:
    if data.lstrip().startswith(b'<'):kind='markup'
   print('HTTP service',u.netloc,r.status,kind,flush=True)
  mime=r.getheader('Content-Type','')
  if not mime.isascii() or len(mime)>255 or not mime.isprintable():mime=''
  return struct.pack('<II256s',r.status,len(data),mime.encode())+data
 finally:c.close()
def run():
 global jar58
 if len(sys.argv)==4 and sys.argv[2]=='online':jar58=socket.socket(fileno=int(sys.argv[3]))
 with socket.socket(fileno=int(sys.argv[1])) as s:
  with s.makefile('rb') as f:
   while True:
    h=f.read(8)
    if not h:return
    n,l=struct.unpack('<II',h)
    if not 0<n<8192 or l>262144:return
    b=f.read(n+24576+l)
    if len(b)!=n+24576+l:return
    if sys.argv[2]=="offline":
     print("Offline POST blocked",flush=True)
     s.sendall(bytes(264));continue
    try:reply=post(b[:n],b[n:n+24576],b[n+24576:])
    except Exception as exc:
     print('POST transport',type(exc).__name__,file=sys.stderr)
     reply=bytes(264)
    s.sendall(reply)
if __name__=='__main__':run()
