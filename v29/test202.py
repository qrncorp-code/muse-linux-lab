from pathlib import Path
import sys,struct,subprocess,base64
text='включи только маяк верни точную команду 202'
src=Path(sys.argv[1] if len(sys.argv)>1 else 'xclient.py').read_text().split('channel12=socket.socket')[0]
src+="""
import subprocess,base64
subprocess.run(['setxkbmap','-layout','us,ru','-variant',',mac'],check=True)
wid=create(d,root,0,0,400,200,0,0,0)
api('XSelectInput',I,P,W,W)(d,wid,3)
api('XMapWindow',I,P,W)(d,wid)
api('XSetInputFocus',I,P,W,I,W)(d,wid,1,0)
api('XSync',I,P,I)(d,0)
shown11=True
class Channel:
 def send(self,msg):print(base64.b64encode(msg).decode())
channel12=Channel()
xt=c.CDLL('libXtst.so.6')
def group(n):
 assert api('XkbLockGroup',I,P,I,I)(d,256,n)
 api('XSync',I,P,I)(d,0)
def tap(k):
 key=api('XKeysymToKeycode',I,P,W)(d,k)&255
 for pressed in [1,0]:xt.XTestFakeKeyEvent(P(d),key,pressed,0)
group(1)
for ch in sys.argv[1]:
 k='qwertyuiop[]asdfghjkl;'+chr(39)+'zxcvbnm,. '
 if ch.isdigit():tap(ord(ch))
 else:tap(ord(k['йцукенгшщзхъфывапролджэячсмитьбю '.index(ch)]))
tap(0xff51)
group(0)
tap(ord('a'))
api('XSync',I,P,I)(d,0)
respond(2,wid,False)
"""
raw=subprocess.check_output(['bash','../desk','xvfb-run','-a','python3','-c',src,text],timeout=10)
events=[base64.b64decode(line) for line in raw.splitlines()[1:]]
print('text events',sum(e[0]==7 for e in events),'physical events',sum(e[0] in (2,3) for e in events))
assert [e[0] for e in events[-4:]]==[2,3,2,3]
assert all(e[0]==7 for e in events[:-4])
assert b''.join(e[9:] for e in events[:-4]).decode()==text
# Reuse the isolated WebKit harness with the actual packets from X11.
s=Path('test51.py').read_text()
s=s[:s.index(" text='Привет")] + """ for e in events[:-4]*10:
  p.stdin.write(bytes(4)+e)
 text=text*10
""" +s[s.index(' result=evaluate51'):]
exec(s)
