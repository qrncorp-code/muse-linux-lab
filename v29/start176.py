"""Allow native startup to get ahead of the first WebKit ready event."""
import time
def wait_for_gateway(path,limit=8):
 end=time.monotonic()+limit
 try:
  with open(path,'rb') as log:
   while time.monotonic()<end:
    for line in log:
     if line.startswith(b'Native151 opened=1 '):return True
     if line.startswith((b'Browser state ',b'Startup input85',b'Muse trial ')):return False
    time.sleep(.1)
 except OSError:pass
 return False
