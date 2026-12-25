import picker66 as m
from types import SimpleNamespace as NS
import os
class Widget:
 path='/button'
 app=NS(bus_name=':1.42')
 def get_process_id(self):return os.getpid()
 def get_name(self):return 'Далее · Continue'
 actionable=True
 def get_interfaces(self):return ['Action'] if self.actionable else []
 def get_n_actions(self):
  assert self.actionable
  return 1
 def get_action_name(self,i):return 'click'
class Fake:
 incomplete=False
 enabled=True
 copies=1
 duplicate=False
 title='Программа'
 delivered=0
 def windows(self):
  yield w,self.title
  if self.duplicate:yield w,self.title
 def controls(self,win):
  for n in range(self.copies):
   yield w,dict(label=w.get_name(),role='button',state=['enabled'] if self.enabled else [])
 def activate(self,*args):self.delivered+=1;return True
w=Widget();f=Fake()
m.Desktop72=lambda:f
wid=m.desktop116()['windows'][0]['window_id']
cid=m.desktop116(wid)['controls'][0]['control_id']
assert cid and m.desktop116(wid,cid)['delivered']
for k,v in [('enabled',False),('copies',2),('incomplete',True),('title','Different'),('duplicate',True)]:
 old=getattr(f,k);setattr(f,k,v)
 try:m.desktop116(wid,cid)
 except ValueError:pass
 else:raise AssertionError(k)
 setattr(f,k,old)
w.actionable=False
assert m.desktop116(wid)['controls'][0]['control_id'] is None
try:m.desktop116(wid,cid)
except ValueError:pass
else:raise AssertionError('withdrawn AT-SPI action')
assert f.delivered==1
print('Disabled, ambiguous, partial, changed and duplicate windows rejected')
