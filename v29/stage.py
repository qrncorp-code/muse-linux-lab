from link import *
import sys
import signal
signal.signal(signal.SIGPIPE,signal.SIG_DFL)
def relocate(b,i,im,out):
 vals=list(bind(im,b));delta=im.base-next(s[1] for s in im.segs if s[0].startswith(b'__TEXT'))
 st=im.fix+u(b,im.fix+4)
 stats=collections.Counter()
 missing=collections.Counter()
 for j in range(u(b,st)):
  off=u(b,st+4+4*j)
  if not off:continue
  h=st+off
  size,page,fmt,seg,_,count=struct.unpack_from('<IHHQIH',b,h)
  assert fmt in (2,6)
  name,vm,vs,fo,fs=im.segs[j]
  assert vm+delta==im.base+seg
  for k in range(count):
   start=struct.unpack_from('<H',b,h+22+2*k)[0]
   if start==65535:continue
   at=k*page+start
   while True:
    assert k*page<=at<(k+1)*page and at+8<=fs
    raw=q(b,i+fo+at)
    if raw>>63:
     v,l,w,s=vals[raw&0xffffff]
     if v is None:
      if not w:missing[im.libs[l].split('/')[-1]]+=1
      stats['weak-null' if w else 'unbound']+=1;v=0
     else:
      v+=(raw>>24)&255;stats['bound']+=1
      if s in ['_CGRectGetWidth','_CGRectGetHeight','_CGRectGetMidX']:print('probe',s,hex(vm+delta+at),file=out)
    else:
     v=(raw&((1<<36)-1))+(im.base if fmt==6 else delta)
     v|=((raw>>36)&255)<<56;stats['rebased']+=1
    struct.pack_into('<Q',b,i+fo+at,v)
    step=(raw>>51)&4095
    if not step:break
    at+=4*step
 assert not missing
 print('table',len(vals),'resolved',sum(v is not None for v,*_ in vals),dict(stats),'missing',dict(missing),file=sys.stderr)
 for name,vm,vs,fo,fs in im.segs:
  if not vs or name.startswith(b'__PAGEZERO'):continue
  print('seg',hex(vm+delta),vs,fs,file=out)
  out.flush();out.buffer.write(b[i+fo:i+fo+fs]);out.buffer.flush()
if __name__=='__main__':
 for idx,b in sorted(files.items()):
  print('cache',idx,flush=True)
 for a in sorted(set(paths.values())):
  b=files[(a>>32)-0x7ff8]
  for t,h in commands(b,a&0xffffffff):
   if t==25:
    for j in range(u(b,h+64)):
     k=h+72+j*80
     if b[k:k+15]==b"__objc_selrefs\0":print("refs",hex(q(b,k+32)),q(b,k+40)//8)
 relocate(*sp,sys.stdout)
 relocate(*program(app+'MacOS/Muse'),sys.stdout)

if __name__=="__main__":
 import vfs
 vfs.emit()

 import tramp
 tramp.emit()
