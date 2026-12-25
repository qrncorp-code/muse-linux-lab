"""Nonblocking byte transport. The client owns TLS. No host descriptors in guest."""
import os,sys,mmap,struct,select,socket,time,ipaddress,errno,fcntl
from pathlib import Path
N=8
SIZE=65536+64
def permitted(dns,family,raw):
 if family not in (2,30) or len(raw)!=(16 if family==2 else 28) or raw[:4]!=bytes([len(raw),family,1,187]):return
 ip=ipaddress.ip_address(raw[4:8] if family==2 else raw[8:24])
 if not ip.is_global or ip.is_multicast or (family==30 and any(raw[24:])):return
 for i in range(4):
  seq,stamp,a,b=struct.unpack_from('<I4xQ16s48s',dns,80*i)
  if seq and not seq&1 and 0<=time.monotonic_ns()-stamp<90000000000 and str(ip).encode()==(a if family==2 else b).split(b'\0')[0] and struct.unpack_from('<I',dns,80*i)[0]==seq:return str(ip)
def darwin(err):
 return {0:0,errno.EAGAIN:35,errno.EINPROGRESS:36,errno.EALREADY:37,errno.EISCONN:56,errno.ENOTCONN:57,errno.ECONNRESET:54,errno.ETIMEDOUT:60,errno.ECONNREFUSED:61,errno.ENETUNREACH:51,errno.EHOSTUNREACH:65,errno.EPIPE:32,errno.EINVAL:22,errno.EACCES:13}.get(err,5)
def info152(sock):
 # Linux tcp_info to Darwin tcp_connection_info, little endian x86_64.
 b=sock.getsockopt(socket.IPPROTO_TCP,socket.TCP_INFO,256)
 def field(offset,width=4):
  return int.from_bytes(b[offset:offset+width],'little') if len(b)>=offset+width else 0
 def ms(us):return (us+500)//1000
 states={1:4,2:2,3:3,4:6,5:9,6:10,7:0,8:5,9:8,10:1,11:7,12:3}
 mss=field(16)
 # No equivalent for current RTT, out-of-order byte count, TFO flags.
 return struct.pack('<BBBx13I7Q',states[b[0]],b[6]&15,b[6]>>4,b[5]&15,0,
  ms(field(8)),mss,min(0xffffffff,field(76)*mss),min(0xffffffff,field(80)*mss),
  field(228),0,field(232),0,ms(field(68)),ms(field(72)),0,
  field(136),field(200,8),field(208,8),field(140),field(128,8),0,field(100))
class Channel:
 def __init__(self):
  self.sock=None;self.family=0;self.phase='idle';self.error=0
 def close(self):
  if self.sock:self.sock.close()
  self.__init__()
 def ready(self):
  if not self.sock or self.phase=='idle':return 0
  if self.phase=='failed':return 12
  r,w,x=select.select([self.sock],[self.sock],[self.sock],0)
  if self.phase=='pending':
   if not (r or w or x):return 0
   self.error=darwin(self.sock.getsockopt(socket.SOL_SOCKET,socket.SO_ERROR))
   self.phase='failed' if self.error else 'open'
   if self.error:return 12
  return int(bool(r))|4*int(bool(w))|8*int(bool(x))
 def call(self,op,n,arg,payload,dns):
  if op==6:self.close();return 0,0,b''
  if op==97:
   if arg not in (2,30):return 47,0,b''
   self.close()
   self.sock=socket.socket(socket.AF_INET if arg==2 else socket.AF_INET6,socket.SOCK_STREAM)
   self.sock.setblocking(False);self.family=arg
   return 0,0,b''
  if not self.sock:return 9,0,b''
  if op==98:
   host=permitted(dns,self.family,payload)
   if not host:return 13,0,b''
   if self.phase!='idle':return (37 if self.phase=='pending' else 56),0,b''
   err=darwin(self.sock.connect_ex((host,443)))
   self.phase='pending' if err==36 else 'open' if not err else 'failed'
   if self.phase=='failed':self.error=err
   return err,0,b''
  if op==262:
   data=info152(self.sock)[:n]
   return 0,len(data),data
  if op==118:
   self.ready()
   result=self.error;self.error=0
   return 0,result,b''
  if op==105:
   opt={1:(socket.IPPROTO_TCP,socket.TCP_NODELAY),2:(socket.SOL_SOCKET,socket.SO_KEEPALIVE),3:(socket.SOL_SOCKET,socket.SO_SNDBUF),4:(socket.SOL_SOCKET,socket.SO_RCVBUF),
        5:(socket.IPPROTO_TCP,socket.TCP_KEEPIDLE),6:(socket.IPPROTO_TCP,socket.TCP_KEEPINTVL),7:(socket.IPPROTO_TCP,socket.TCP_KEEPCNT)}.get(n)
   if not opt or arg>4194304:return 22,0,b''
   self.sock.setsockopt(*opt,arg);return 0,0,b''
  if op==134 and arg<=2:self.sock.shutdown(arg);return 0,0,b''
  if self.phase!='open':return 35 if self.phase=='pending' else 57,0,b''
  if op==4:return 0,self.sock.send(payload,socket.MSG_NOSIGNAL),b''
  if op==3:
   data=self.sock.recv(n,socket.MSG_PEEK if arg&2 else 0)
   return 0,len(data),data
  return 45,0,b''
def serve(fd,dnsfd):
 page=mmap.mmap(fd,SIZE*N);dns=mmap.mmap(dnsfd,4096,access=mmap.ACCESS_READ)
 channels=[Channel() for _ in range(N)]
 while True:
  for i,ch in enumerate(channels):
   off=i*SIZE
   if page[off]==1:
    op,n,arg=struct.unpack_from('<III',page,off+4)
    try:
     if n>65536:raise OSError(errno.EINVAL,'size')
     payload=page[off+64:off+64+n] if op in (4,98) else b''
     err,result,answer=ch.call(op,n,arg,payload,dns)
    except OSError as e:err,result,answer=darwin(e.errno),0,b''
    if answer:page[off+64:off+64+len(answer)]=answer
    struct.pack_into('<III',page,off+16,err,result,ch.ready())
    struct.pack_into('<I',page,off,2)
   elif ch.sock:struct.pack_into('<I',page,off+24,ch.ready())
  if select.select([0],[],[],.002 if any(c.sock for c in channels) else .015)[0]:return
def connect(dnsfd):
 import subprocess,atexit
 fd=os.memfd_create('muse-tcp',os.MFD_ALLOW_SEALING|os.MFD_CLOEXEC)
 os.ftruncate(fd,N*SIZE)
 fcntl.fcntl(fd,fcntl.F_ADD_SEALS,fcntl.F_SEAL_SHRINK|fcntl.F_SEAL_GROW|fcntl.F_SEAL_SEAL)
 p=subprocess.Popen(['setpriv','--reuid=nobody','--regid=nogroup','--clear-groups','--no-new-privs','/usr/bin/python3','-I','-c',Path(__file__).read_text(),str(fd),str(dnsfd)],pass_fds=(fd,dnsfd),stdin=subprocess.PIPE,env={})
 def stop():
  p.stdin.close()
  try:p.wait(timeout=3)
  except subprocess.TimeoutExpired:p.terminate();p.wait()
 atexit.register(stop)
 return fd
if __name__=='__main__':serve(int(sys.argv[1]),int(sys.argv[2]))
