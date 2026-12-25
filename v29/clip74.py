"""Own the desktop clipboard until replacement or renderer shutdown."""
import os,sys,gi,struct
gi.require_version('Gtk','3.0')
gi.require_version('Gdk','3.0')
from gi.repository import Gdk,Gtk,GLib

def serve():
 clip=Gtk.Clipboard.get(Gdk.SELECTION_CLIPBOARD)
 stream=sys.stdin.buffer
 size=stream.read(4)
 if len(size)!=4:return
 n,=struct.unpack('<I',size)
 if not 0<n<=32768:return
 raw=stream.read(n)
 if len(raw)!=n or b'\0' in raw:return
 value=raw.decode('utf8')
 clip.set_text(value,-1)
 display=Gdk.Display.get_default()
 display.sync()
 owner=Gdk.selection_owner_get(Gdk.SELECTION_CLIPBOARD)
 def check(*args):
  if Gdk.selection_owner_get(Gdk.SELECTION_CLIPBOARD)!=owner:Gtk.main_quit()
 def closed(*args):
  Gtk.main_quit()
  return False
 clip.connect('owner-change',check)
 GLib.io_add_watch(0,GLib.IO_HUP|GLib.IO_ERR,closed)
 Gtk.main()
if __name__=='__main__':serve()
