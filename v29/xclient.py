import ctypes as c,sys
x=c.CDLL("libX11.so.6")
def api(name,ret,*args):
 f=getattr(x,name)
 f.restype=ret
 f.argtypes=args
 return f
P,I,W=c.c_void_p,c.c_int,c.c_ulong
d=api("XOpenDisplay",P,c.c_char_p)(None)
if not d:sys.exit(1)
root=api("XDefaultRootWindow",W,P)(d)
pix=api("XCreatePixmap",W,P,W,I,I,I)(d,root,1,1,1)
api("XSync",I,P,I)(d,0)
print(pix,flush=True)
create=api("XCreateSimpleWindow",W,P,W,I,I,I,I,I,W,W)
windows=[]
active47=None
screen=api('XDefaultScreen',I,P)(d)
visual=api('XDefaultVisual',P,P,I)(d,screen)
depth=api('XDefaultDepth',I,P,I)(d,screen)
gc=api('XDefaultGC',P,P,I)(d,screen)
def send(n):
 sys.stdout.buffer.write(n.to_bytes(4,'little'))
 sys.stdout.buffer.flush()
blank101=False
screen101=None
def waiting101():
 global screen101
 if screen101 is None:
  from PIL import Image,ImageDraw,ImageFont
  surface=Image.new('RGB',(900,628),'#f7f8fc')
  painter=ImageDraw.Draw(surface)
  painter.rounded_rectangle((215,232,685,396),radius=22,fill='white',outline='#e2e6ef')
  for x in (430,450,470):painter.ellipse((x-5,265,x+5,275),fill='#3976df')
  for y,size,label,color in [(312,21,'Ожидание интерфейса','#202d49'),(351,15,'Страница пока не отображается','#52627d')]:
   font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',size)
   painter.text((450,y),label,font=font,fill=color,anchor='mm')
  screen101=surface.tobytes('raw','BGRX')
 return screen101
def present(win,w,h,data):
 global blank101
 if depth!=24 or len(data)!=4*w*h:return 0
 uniform=data==data[:4]*(w*h)
 blank101=bool(uniform and workspace50 and browser11 and shown11 and (w,h)==(900,628))
 if blank101:
  paste29.clear()
  data=waiting101()
 elif uniform:return 1
 buf=c.create_string_buffer(data)
 image=api('XCreateImage',P,P,P,I,I,I,P,I,I,I,I)(d,visual,depth,2,0,buf,w,h,32,4*w)
 if not image:return 0
 # XImage owns the header only. Its data belongs to ctypes.
 api('XResizeWindow',I,P,W,I,I)(d,win,w,h)
 api('XStoreName',I,P,W,c.c_char_p)(d,win,b'Muse 18.2 - workspace - F10 to close' if shown11 and workspace50 else b'Muse 18.2 - WebKit preview (F8 to return)' if shown11 else b'Muse 18.2 - local profile - F10 to close' if len(sys.argv)>3 else b'Muse 18.2 - experimental preview')
 api('XMapWindow',I,P,W)(d,win)
 api('XPutImage',I,P,W,P,P,I,I,I,I,I,I)(d,win,gc,image,0,0,0,0,w,h)
 api('XFree',I,P)(image)
 api('XSync',I,P,I)(d,0)
 return 2
import struct
class Event(c.Structure):
 _fields_=[('type',I),('serial',W),('send',I),('display',P),('win',W),('root',W),('sub',W),('time',W),('x',I),('y',I),('rx',I),('ry',I),('state',I),('code',I),('pad',W*24)]
pending=api('XPending',I,P)
nextevent=api('XNextEvent',I,P,P)
lookup=api('XLookupString',I,P,P,I,P,P)
utf=c.CDLL('libxkbcommon.so.0').xkb_keysym_to_utf32
mac={0xff0d:36,0xff1b:53,0xff09:48,0xff08:51,0xffff:117,0xff51:123,0xff52:126,0xff53:124,0xff54:125,32:49}
for i,ch in enumerate("asdfhgzxcv_bqwerty123465=97-80]ou[ip_lj'k;\\,/nm."):
 if ch!='_':mac[ord(ch)]=i
import os
browser11=False
workspace50=False
last50=None
shown11=False
def layer11(w,h,native):
 global shown11
 shown11=False
 if not browser11 or w!=900 or h>628:return native
 fd=int(sys.argv[1])
 stamp=os.pread(fd,8,0)
 if len(stamp)!=8 or not any(stamp) or stamp[0]&1:return native
 data=os.pread(fd,w*h*4,8)
 if len(data)!=w*h*4 or os.pread(fd,8,0)!=stamp:return native
 shown11=True
 return data
viewable=False
def focused29(wid):
 focus=W()
 revert=I()
 api("XGetInputFocus",I,P,P,P)(d,c.byref(focus),c.byref(revert))
 return focus.value==wid

def clipboard29(wid):
 # Private requestor, one bounded UTF8_STRING response. Never forward controls.
 import time,select
 if not focused29(wid):return ''
 conn=api('XOpenDisplay',P,c.c_char_p)(None)
 if not conn:return ''
 try:
  temp=create(conn,root,0,0,1,1,0,0,0)
  sel,target,prop=[api('XInternAtom',W,P,c.c_char_p,I)(conn,k,0) for k in (b'CLIPBOARD',b'UTF8_STRING',b'MUSE_TEXT')]
  api('XConvertSelection',I,P,W,W,W,W,W)(conn,sel,target,prop,temp,0)
  fd=api('XConnectionNumber',I,P)(conn)
  end=time.monotonic()+.32
  while time.monotonic()<end:
   if not pending(conn):
    select.select([fd],[],[],max(0,end-time.monotonic()))
    continue
   ev=Event()
   nextevent(conn,c.byref(ev))
   if ev.type!=31 or ev.win!=temp:continue
   actual,fmt,count,after,buf=W(),I(),W(),W(),P()
   rc=api('XGetWindowProperty',I,P,W,W,c.c_long,c.c_long,I,W,P,P,P,P,P)(conn,temp,prop,0,8192 if shown11 else 256,1,target,*map(c.byref,(actual,fmt,count,after,buf)))
   try:
    if rc or actual.value!=target or fmt.value!=8 or after.value or not buf.value:return ''
    raw=c.string_at(buf,count.value)
   finally:
    if buf.value:api('XFree',I,P)(buf)
   try:s=raw.decode('utf8')
   except UnicodeError:return ''
   if shown11 and focused29(wid) and len(raw)<=32768:
    s=s.replace('\r\n','\n').replace('\r','\n')
    if all(ch.isprintable() or ch in '\n\t\u200d\u00a0' for ch in s):return s
    return ''
   return s if 0<len(s)<=254 and s.isprintable() and focused29(wid) else ''
  return ''
 finally:api('XCloseDisplay',I,P)(conn)

from collections import deque
paste29=deque()
def drain29(batch,wid):
 if shown11 or not focused29(wid):
  paste29.clear()
  return
 while paste29 and len(batch)<=30:
  ch=ord(paste29.popleft())
  for k in (10,11):
   batch.append(struct.pack('<IiiIIII',k,0,0,0,ch,ch,mac.get(ch,0xffff)))

def shortcut29(e,base):
 return not e.send and (e.state&77)==4 and (base==118 or e.code==api('XKeysymToKeycode',c.c_ubyte,P,W)(d,118))

def insert51(value):
 raw=value.encode('utf8')
 try:channel12.send(struct.pack('<BHHI',7 if len(value)<=254 and value.isprintable() else 8,0,0,len(raw))+raw)
 except BlockingIOError:pass

# Historical test fixture. No startup code calls check or display126.
class Welcome83:
 resume126=False
 cover126=False
 began126=None
 cache126=None
 @classmethod
 def display126(cls,frame,now):
  cls.cover126=False
  if not cls.resume126 or cls.manual85 or (cls.disabled and cls.step<len(cls.pages)):return frame
  import hashlib
  from PIL import Image,ImageDraw,ImageFont
  img=Image.frombytes('RGB',(900,628),frame,'raw','BGRX')
  digest=hashlib.sha256(img.crop((105,110,795,605)).tobytes()).hexdigest()
  if not any(digest==h for h,_ in cls.pages):return frame
  if cls.began126 is None:cls.began126=now
  if now-cls.began126>55 or (cls.disabled and now>cls.due+1):return frame
  if cls.cache126 is None:
   try:
    im=Image.new('RGB',(900,628),'#f7f8fb')
    draw=ImageDraw.Draw(im)
    for y,size,color,label in [(236,32,'#17223b','Muse'),(300,19,'#344464','Открываем рабочее пространство…'),(352,15,'#526487','Esc  ·  Показать мастер настройки')]:
     font=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',size)
     draw.text((450,y),label,font=font,anchor='mm',fill=color)
    cls.cache126=im.tobytes('raw','BGRX')
   except OSError:return frame
  cls.cover126=True
  return cls.cache126

 # Only the three reviewed, localized screens with a Skip button.
 pages=[
 ('9d2c6ee8de43471576865400358a53b20bd7a7751c51c01926788dd047c733fe',536),
 ('538543240cbaaed5ba5ce132eb402b3524af2b14e23f03cd95a589f4d7c9cd5e',550),
 ('4093d080e0176c49109a56666d63dc92d0fde5b2edb494163fb40127c56aeb72',440)]
 step=0
 due=0
 first=None
 profile=False
 no_profile84=False
 asked84=None
 manual85=False
 disabled=False
 @classmethod
 def interrupted136(cls):
  if cls.first is None:return
  if cls.resume126 and not cls.manual85 and cls.asked84 is None:
   cls.first=None
  else:cls.disabled=True
 @classmethod
 def check(cls,pixels,now,focused):
  if cls.disabled or cls.manual85 or now<cls.due:return
  if cls.resume126 and cls.began126 is not None and now-cls.began126>55:
   cls.disabled=True
   return
  cls.due=now+.4
  if not focused:
   cls.interrupted136()
   return
  import hashlib
  from PIL import Image
  img=Image.frombytes('RGB',(900,628),pixels,'raw','BGRX')
  digest=hashlib.sha256(img.crop((105,110,795,605)).tobytes()).hexdigest()
  # A restored profile can resume directly at a later reviewed page.
  if cls.profile and cls.first is None and not cls.manual85:
   for i in range(cls.step,len(cls.pages)):
    if digest==cls.pages[i][0]:
     cls.step=i
     break
  if digest!=cls.pages[cls.step][0]:
   cls.interrupted136()
   return
  if cls.first is None:cls.first=now
  if cls.no_profile84:
   if now-cls.first>=50 and cls.asked84 is None:
    cls.asked84=now
    try:channel12.send(b'idle84')
    except OSError:pass
   return
  if now-cls.first<(.45 if cls.resume126 else (4 if cls.step==0 else 1)):return
  y=cls.pages[cls.step][1]
  cls.first=None
  cls.step+=1
  cls.due=now+1.5
  if cls.step==len(cls.pages):cls.disabled=True
  return [struct.pack('<IiiIIII',kind,450,y,0,0,0,0) for kind in (5,1,2)]

def respond(status,wid,reply=True):
 global viewable,browser11
 batch=[]
 if paste29:drain29(batch,wid)
 while not paste29 and pending(d) and len(batch)<32:
  e=Event()
  nextevent(d,c.byref(e))
  if e.win!=wid:continue
  if blank101 and e.type in (4,6):continue
  if e.type in (2,4) and not Welcome83.manual85:
   Welcome83.manual85=True
   Welcome83.disabled=True
   if len(sys.argv)>3 and sys.argv[3]=='desk':print('Startup input85',file=sys.stderr,flush=True)
  if e.type==15:
   viewable=c.cast(c.byref(e),c.POINTER(I))[10]!=2
   continue
  if e.type==18:viewable=False
  if e.type==19:viewable=True
  flags=sum(dst for src,dst in [(1,1<<17),(2,1<<16),(4,1<<18),(8,1<<19),(64,1<<20)] if e.state&src)
  code=ch=base=0
  if e.type in (2,3):
   sym=W()
   lookup(c.byref(e),None,0,c.byref(sym),None)
   if sym.value==0xffc7 and e.type==2:sys.exit(0)
   if blank101 and e.type==2 and sym.value not in (0xffc2,0xffc5):continue
   if sym.value==0xffc5:
    if reply and e.type==2:browser11=not browser11
    continue
   ch=utf(sym.value)
   ch={0xff08:127,0xffff:0xf728,0xff51:0xf702,0xff53:0xf703,0xff52:0xf700,0xff54:0xf701}.get(sym.value,ch)
   original29=e.state
   e.state&=~(1|2|4|8|64)
   lookup(c.byref(e),None,0,c.byref(sym),None)
   base=utf(sym.value)
   e.state=original29
   if shown11 and not e.send and ((sym.value==0xffbf and not e.state&76) or (sym.value==0xffc0 and (e.state&77)==1)):
    if e.type==2 and focused29(wid):
     try:channel12.send(bytes([18 if sym.value==0xffc0 else 17 if e.state&1 else 16])+bytes(8))
     except BlockingIOError:pass
    continue
   if shown11 and not e.send and (e.state&77)==4 and (base==115 or e.code==api('XKeysymToKeycode',c.c_ubyte,P,W)(d,115)):
    if e.type==2 and focused29(wid):
     try:channel12.send(struct.pack('<BHHI',15,0,0,0))
     except BlockingIOError:pass
    continue
   if shown11 and not e.send and (e.state&77)==4 and (base==106 or e.code==api('XKeysymToKeycode',c.c_ubyte,P,W)(d,106)):
    if e.type==2 and focused29(wid):
     try:channel12.send(struct.pack('<BHHI',11,0,0,0))
     except BlockingIOError:pass
    continue
   if shown11 and not e.send and (e.state&77)==4 and (base==99 or e.code==api('XKeysymToKeycode',c.c_ubyte,P,W)(d,99)):
    if e.type==2 and focused29(wid):
     try:channel12.send(struct.pack('<BHHI',9,0,0,0))
     except BlockingIOError:pass
    continue
   if shown11 and not e.send and sym.value==0xffc1 and not e.state&77:
    if e.type==2 and focused29(wid):
     try:channel12.send(bytes([14])+bytes(8))
     except BlockingIOError:pass
    continue
   if shown11 and not e.send and ((sym.value==0xffc3 and not e.state&77) or ((e.state&77)==5 and (base==118 or e.code==api('XKeysymToKeycode',c.c_ubyte,P,W)(d,118)))):
    if e.type==2 and focused29(wid):
     try:channel12.send(bytes([13])+bytes(8))
     except BlockingIOError:pass
    continue
   if shortcut29(e,base):
    if e.type==2:
     value=clipboard29(wid)
     if shown11:
      if value:insert51(value)
      continue
     paste29.extend(value)
     if paste29:drain29(batch,wid)
    continue
   if sym.value in (0xff08,0xffff,0xff51,0xff52,0xff53,0xff54):base=ch
   code=mac.get(sym.value,0xffff)
   if flags&262144 and base in (97,122):flags=(flags&~262144)|1048576
   if not shown11 and not ch and code==0xffff:continue
   kind=e.type+8
  elif shown11 and e.type in (4,5) and e.code in (4,5):kind=0
  elif e.type in (4,5) and e.code in (1,3):kind=e.type-3+(2 if e.code==3 else 0)
  elif e.type==6:kind=6 if e.state&256 else 7 if e.state&1024 else 5
  else:continue
  if shown11:
   # XKB group bits 13–14. Keep spaces, digits and punctuation in the
   # same WebKit InsertText queue as letters when using a secondary layout.
   if e.type in (2,3) and (ch>=128 or original29&0x6000) and 32<=ch<0x110000 and chr(ch).isprintable() and not original29&76:
    if e.type==2:insert51(chr(ch))
    continue
   if e.type in (2,3) or 0<=e.x<900 and 0<=e.y<628:
    try:channel12.send(struct.pack("<BHHI",e.type,max(0,min(e.x,899)),max(0,min(e.y,627)),e.code if e.type!=6 else 0))
    except BlockingIOError:pass
   continue
  rec=struct.pack('<IiiIIII',kind,e.x,e.y,flags,ch,base,code)
  if batch and kind in (5,6,7) and batch[-1][0]==kind:batch[-1]=rec
  else:batch.append(rec)
 focus=W()
 revert=I()
 api("XGetInputFocus",I,P,P,P)(d,c.byref(focus),c.byref(revert))
 if not reply:return
 status|=4 if viewable else 0
 status|=8 if focus.value==wid else 0
 sys.stdout.buffer.write(struct.pack('<I',status+(len(batch)<<8))+b''.join(batch))
 sys.stdout.buffer.flush()

import socket
channel12=socket.socket(fileno=int(sys.argv[2]))
channel12.setblocking(False)
import time,runpy
status79=None
if len(sys.argv)>3 and sys.argv[3]=='desk':
 from pathlib import Path
 # The application now reads its own persisted onboarding flag.
 Welcome83.disabled=True
 print('Defaults137 native-wizard',file=sys.stderr,flush=True)
 try:status79=runpy.run_path('/usr/local/bin/muse-monitor')['status']
 except (OSError,KeyError):pass
due79=0
import select
def lines93():
 global last50,shown11
 while True:
  if workspace50 and active47 and browser11 and shown11:
   stamp=os.pread(int(sys.argv[1]),8,0)
   changed=time.monotonic()
   wait=.5
   while not select.select([sys.stdin.buffer],[],[],wait)[0]:
    if not browser11:break
    wait=.125
    current=os.pread(int(sys.argv[1]),8,0)
    if current!=stamp and len(current)==8 and not current[0]&1:
     image=layer11(900,628,b'')
     if not image:
      shown11=True
      continue
     if image!=last50:
      if present(active47,900,628,image)!=2:continue
      last50=image
     stamp=current
     changed=time.monotonic()
    if current!=stamp or time.monotonic()-changed>2:continue
    respond(2,active47,False)
  line=sys.stdin.buffer.readline()
  if not line:return
  yield line
for line in lines93():
 if line.startswith((b'F ',b'B ')):
  wid,w,h=map(int,line.split()[1:])
  if wid not in windows or not 0<w<=2048 or not 0<h<=1536:break
  native50=sys.stdin.buffer.read(w*h*4)
  web50=line.startswith(b'B ')
  if (wid,web50)!=(active47,workspace50):
   workspace50=web50
   browser11=web50
   last50=None
  if workspace50 and browser11:
   buf50=layer11(900,628,b'')
   if buf50:last50=buf50
   if last50:shown11=True
   state47=present(wid,900,628,last50) if last50 else present(wid,w,h,native50)
  else:
   frame126=layer11(w,h,native50)
   state47=present(wid,w,h,frame126)
  if state47==2 and wid!=active47:
   if active47:api('XUnmapWindow',I,P,W)(d,active47)
   active47=wid
   paste29.clear()
   api("XSync",I,P,I)(d,0)
  if status79 and shown11 and time.monotonic()>=due79:
   due79=time.monotonic()+1.5
   try:
    code={'offline':0,'handshake':1,'connecting':1,'ready':2,'signed_out':3,'unavailable':4}.get(status79(),0)
    channel12.send(struct.pack('<BHHI',12,0,0,code))
   except (OSError,ValueError):pass
  respond(state47,wid)
  continue
 if line!=b'W\n' or len(windows)>=32:break
 win=create(d,root,0,0,1,1,0,0,0)
 api('XSelectInput',I,P,W,W)(d,win,79|(1<<16)|(1<<17))
 windows.append(win)
 api("XSync",I,P,I)(d,0)
 send(win)
api("XCloseDisplay",I,P)(d)
