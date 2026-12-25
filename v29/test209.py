"""Real GTK permissions under a private grant scope and temporary test window."""
from pathlib import Path
from unittest.mock import patch
import desktop75,time
for kind in ('access209','screen209'):
 line=('DESK125 '+kind+'\n').encode()
 with patch.object(desktop75,'launch') as launch:
  state={'desktop75':True,'click75':time.monotonic()-5}
  assert not desktop75.action125(state,line)
  state['click75']=time.monotonic()
  assert not desktop75.action125(state,line+b'x')
  assert desktop75.action125(state,line)
  assert not desktop75.action125(state,line)
  launch.assert_called_once_with(kind)
 assert desktop75.command(kind,'')==['/usr/local/bin/linux-windows','--'+kind]
 try:desktop75.command(kind,'extra')
 except ValueError:pass
 else:raise AssertionError
s=Path('test198.py').read_text()
s=s[:s.index(' choose146(2)')]+"""
 assert primary209.get_sensitive() and not press.get_visible()
 def respond209(choice):
  def accept():
   for w in Gtk.Window.list_toplevels():
    if screen209 and isinstance(w,Gtk.MessageDialog):
     w.response(choice);return False
    if w.get_title()=='Доступ Muse к окну Linux':
     assert bool(w.get_widget_for_response(3))!=screen209
     w.response(choice);return False
   return True
  GLib.timeout_add(80,accept)
  primary209.clicked()
 respond209(Gtk.ResponseType.CANCEL)
 assert not access.permission() and not watch206
 if screen209:
  access.grant(identity[0],seconds=120,press=True)
  existing=access.permission()
  respond209(Gtk.ResponseType.OK)
  assert watch206 and image.get_pixbuf() and access.permission()==existing,status.get_text()
  assert 50<watch206[3]-time.monotonic()<=60
  motion206.clicked()
  assert not watch206 and not image.get_pixbuf() and access.permission()==existing
  assert primary209.get_sensitive()
  access.revoke()
  respond209(Gtk.ResponseType.OK)
  assert watch206 and not access.permission()
  combo.set_active(-1)
  assert not watch206 and not image.get_pixbuf()
  print('Screen consent, pixels, stop, selection, grant isolation OK',flush=True)
 else:
  respond209(3)
  assert access.may_press(access.permission())
  assert not probe198.get_sensitive()
  loop=GLib.MainLoop()
  def done():
   if probe198.get_sensitive():loop.quit();return False
   return True
  GLib.timeout_add(100,done);loop.run()
  assert 'Доступно кнопок 2' in label198.get_text(),label198.get_text()
  revoke198.clicked()
  assert not access.permission()
  print('Access grant, probe, revoke OK',flush=True)
"""+s[s.index(' GLib.idle_add(lambda:dialog.response'):]
for mode in ('screen209','access209'):
 exec(s.replace('preview72(None,standalone=True)','preview72(None,standalone=True,guide209="'+mode+'")'))
