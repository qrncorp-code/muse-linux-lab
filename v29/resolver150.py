"""Retry transient resolver failures without serving stale IPs or extending the allowlist."""
import os,mmap,time,threading,struct,fcntl,socket,ipaddress
HOSTS=('vm.muse.ai','vm.meta.ai','hatch.metaaivm.com','gateway.meta.ai')
def resolve(host):
 try:
  peers=socket.getaddrinfo(host,443,type=socket.SOCK_STREAM)
 except socket.gaierror as err:
  return b'',b'',err.errno==socket.EAI_AGAIN
 except OSError:
  return b'',b'',True
 result={4:b'',6:b''}
 for _,_,_,_,peer in peers:
  try:ip=ipaddress.ip_address(peer[0])
  except ValueError:continue
  if ip.is_global and not ip.is_multicast and not result[ip.version]:
   result[ip.version]=str(ip).encode()
 return result[4],result[6],False

def addresses(host):
 return resolve(host)[:2]

def update(page,i,lookup=resolve,sleep=time.sleep):
 seq=0
 retry=0
 off=i*80
 while True:
  a,b,transient=lookup(HOSTS[i])
  seq=2 if seq>=0xfffffffe else seq+2
  struct.pack_into('<I',page,off,seq-1)
  struct.pack_into('<Q16s48s',page,off+8,time.monotonic_ns(),a,b)
  struct.pack_into('<I',page,off,seq)
  if transient and retry<3:
   sleep((.5,2,5)[retry])
   retry+=1
  else:
   retry=0
   sleep(60)

def connect():
 fd=os.memfd_create('gateway-resolution',os.MFD_CLOEXEC|os.MFD_ALLOW_SEALING)
 try:
  os.ftruncate(fd,4096)
  fcntl.fcntl(fd,fcntl.F_ADD_SEALS,fcntl.F_SEAL_SHRINK|fcntl.F_SEAL_GROW|fcntl.F_SEAL_SEAL)
  page=mmap.mmap(fd,4096)
  ro=os.open('/proc/self/fd/'+str(fd),os.O_RDONLY)
 finally:os.close(fd)
 for i in range(len(HOSTS)):
  threading.Thread(target=update,args=(page,i),daemon=True).start()
 return ro
