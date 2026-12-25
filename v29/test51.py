import struct,base64,json,subprocess,signal
signal.alarm(55)
def pack(b):return struct.pack('<I',len(b))+b
html=b'<!doctype html><title>Local bridge test</title><body>Test</body>'
with subprocess.Popen(['bash','isolated'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL) as p:
 p.stdin.write(b'https://example.invalid/'.ljust(2048,b'\0')+pack(b'')+pack(html))
 p.stdin.flush()
 for line in p.stdout:
  if line.strip()==b'Browser finished':break
 else:raise RuntimeError('Engine failed to initialize')
 results=set()
 def evaluate51(i,cmd):
  p.stdin.write(pack(cmd.encode()));p.stdin.flush()
  for line in p.stdout:
   if not line.startswith(b'RELAY '):continue
   b=base64.b64decode(line[6:])
   if b[0]!=0:continue
   assert struct.unpack_from('<BIB',b)==(0,i,1)
   return json.loads(b[6:])
 assert evaluate51(0,'document.body.contentEditable="true";document.body.textContent="";document.body.focus();1')==1
 text='Привет + tiếng Việt 🌟'
 for value in (text,'\n','a'*255):
  raw=value.encode()
  p.stdin.write(bytes(4)+struct.pack('<BHHI',7,0,0,len(raw))+raw)
 result=evaluate51(1,'document.body.textContent')
 assert result==text,repr(result)
 p.stdin.close()
 for line in p.stdout:pass
 assert p.wait()==0
 print('WebKit UTF-8 insertion OK')
