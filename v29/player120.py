import base64,os,sys
if not os.getuid():raise SystemExit(1)
data=base64.b64decode(sys.stdin.buffer.read(90000001),validate=True)
if data[4:8]!=b'ftyp' or len(data)>67108864:raise SystemExit(2)
fd=os.memfd_create('Muse.mp4',0)
with os.fdopen(fd,'wb',closefd=False) as f:f.write(data)
os.lseek(fd,0,0)
os.execv('/usr/bin/ffplay',['ffplay','-autoexit','-v','error','-window_title','Muse · Video','-vf','scale=min(880\\,iw):-2','-protocol_whitelist','file','-f','mov',f'/proc/self/fd/{fd}'])
