"""Read-only verification of a single AT-SPI grant. Only counts leave the probe."""
import os,time,sys,struct,json
import linux_ax146 as ax
def sample(scope):
 from linux_metadata198 import Windows
 auth=ax.permission(scope)
 if not auth:raise ValueError
 reader=ax.Reader()
 source=Windows(0)
 try:
  buf=struct.pack('<I',2)+source.snapshot()
  match,paths,rows=reader.collect(auth[0],buf,ax.may_press(auth))
  if ax.permission(scope)!=auth:raise ValueError
  if reader.match(reader.find(auth[0]),struct.pack('<I',4)+source.snapshot(),match[0])!=match:raise ValueError
  return len(paths),sum(bool(flags&2) for _,flags,*_ in ax.ROW.iter_unpack(rows))
 finally:
  reader.d.close();source.d.close()

def attach(dialog,extra,current_target,status):
 import subprocess,threading
 from gi.repository import GLib,Gtk,Pango
 bar=Gtk.Box(spacing=7)
 label=Gtk.Label(xalign=0)
 label.set_ellipsize(Pango.EllipsizeMode.END)
 label.set_max_width_chars(52)
 bar.pack_start(label,True,True,0)
 probe=Gtk.Button(label='Проверить окно')
 revoke=Gtk.Button(label='Отозвать')
 for b in (probe,revoke):bar.pack_start(b,False,False,0)
 extra.pack_start(bar,False,False,0)
 active=True
 last=None
 report=''
 busy=False
 deadline=0
 def selected():
  try:
   t=current_target()
   return ax.identity(t[0]) if t else None
  except Exception:return None
 def render(*_):
  nonlocal last,report
  if not active:return False
  grant=ax.permission()
  who=selected() if grant else None
  if last!=(grant,who):
   if last and last[0] and not grant and status.get_text().startswith(('Чтение и нажатия на ', 'Только чтение на ')):status.set_text('Разрешение больше не действует.')
   report=''
   last=(grant,who)
  same=bool(grant and grant[0]==who)
  if not grant:msg='Доступ Muse к окнам не выдан'
  else:
   left=max(0,int(grant[1]-time.monotonic()))
   msg=('Чтение и нажатия' if ax.may_press(grant) else 'Только чтение') if same else 'Доступ выдан другому окну'
   msg+=f' · {left//60}:{left%60:02d}'
   if same and report and time.monotonic()<deadline:msg+=' · '+report
  label.set_text(msg);label.set_tooltip_text(msg)
  revoke.set_sensitive(same)
  probe.set_sensitive(same and not busy)
  return True
 def stop(*_):
  nonlocal active
  active=False
 def remove(*_):
  if last and last[0] and last[0]==ax.permission() and selected()==last[0][0]:
   try:
    ax.revoke()
    status.set_text('Доступ Muse отозван.')
   except OSError:status.set_text('Отозвать доступ не удалось. Проверьте разрешение.')
  render()
 def check(*_):
  nonlocal busy,report
  render()
  if not probe.get_sensitive():return
  request=last
  busy=True;report=''
  probe.set_label('Проверяю…');render()
  scope=ax.path('muse').stem[len('linux-ax-'):]
  def done(msg):
   nonlocal busy,report,deadline
   if not active:return False
   busy=False;probe.set_label('Проверить окно')
   render()
   if request==last:report=msg;deadline=time.monotonic()+15
   render()
   return False
  def work():
   msg='Окно недоступно'
   try:
    command=[sys.executable,'-I','-m','linux_grants198',scope]
    if __file__.endswith('/v29/linux_grants198.py'):
     command=[sys.executable,'-I','-c','import sys,runpy;sys.path.insert(0,sys.argv.pop(1));import windows144;sys.modules["linux_metadata198"]=windows144;runpy.run_module("linux_grants198",run_name="__main__")',os.path.dirname(__file__),scope]
    r=subprocess.run(command,stdin=subprocess.DEVNULL,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,timeout=4,check=True)
    count,buttons=json.loads(r.stdout)
    if 0<=buttons<=count<=128:msg=f'Элементов {count} · Доступно кнопок {buttons}'
   except (OSError,ValueError,TypeError,subprocess.SubprocessError):pass
   GLib.idle_add(done,msg)
  threading.Thread(target=work,daemon=True).start()
 dialog.connect('destroy',stop)
 revoke.connect('clicked',remove)
 probe.connect('clicked',check)
 render()
 GLib.timeout_add(1000,render)
 return render,probe,revoke,label
if __name__=='__main__':
 try:print(json.dumps(sample(sys.argv[1])))
 except Exception:sys.exit(1)
