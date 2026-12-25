from loader import *
import re
files={}
paths=dict((p,int(addr,16)) for p,addr in re.findall(r'^(/[^\n]+)\n\s*__TEXT (0x\w+)',(root/'cache.map').read_text(),re.M))
for p in sorted((root/'cache').glob('dsc*')):
 b=view(p)
 if len(b)<1024 or len(b)<q(b,40)+q(b,48):continue
 assert b[:15]==b'dyld_v1 x86_64h'[:15]
 files[(q(b,u(b,16))>>32)-0x7ff8]=b
spark='@rpath/Sparkle.framework/Versions/B/Sparkle'
sp=program(app+'Frameworks/'+spark[7:])
sp[2].base=0x200000000
@functools.cache
def image(p):
 if p=="/usr/lib/swift/libswiftWebKit.dylib":p="/System/Library/Frameworks/WebKit.framework/Versions/A/WebKit"
 if p==spark:return sp[2]
 if p not in paths:return
 a=paths[p];b=files.get((a>>32)-0x7ff8)
 if b is None:return
 im=Image(b,a&0xffffffff)
 assert im.base==a
 return im
@functools.cache
def symbol(p,s,depth=0):
 if depth>8:return
 im=image(p)
 if not im:return
 v=im.lookup(s)
 if isinstance(v,tuple):return symbol(v[0],v[1] or s,depth+1)
 if v:return v
 for lib in im.re:
  if lib==p:continue
  v=symbol(lib,s,depth+1)
  if v:return v
def bind(im,b):
 for l,w,s,a in imports(b,im):
  name=s.encode()
  if l==-3:v=im.lookup(name) or symbol('/usr/lib/libc++.1.dylib',name)
  else:v=symbol(im.libs[l],name)
  yield (v+a if v else None,l,w,s)
if __name__=='__main__':
 print('cache parts',list(files),'images',len(paths))
 for b,i,im in [program(app+'MacOS/Muse'),sp]:
  results=list(bind(im,b))
  print('found',sum(bool(v) for v,*_ in results),'of',len(results))
  print(collections.Counter(im.libs[l].split('/')[-1] if l>=0 else str(l) for v,l,w,s in results if not v and not w))
