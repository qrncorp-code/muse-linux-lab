import gi,os,sys
gi.require_version('Gtk','3.0')
from gi.repository import Gtk,GLib
w=Gtk.Window(title='Тест Linux 146')
b=Gtk.Box(orientation=Gtk.Orientation.VERTICAL);w.add(b)
b.add(Gtk.Button(label='Проверка · Test'))
b.add(Gtk.CheckButton(label='Далее'))
for secret in [False,True]:
 e=Gtk.Entry();e.set_text('should never be exposed');e.set_visibility(not secret);b.add(e)
w.show_all()
GLib.io_add_watch(0,GLib.IO_IN|GLib.IO_HUP,lambda *_:Gtk.main_quit())
print(os.getpid(),flush=True)
Gtk.main()
