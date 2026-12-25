import os,sys,tempfile,socket,struct,subprocess,signal,base64
signal.alarm(25)
def frame(data):return struct.pack('<I',len(data))+data
with tempfile.TemporaryDirectory(dir='/run') as d,socket.socket(socket.AF_UNIX) as s:
 e=d+'/socket';s.bind(e);s.listen()
 with subprocess.Popen(['bash','isolated'],env=dict(os.environ,LINK57=e),stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL) as p:
  p.stdin.write(b'https://muse.ai/'.ljust(2048,b'\0')+frame(b'')+frame(b'<html><body>Local fixture</body></html>'))
  p.stdin.flush()
  for l in p.stdout:
   if l.strip()==b'Browser finished':break
  req=frame(b'window.webkit.messageHandlers.endoHatch.postMessage({action:"saveFile",filename:"test.txt",dataBase64:"YWJj"});1')
  p.stdin.write(req);p.stdin.flush()
  for l in p.stdout:
   assert not l.startswith(b'SAVE67 ')
   if l.startswith(b'RELAY ') and base64.b64decode(l[6:])[0]==0:break
  p.stdin.write(bytes(4)+struct.pack('<BHHI',4,56,40,1)+bytes(4)+struct.pack('<BHHI',5,56,40,1)+req);p.stdin.flush()
  for l in p.stdout:
   if l.startswith(b'SAVE67 '):
    assert l.strip()==b'SAVE67 dGVzdC50eHQ= YWJj';break
  else:raise AssertionError
  p.stdin.close()
  for l in p.stdout:pass
  assert p.wait()==0
 print('Isolated WebKit save action and input check passed')
