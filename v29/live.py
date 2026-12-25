import os,struct
fd=os.memfd_create("muse-view",os.MFD_CLOEXEC)
size=900*628*4
os.ftruncate(fd,size+8)
seq=0
def publish(image):
 global seq
 buf=image.convert('RGBA').tobytes('raw','BGRA')
 if len(buf)!=size:return
 seq+=2
 os.pwrite(fd,struct.pack('<Q',seq-1),0)
 if os.pwrite(fd,buf,8)==size:os.pwrite(fd,struct.pack('<Q',seq),0)
import socket
events,send_events=socket.socketpair(socket.AF_UNIX,socket.SOCK_DGRAM)
