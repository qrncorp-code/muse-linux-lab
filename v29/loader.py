"""Private, non-executable Mach-O linker for the installed x86_64h cache."""
import struct, mmap, collections, pathlib, functools, os
root=pathlib.Path(__file__).resolve().parent
def view(p):
 with open(p,'rb') as f:return mmap.mmap(f.fileno(),0,access=mmap.ACCESS_COPY)
def u(b,i):return struct.unpack_from('<I',b,i)[0]
def q(b,i):return struct.unpack_from('<Q',b,i)[0]
def string(b,i):return b[i:b.find(b'\0',i)].decode()
def leb(b,i):
 v=0
 for j in range(10):
  c=b[i];i+=1;v|=(c&127)<<(7*j)
  if c<128:return v,i
 raise ValueError('ULEB overflow')
def commands(b,i):
 assert u(b,i)==0xfeedfacf
 n=u(b,i+16);i+=32
 for _ in range(n):
  t=u(b,i);size=u(b,i+4);assert size>=8
  yield t,i
  i+=size
class Image:
 def __init__(self,b,i):
  self.libs=[''];self.re=[];self.segs=[];self.trie=b''
  a=n=0
  for t,h in commands(b,i):
   if t in (12,0x8000001f,0x80000018,0x80000023):
    self.libs.append(string(b,h+u(b,h+8)))
    if t==0x8000001f:self.re.append(self.libs[-1])
   if t==25:
    seg=struct.unpack_from('<16s4Q',b,h+8);self.segs.append(seg)
    if seg[0].startswith(b'__LINKEDIT'):delta=seg[1]-seg[3]
    if seg[0].startswith(b'__TEXT'):self.base=seg[1]
   if t==0x80000034:self.fix=u(b,h+8)+i
   if t==0x80000033:a,n=struct.unpack_from('<II',b,h+8)
   if t==0x80000022 and not n:a,n=struct.unpack_from('<II',b,h+40)
   if t==0x80000028:self.entry=q(b,h+8)
  if n:
   o=i+a if i else a
   self.trie=b[o:o+n] if not self.base>>44 else b[a:a+n]
   self.exportva=delta+a
 def lookup(self,s):
  b=self.trie;i=0
  while b:
   n,j=leb(b,i)
   if not s:
    if not n:return
    flags,j=leb(b,j);v,j=leb(b,j)
    if flags&8:return self.libs[v],b[j:b.find(b'\0',j)]
    return v if flags&3==2 else self.base+v
   j+=n;count=b[j];j+=1
   for _ in range(count):
    k=b.find(b'\0',j);piece=b[j:k];j=k+1
    addr,j=leb(b,j)
    if s.startswith(piece) and piece:
     i=addr;s=s[len(piece):];break
   else:return
def program(p):
 b=view(p);i=0
 if b[:4]==bytes.fromhex('cafebabe'):
  for j in range(struct.unpack_from('>I',b,4)[0]):
   cpu,_,off,_,_=struct.unpack_from('>5I',b,8+j*20)
   if cpu==0x1000007:i=off;break
 return b,i,Image(b,i)
app='/opt/mac-launcher/Muse.app/Contents/'
def imports(b,im):
 h=im.fix;ver,st,it,sy,n,fmt,codec=struct.unpack_from('<7I',b,h)
 assert (ver,fmt,codec)==(0,fmt,0) and fmt in (1,2)
 for j in range(n):
  pos=h+it+j*4*fmt;val=u(b,pos);lib=val&255
  if lib>240:lib-=256
  yield lib,bool(val&256),string(b,h+sy+(val>>9)),(struct.unpack_from('<i',b,pos+4)[0] if fmt==2 else 0)
if __name__=='__main__':
 b,i,im=program(app+'MacOS/Muse')
 print(hex(im.entry),collections.Counter((l if l<=0 else 'library',w) for l,w,s,a in imports(b,im)))
 print([lib for lib in im.libs if lib.startswith('@')])
