import os,sys,gi,subprocess as sp,threading,signal,time,stat,array
gi.require_version('Gtk','3.0')
from gi.repository import Gtk,GLib
LIMIT=32000*180
def decode(path):
 with open(path,'rb',opener=lambda p,f:os.open(p,f|os.O_NONBLOCK|os.O_NOFOLLOW)) as src:
  st=os.fstat(src.fileno())
  if not stat.S_ISREG(st.st_mode) or st.st_size>64*1024*1024:raise ValueError
  # Decode only local media via stdin, never playlists or external URLs.
  data=sp.check_output(['ffmpeg','-nostdin','-v','error','-protocol_whitelist','pipe','-format_whitelist','wav,mp3,ogg,flac,mov,matroska,webm,aac','-i','pipe:0','-vn','-ac','1','-ar','16000','-t','181','-f','s16le','-'],stdin=src,stderr=sp.DEVNULL,timeout=25)
  if not 3200<=len(data)<=LIMIT:raise ValueError
  return data
class Voice:
 def __init__(self):
  self.proc=None;self.busy=False;self.closed=False
  self.w=w=Gtk.Dialog(title='Диктовка Linux')
  w.set_default_size(490,305);w.set_keep_above(True);w.set_position(Gtk.WindowPosition.CENTER)
  w.add_buttons('Отмена',Gtk.ResponseType.CANCEL,'Вставить текст',Gtk.ResponseType.OK)
  box=w.get_content_area();box.set_border_width(16);box.set_spacing(10)
  self.status=Gtk.Label(label='Вход сервера или файл до 3 минут · Распознавание на Linux',xalign=0)
  self.status.set_line_wrap(True);box.add(self.status)
  row=Gtk.Box(spacing=10);box.add(row)
  self.rec=Gtk.Button(label='Начать запись');self.pick=Gtk.Button(label='Выбрать аудио')
  row.add(self.rec);row.add(self.pick)
  self.level=Gtk.LevelBar();box.add(self.level)
  self.text=Gtk.TextView();self.text.set_wrap_mode(Gtk.WrapMode.WORD_CHAR)
  scroll=Gtk.ScrolledWindow();scroll.add(self.text);box.pack_start(scroll,True,True,0)
  self.buf=self.text.get_buffer();self.buf.connect('changed',self.check)
  self.rec.connect('clicked',self.record);self.pick.connect('clicked',self.choose)
  self.check()
 def value(self):return self.buf.get_text(*self.buf.get_bounds(),True).strip()
 def check(self,*_):
  value=self.value()
  self.w.set_response_sensitive(Gtk.ResponseType.OK,not self.busy and 0<len(value.encode())<=65536)
  self.pick.set_sensitive(not self.busy and not value)
  self.rec.set_sensitive(self.proc is not None or not self.busy and not value)
  self.text.set_editable(not self.busy)
 def done(self,msg,text=''):
  if self.closed:return False
  self.busy=False;self.proc=None;self.level.set_value(0);self.rec.set_label('Начать запись')
  self.status.set_text(msg);self.buf.set_text(text);self.check()
  return False
 def worker(self,path=None,p=None):
  try:
   if p:
    buf=bytearray()
    while len(buf)<LIMIT:
     chunk=p.stdout.read(3200)
     if not chunk:break
     buf.extend(chunk)
     peak=max(map(abs,array.array('h',chunk)),default=0)
     GLib.idle_add(self.progress,len(buf)//32000,min(1.,peak/10000))
    if p.poll() is None:p.terminate()
    p.wait(timeout=3)
    if not buf:raise ValueError
    if len(buf)<3200 or max(map(abs,array.array("h",buf)),default=0)<33:
     GLib.idle_add(self.done,'Нет сигнала на входе сервера. Выберите аудиофайл или проверьте источник.')
     return
    data=bytes(buf)
   else:data=decode(path)
   if self.closed:return
   GLib.idle_add(self.processing)
   result=sp.check_output(['/opt/muse-test/voice-env/bin/python','-I','/usr/local/libexec/speech138.py'],input=data,stderr=sp.DEVNULL,timeout=150).decode().strip()
   GLib.idle_add(self.done,'Проверьте текст перед вставкой.' if result else 'Речи не обнаружено. Проверьте вход или выберите файл.',result)
  except Exception:
   if p and p.poll() is None:p.kill();p.wait()
   GLib.idle_add(self.done,'Ошибка аудио. Проверьте устройство, формат и длину записи.')
 def progress(self,t,peak):
  if not self.closed:
   self.level.set_value(peak);self.status.set_text(f'Запись с входа сервера · {t} с из 180')
  return False
 def processing(self):
  if not self.closed:
   self.proc=None;self.check();self.status.set_text('Распознаём речь на Linux…')
  return False
 def record(self,*_):
  if self.proc:
   if self.proc.poll() is None:self.proc.send_signal(signal.SIGINT)
   self.rec.set_sensitive(False);return
  if self.busy:return
  try:self.proc=sp.Popen(['/usr/bin/timeout','-k','2','185','/usr/bin/pw-record','--rate','16000','--channels','1','--format','s16','-'],env=dict(os.environ,PIPEWIRE_RUNTIME_DIR='/run/muse-audio138'),stdout=sp.PIPE,stderr=sp.DEVNULL)
  except OSError:return self.done('Нет доступа к PipeWire.')
  self.busy=True;self.rec.set_label('Остановить');self.check()
  threading.Thread(target=self.worker,args=(None,self.proc),daemon=True).start()
 def choose(self,*_):
  dlg=Gtk.FileChooserDialog(title='Аудиофайл',transient_for=self.w,action=Gtk.FileChooserAction.OPEN)
  dlg.add_buttons('Назад',Gtk.ResponseType.CANCEL,'Распознать',Gtk.ResponseType.OK)
  try:
   if dlg.run()!=Gtk.ResponseType.OK:return
   path=dlg.get_filename()
  finally:dlg.destroy()
  self.busy=True;self.check();self.processing()
  threading.Thread(target=self.worker,args=(path,),daemon=True).start()
 def run(self):
  self.w.show_all()
  try:
   if self.w.run()==Gtk.ResponseType.OK and not self.busy:return self.value()
   return ''
  finally:
   self.closed=True
   if self.proc and self.proc.poll() is None:
    self.proc.terminate()
    try:self.proc.wait(timeout=2)
    except sp.TimeoutExpired:self.proc.kill();self.proc.wait()
   self.w.destroy()
if __name__=='__main__':sys.stdout.buffer.write(Voice().run().encode())
