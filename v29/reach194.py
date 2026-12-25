"""One startup measurement on the approved gateway. No HTTP or account data."""
import os,sys,ssl,socket,ipaddress,time,struct,subprocess,fcntl
from pathlib import Path
def read_dns(fd):
 raw=os.pread(fd,80,160)
 seq,when,ipv4=struct.unpack_from('<I4xQ16s',raw)
 if not seq or seq%2 or not 0<=time.monotonic_ns()-when<90_000_000_000:return
 if os.pread(fd,4,160)!=raw[:4]:return
 ip=ipaddress.IPv4Address(ipv4.rstrip(b'\0').decode())
 if ip.is_global and not ip.is_multicast:return seq,str(ip)
def measure(fd):
 end=time.monotonic()+2
 while time.monotonic()<end:
  try:r=read_dns(fd)
  except ValueError:r=None
  if r:break
  time.sleep(.1)
 else:return
 seq,addr=r
 ctx=ssl.create_default_context()
 with socket.create_connection((addr,443),timeout=3) as sock:
  with ctx.wrap_socket(sock,server_hostname='hatch.metaaivm.com') as tls:
   if tls.getpeername()[0]!=addr or not tls.getpeercert():return
   if read_dns(fd)==r:return struct.pack('<IIQ',1,seq,time.monotonic_ns())
def connect(dns):
 fd=os.memfd_create('reach194',os.MFD_CLOEXEC|os.MFD_ALLOW_SEALING)
 try:
  data=b''
  try:
   res=subprocess.run(['setpriv','--reuid=nobody','--regid=nogroup','--clear-groups','--no-new-privs','/usr/bin/python3','-I','-c',Path(__file__).read_text(),str(dns)],env={},cwd='/',pass_fds=(dns,),timeout=7,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL)
   if res.returncode==0 and len(res.stdout)==16:data=res.stdout
  except (OSError,subprocess.TimeoutExpired):pass
  os.write(fd,data or bytes(16))
  fcntl.fcntl(fd,fcntl.F_ADD_SEALS,fcntl.F_SEAL_WRITE|fcntl.F_SEAL_SEAL|fcntl.F_SEAL_GROW|fcntl.F_SEAL_SHRINK)
  return os.open('/proc/self/fd/'+str(fd),os.O_RDONLY)
 finally:os.close(fd)
if __name__=='__main__':
 try:sys.stdout.buffer.write(measure(int(sys.argv[1])) or b'')
 except (OSError,ValueError):pass
