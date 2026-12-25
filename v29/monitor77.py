#!/usr/bin/python3 -I
from pathlib import Path
import os,sys,subprocess,stat
states={'ready':'Готово','handshake':'Подключение','connecting':'Подключение','signed_out':'Нужен вход','unavailable':'Недоступно','offline':'Нет связи'}
def pulse93(source='/run/muse-pulse/status.json',now=None):
 import time,json
 try:
  with open(source,'rb') as f:d=json.loads(f.read(1024))
  age=(time.monotonic() if now is None else now)-d['time']
  if not 0<=age<9:raise ValueError
  title={'direct':'Окно получает кадры WebKit','reader':'Нет чтения кадров в X11','moving':'Кадры обновляются','display':'Нет новых нативных кадров','webkit':'WebKit без новых кадров','both':'Нет новых кадров','starting':'Запуск','waiting':'Ожидание запуска'}[d['mode']]
  state=d.get('state')
  connected=state in ('online','connected')
  link='В сети' if connected else 'Подключение' if state in ('connecting','reconnecting') else 'Нет связи' if state in ('error','offline','disconnected') else 'Нет данных'
  n=d.get('agents')
  count=str(n) if connected and type(n) is int and 0<=n<=100000 else '—'
  details='Обновление окна и WebKit проверяется каждые 2 секунды'
  if d.get('display') is not None and d.get('webkit') is not None:
   details=f"Нативные кадры — {int(d['display'])} с, WebKit — {int(d['webkit'])} с"
  if d.get('reader') is not None:details+=f", X11 — {int(d['reader'])} с"
  if d['mode']=='direct' and int(d['display'])>=20:
   return f"Нативное окно без кадров {int(d['display'])} с",link,'—',details+' · Работает только вывод WebKit. Сведения об агентах могут устареть.',False
  return title,link,count,details,d['mode'] in ('moving','direct') and connected
 except (OSError,KeyError,TypeError,ValueError,OverflowError,RecursionError):
  return 'Нет свежих данных','—','—','Служба диагностики не ответила',False

def resources83(source='/proc/meminfo'):
 try:
  stats={}
  for row in Path(source).read_text().splitlines():
   fields=row.split()
   if len(fields)==3 and fields[0] in ('MemTotal:','MemAvailable:') and fields[2]=='kB':
    stats[fields[0]]=int(fields[1])
  total,free=stats['MemTotal:'],stats['MemAvailable:']
  if total<=0 or not 0<=free<=total:return None
  return free/1048576,total/1048576
 except (OSError,ValueError,KeyError):return None
def memory103(mem='/proc/meminfo',psi='/proc/pressure/memory'):
 import math
 parts=[]
 try:
  d={}
  for line in Path(mem).read_text().splitlines():
   fields=line.split()
   if len(fields)==3 and fields[0] in ('SwapFree:','SwapTotal:') and fields[2]=='kB':d[fields[0]]=int(fields[1])
  total,free=d['SwapTotal:'],d['SwapFree:']
  if total>=free>=0:parts.append(f'Подкачка {(total-free)/1048576:.1f}/{total/1048576:.1f} ГиБ' if total else 'Без подкачки')
 except (OSError,KeyError,ValueError,OverflowError):pass
 try:
  line=next(l for l in Path(psi).read_text().splitlines() if l.startswith('some '))
  pressure=float(dict(kv.split('=',1) for kv in line.split()[1:])['avg10'])
  if math.isfinite(pressure) and 0<=pressure<=100:parts.append(f'Задержки {pressure:.2f}%')
 except (OSError,KeyError,ValueError,StopIteration):pass
 return '  ·  '.join(parts) or 'Нет данных о нагрузке на память'

def parse85(text):
 result={}
 for block in text.split('\n\n'):
  row=dict(l.split('=',1) for l in block.splitlines() if '=' in l)
  if row.get('ActiveState')!='active':continue
  unit=row.get('Id','')
  if unit.startswith('muse24@'):key='Muse'
  elif unit.startswith('run-u') and row.get('RuntimeMaxUSec')=='infinity' and ':/run/muse57.sock:' in row.get('BindReadOnlyPaths',''):key='WebKit'
  else:continue
  mem,used,cap=[row.get(k,'') for k in ('MemoryCurrent','TasksCurrent','TasksMax')]
  if not all(x.isdigit() and len(x)<20 for x in (mem,used)):continue
  limit=int(cap) if cap.isdigit() and len(cap)<20 else None if cap=='infinity' else '—'
  result.setdefault(key,[]).append((int(mem),int(used),limit))
 return {k:v[0] for k,v in result.items() if len(v)==1}

def stats85():
 fields='Id,ActiveState,RuntimeMaxUSec,BindReadOnlyPaths,MemoryCurrent,TasksCurrent,TasksMax'
 try:
  out=subprocess.check_output(['/usr/bin/systemctl','show','--state=running','-p',fields,'run-u*.service','muse24@*.service'],stderr=subprocess.DEVNULL,text=True,timeout=1)
  return parse85(out)
 except (OSError,subprocess.SubprocessError,ValueError):return {}
def status():
 folder=Path('/run/user')/str(os.getuid())/'muse-chrome'
 try:items=list(folder.iterdir())
 except OSError:return 'offline'
 result='offline'
 for p in items:
  if not p.name.isdigit():continue
  try:
   st=p.lstat()
   if not stat.S_ISREG(st.st_mode) or st.st_size>32 or st.st_uid!=os.getuid():continue
   proc=Path('/proc')/p.name
   if proc.stat().st_uid!=os.getuid() or (proc/'comm').read_text().strip()!='muse-chrome77':continue
   parent=(proc/'stat').read_text().split(') ',1)[1].split()[1]
   if (Path('/proc')/parent/'comm').read_text().strip()!='chrome':continue
   value=p.read_text()
   if value=='ready':return value
   if value in states:result=value
  except (OSError,ValueError,IndexError):continue
 return result
def identity87(path):
 try:
  if path.name.startswith('.') or not path.name.isprintable() or path.resolve()!=path:return
  info=path.lstat()
  if stat.S_ISREG(info.st_mode) and info.st_uid==os.getuid():
   return info.st_mtime_ns,info.st_dev,info.st_ino,info.st_size,info.st_ctime_ns
 except (OSError,RuntimeError,ValueError):pass

def recent87(folder,query=''):
 import heapq,unicodedata
 def normalize(text):return unicodedata.normalize('NFC',text.casefold())
 needle=normalize(query.strip())
 def entries(fd):
  with os.scandir(fd) as items:
   for item in items:
    name=item.name
    if name.startswith('.') or not name.isprintable() or needle and needle not in normalize(name):continue
    try:info=item.stat(follow_symlinks=False)
    except OSError:continue
    if stat.S_ISREG(info.st_mode) and info.st_uid==os.getuid():
     yield (info.st_mtime_ns,info.st_dev,info.st_ino,info.st_size,info.st_ctime_ns),folder/name
 try:
  if folder.resolve()!=folder:return []
  fd=os.open(folder,os.O_RDONLY|os.O_DIRECTORY|os.O_NOFOLLOW)
  try:
   if os.fstat(fd).st_uid!=os.getuid():return []
   return heapq.nlargest(5,entries(fd))
  finally:os.close(fd)
 except (OSError,RuntimeError,ValueError):return []

def panel87(folder):
 from gi.repository import Gtk,Gdk,Gio,GLib,Pango
 panel=Gtk.Expander(label='Последние файлы')
 panel.set_resize_toplevel(True)
 body=Gtk.Box(orientation=Gtk.Orientation.VERTICAL,spacing=6)
 panel.add(body)
 feedback=Gtk.Label(xalign=0)
 feedback.set_name('muted')
 rows=Gtk.Box(orientation=Gtk.Orientation.VERTICAL,spacing=4)
 search=Gtk.SearchEntry()
 search.set_placeholder_text('Поиск файлов в проекте')
 search.set_max_length(255)
 body.add(search);body.add(rows);body.add(feedback)
 previous=None
 def item(key,path):
  row=Gtk.Box(spacing=6)
  def current():
   if identity87(path)==key:return True
   feedback.set_text('Файл изменился. Обновляю список…')
   GLib.idle_add(refresh)
   return False
  def copied(*_):
   if current():
    clip=Gtk.Clipboard.get(Gdk.SELECTION_CLIPBOARD)
    clip.set_text(str(path),-1);clip.store()
    feedback.set_text('Путь скопирован')
  def reveal(*_):
   if not current():return
   def result(bus,res):
    try:bus.call_finish(res);feedback.set_text('Файл показан в папке')
    except GLib.Error:feedback.set_text('Откройте папку кнопкой «Загрузки»')
   try:
    bus=Gio.bus_get_sync(Gio.BusType.SESSION,None)
    bus.call('org.freedesktop.FileManager1','/org/freedesktop/FileManager1','org.freedesktop.FileManager1','ShowItems',GLib.Variant('(ass)',([path.as_uri()],'')),None,Gio.DBusCallFlags.NONE,3000,None,result)
   except GLib.Error:feedback.set_text('Файловый менеджер недоступен')
  def drag(widget,context,data,info,stamp):
   if current():data.set_uris([path.as_uri()])
  show=Gtk.Button()
  name=Gtk.Label(label=path.name,xalign=0)
  name.set_ellipsize(Pango.EllipsizeMode.MIDDLE);name.set_max_width_chars(22)
  show.add(name);show.set_tooltip_text(f'Показать в папке • {path.name} • {key[3]} Б')
  show.connect('clicked',reveal)
  show.drag_source_set(Gdk.ModifierType.BUTTON1_MASK,[Gtk.TargetEntry.new('text/uri-list',0,1)],Gdk.DragAction.COPY)
  show.connect('drag-data-get',drag)
  copy=Gtk.Button(label='Путь');copy.set_tooltip_text('Скопировать путь к файлу')
  copy.connect('clicked',copied)
  row.pack_start(show,True,True,0);row.add(copy)
  if path.suffix.casefold()=='.txt' and 0<key[3]<=32768:
   name.set_max_width_chars(15)
   def copy_text(*_):
    if not current():return
    try:
     with os.fdopen(os.open(path,os.O_RDONLY|os.O_NONBLOCK|os.O_NOFOLLOW),'rb') as src:
      info=os.fstat(src.fileno())
      if not stat.S_ISREG(info.st_mode) or (info.st_dev,info.st_ino)!=key[1:3]:raise ValueError
      value=src.read(32769).decode('utf-8-sig')
     if not current() or len(value.encode())>32768 or not value.strip() or any(ord(x)<32 and x not in '\t\n\r' for x in value):raise ValueError
     clip=Gtk.Clipboard.get(Gdk.SELECTION_CLIPBOARD)
     clip.set_text(value,-1);clip.store()
     feedback.set_text('Текст скопирован  ·  Ctrl+V')
    except (OSError,ValueError):feedback.set_text('Не удалось прочитать текст')
   txt=Gtk.Button(label='Текст');txt.set_tooltip_text('Скопировать содержимое TXT')
   txt.connect('clicked',copy_text);row.add(txt)
  return row
 def show(found):
  nonlocal previous
  if previous==found:return
  previous=found
  for child in rows.get_children():child.destroy()
  for key,path in found:rows.add(item(key,path))
  feedback.set_text('Нажмите имя или перетащите файл' if found else 'Совпадений нет' if search.get_text() else 'Нет доступных файлов')
  rows.show_all()
 import threading
 busy=False
 again=False
 closed=False
 generation=0
 def complete(stamp,found):
  nonlocal busy,again
  busy=False
  if closed or not panel.get_expanded():return False
  if stamp==generation:show(found)
  if again:
   again=False
   refresh()
  return False
 def refresh(*_):
  nonlocal busy,again,generation,previous
  if closed:return False
  if not panel.get_expanded():
   generation+=1
   previous=None
   again=False
   search.set_text('')
   feedback.set_text('')
   for child in rows.get_children():child.destroy()
   return False
  if busy:
   again=True
   return False
  busy=True
  query=search.get_text()
  stamp=generation
  def scan():
   result=[]
   try:result=recent87(folder,query)
   finally:GLib.idle_add(complete,stamp,result)
  threading.Thread(target=scan,daemon=True).start()
  return False
 def changed(*_):
  nonlocal generation,previous
  generation+=1
  previous=None
  for child in rows.get_children():child.destroy()
  if panel.get_expanded():feedback.set_text('Поиск…')
 def destroy(*_):
  nonlocal closed
  closed=True
 search.connect('changed',changed)
 search.connect('search-changed',refresh)
 panel.connect('destroy',destroy)
 panel.connect('notify::expanded',refresh)
 return panel,refresh

def choose90(parent,projects):
 from gi.repository import Gtk
 dialog=Gtk.Dialog(title='Рабочая папка',transient_for=parent,modal=True)
 dialog.add_buttons('Отмена',Gtk.ResponseType.CANCEL,'Общая папка',90,'Выбрать',Gtk.ResponseType.OK)
 body=dialog.get_content_area()
 body.set_border_width(16);body.set_spacing(10)
 body.add(Gtk.Label(label='Выберите проект или введите имя нового',xalign=0))
 combo=Gtk.ComboBoxText.new_with_entry()
 try:
  for item in projects.existing():combo.append_text(item)
 except (OSError,ValueError):pass
 entry=combo.get_child()
 entry.set_placeholder_text('Название проекта')
 entry.set_max_length(120)
 entry.set_activates_default(True)
 body.add(combo)
 info=Gtk.Label(label='Вложения и результаты  ·  Downloads/Muse',xalign=0)
 info.set_name('muted')
 body.add(info)
 dialog.set_default_response(Gtk.ResponseType.OK)
 dialog.show_all()
 try:
  while True:
   answer=dialog.run()
   if answer not in (90,Gtk.ResponseType.OK):return
   try:return projects.choose(None if answer==90 else entry.get_text().strip())
   except (ValueError,OSError):info.set_text('Проверьте имя папки и права записи')
 finally:dialog.destroy()

def voice92(parent,projects,source=None,language='auto'):
 from gi.repository import Gtk,Gdk,GLib
 import base64,threading
 from linux_save92 import save67
 if source is None:
  pick=Gtk.FileChooserDialog(title='Выберите аудио или видео',transient_for=parent,modal=True,action=Gtk.FileChooserAction.OPEN)
  pick.add_buttons('Отмена',Gtk.ResponseType.CANCEL,'Распознать',Gtk.ResponseType.OK)
  pick.set_local_only(True)
  try:pick.set_current_folder(str(projects.active()))
  except (OSError,ValueError):pass
  types=Gtk.FileFilter();types.set_name('Аудио и видео')
  for kind in ('audio/*','video/*'):types.add_mime_type(kind)
  pick.add_filter(types)
  lang=Gtk.ComboBoxText()
  for code,name in [('auto','Определить язык'),('ru','Русский'),('en','English'),('vi','Tiếng Việt')]:lang.append(code,name)
  lang.set_active(0)
  line=Gtk.Box(spacing=14)
  line.add(lang);line.add(Gtk.Label(label='До 10 минут  ·  64 МиБ  ·  локально'))
  line.show_all();pick.set_extra_widget(line)
  try:
   if pick.run()!=Gtk.ResponseType.OK:return
   source=Path(pick.get_filename());language=lang.get_active_id()
  finally:pick.destroy()
 dialog=Gtk.Dialog(title='Расшифровка записи',transient_for=parent,modal=True)
 dialog.set_default_size(540,330)
 dialog.add_buttons('Закрыть',Gtk.ResponseType.CLOSE,'Копировать',91,'Сохранить TXT',92)
 dialog.get_widget_for_response(92).set_name('primary')
 box=dialog.get_content_area()
 box.set_border_width(18);box.set_spacing(12)
 label=Gtk.Label(label='Распознаю речь на этом компьютере…',xalign=0)
 label.set_name('muted');label.set_line_wrap(True);label.set_max_width_chars(50)
 box.add(label)
 bar=Gtk.ProgressBar();box.add(bar)
 view=Gtk.TextView(wrap_mode=Gtk.WrapMode.WORD_CHAR)
 view.set_editable(False)
 for side in ('top','bottom','left','right'):getattr(view,'set_'+side+'_margin')(12)
 scroll=Gtk.ScrolledWindow()
 scroll.add(view);box.pack_start(scroll,True,True,0)
 buf=view.get_buffer()
 def edit(*_):
  for i in (91,92):dialog.set_response_sensitive(i,bool(buf.get_text(*buf.get_bounds(),False).strip()))
 edit();buf.connect('changed',edit)
 proc=None
 def done(code,raw):
  if closed:return False
  bar.hide()
  if code==0 and raw.strip():
   view.set_editable(True)
   buf.set_text(raw.decode('utf-8'))
   label.set_text('Проверьте текст перед сохранением')
  else:label.set_text({3:'Другая запись ещё обрабатывается',4:'Предел записи — 10 минут и 64 МиБ',5:'Речь не обнаружена'}.get(code,'Не удалось распознать запись. Проверьте формат и доступ к файлу.'))
  return False
 closed=False
 def work(process):
  try:raw=process.communicate(timeout=900)[0]
  except subprocess.TimeoutExpired:
   process.kill();process.wait();raw=b''
  GLib.idle_add(done,process.returncode,raw)
 def pulse():
  if closed or not bar.get_visible():return False
  bar.pulse();return True
 dialog.show_all()
 try:
  try:
   with os.fdopen(os.open(source,os.O_RDONLY|os.O_NOFOLLOW|os.O_NONBLOCK),'rb') as f:
    st=os.fstat(f.fileno())
    if not stat.S_ISREG(st.st_mode):raise ValueError
    if st.st_size>64*1024*1024:done(4,b'')
    else:
     proc=subprocess.Popen(['/opt/muse-test/voice-env/bin/python','-I','/usr/local/lib/muse-linux/speech92.py',language],stdin=f,stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,env=dict(HOME=str(Path.home()),PATH='/usr/bin:/bin',LANG='C.UTF-8',HF_HUB_OFFLINE='1',OPENBLAS_NUM_THREADS='1',OMP_NUM_THREADS='2'))
     threading.Thread(target=work,args=(proc,),daemon=True).start()
     GLib.timeout_add(130,pulse)
  except (OSError,ValueError):done(2,b'')
  while True:
   response=dialog.run()
   if response not in (91,92):break
   text=buf.get_text(*buf.get_bounds(),False)
   if not text.strip():continue
   if response==91:
    clip=Gtk.Clipboard.get(Gdk.SELECTION_CLIPBOARD)
    clip.set_text(text,-1);clip.store()
    label.set_text('Скопировано. Вставьте в поле сообщения с помощью Ctrl+V.')
   else:
    try:
     folder,identity=projects.destination()
     title='Расшифровка.txt'
     packet=base64.b64encode(title.encode())+b' '+base64.b64encode(text.encode())
     result=save67(folder,packet,identity)
     label.set_text('Сохранено в проекте «'+folder.name+'» — '+result)
    except (OSError,ValueError):label.set_text('Не удалось сохранить в проекте. Скопируйте текст.')
 finally:
  closed=True
  if proc and proc.poll() is None:proc.terminate()
  dialog.destroy()

COMMANDS103=(
 ('/status','Показать состояние сеанса'),
 ('/usage on','Показывать расход ресурсов сеанса'),
 ('/usage off','Скрыть расход ресурсов сеанса'),
 ('/latest','Перейти к последним сообщениям'),
 ('/compact','Сжать контекст переписки'),
 ('/stop','Остановить текущий ответ'),
 ('/clear','Начать новый контекст со следующего сообщения'),
)
def commands103(parent):
 import gi
 gi.require_version('Gtk','3.0')
 from gi.repository import Gtk,Gdk
 dlg=Gtk.Dialog(title='Команды Muse',transient_for=parent,modal=True)
 dlg.add_button('Закрыть',Gtk.ResponseType.CLOSE)
 box=dlg.get_content_area();box.set_border_width(18);box.set_spacing(12)
 title=Gtk.Label(label='Команды сеанса',xalign=0);title.set_name('title');box.add(title)
 feedback=Gtk.Label(label='Нажмите команду, чтобы скопировать её. Вставьте в чат через Ctrl+V.',xalign=0)
 feedback.set_name('muted');box.add(feedback)
 grid=Gtk.Grid(column_spacing=15,row_spacing=9);box.add(grid)
 def copy(btn):
  cmd=btn.get_label()
  clip=Gtk.Clipboard.get(Gdk.SELECTION_CLIPBOARD)
  clip.set_text(cmd,-1);clip.store()
  feedback.set_text('Скопировано '+cmd+'   ·   Вставьте в чат через Ctrl+V')
 for i,(cmd,help_text) in enumerate(COMMANDS103):
  btn=Gtk.Button(label=cmd);btn.connect('clicked',copy)
  btn.set_tooltip_text('Скопировать '+cmd)
  grid.attach(btn,0,i,1,1)
  grid.attach(Gtk.Label(label=help_text,xalign=0),1,i,1,1)
 dlg.show_all()
 try:dlg.run()
 finally:dlg.destroy()

if __name__=='__main__':
 if sys.argv[1:]==['--status']:
  print('Chrome native link:',status());sys.exit()
 import gi
 gi.require_version('Gtk','3.0')
 from gi.repository import Gtk,Gdk,GLib
 w=Gtk.Window(title='Muse · Linux')
 w.set_resizable(False)
 w.set_position(Gtk.WindowPosition.CENTER)
 w.connect('destroy',Gtk.main_quit)
 css=Gtk.CssProvider()
 css.load_from_data(b"""window{background:#111925;color:#eef4ff}label{font:15px Sans}
 #title{font:bold 23px Sans}#muted{color:#b3c5d9;font:13px Sans}
 #card{background:#1d2a3c;border-radius:12px;padding:15px}
 button{background:#253851;color:#fff;border:0;box-shadow:none;text-shadow:none;padding:8px 12px;border-radius:9px}
 textview text{background:#1d2a3c;color:#eef4ff;font:16px Sans}textview text selection{background:#2468da;color:white}
 entry{background:#1d2a3c;color:#eef4ff;border:1px solid #38516e;border-radius:9px;box-shadow:none;padding:4px 10px}entry:focus{border-color:#63efbd}entry image{color:#b3c5d9}
 button:hover{background:#335272}#primary{background:#2468da}""")
 Gtk.StyleContext.add_provider_for_screen(Gdk.Screen.get_default(),css,600)
 box=Gtk.Box(orientation=Gtk.Orientation.VERTICAL,spacing=16)
 box.set_border_width(22);w.add(box)
 def label(text,name):
  l=Gtk.Label(label=text,xalign=0);l.set_name(name);box.add(l);return l
 header=Gtk.Box(spacing=10);box.add(header)
 name103=Gtk.Label(label='Muse   /   Linux',xalign=0);name103.set_name('title')
 header.pack_start(name103,True,True,0)
 help103=Gtk.Button(label='Команды');help103.connect('clicked',lambda *_:commands103(w));header.add(help103)
 card=Gtk.Box(spacing=30);card.set_name('card');box.add(card)
 card.add(Gtk.Label(label='Связь с Chrome'))
 light=Gtk.Label();card.pack_end(light,False,False,0)
 live93=Gtk.Box(orientation=Gtk.Orientation.VERTICAL,spacing=5)
 box.add(live93)
 stage93=Gtk.Label(xalign=0);live93.add(stage93)
 summary93=Gtk.Label(xalign=0);summary93.set_name('muted');live93.add(summary93)
 usage=label('','muted')
 bar=Gtk.ProgressBar()
 box.add(bar)
 pressure103=label('','muted')
 pressure103.set_tooltip_text('Доля времени за последние 10 секунд, когда хотя бы одна задача Linux ожидала память. Подкачка показана для всей системы.')
 metrics=Gtk.Grid(column_spacing=22,row_spacing=6)
 box.add(metrics)
 def cell85(text,col,row):
  l=Gtk.Label(label=text,xalign=0 if col==0 else 1)
  if not row:l.set_name('muted')
  metrics.attach(l,col,row,1,1)
  return l
 for column,header in enumerate(('Служба','Память','Потоки / лимит')):cell85(header,column,0)
 cells={}
 for row,key in enumerate(('Muse','WebKit'),1):
  cell85(key,0,row)
  cells[key]=(cell85('—',1,row),cell85('—',2,row))
 def update85(sample):
  for key,(mem,tasks) in cells.items():
   if key not in sample:
    mem.set_text('—');tasks.set_text('—');continue
   n,count,cap=sample[key]
   mem.set_text(f'{n/1048576:.0f} МиБ')
   tasks.set_text(f'{count} / {cap if cap is not None else "∞"}')
  return False
 import threading
 def collect85():
  GLib.idle_add(update85,stats85())
 label('Ctrl + S      Сохранить черновик в проект\nF4              Добавить текст из проекта\nF6              Вставить файлы или PNG\nF7              Проверить подключение браузера\nAlt + M     Панель Muse в Chrome\nCtrl + J      Загрузки в настольной Muse','muted')
 buttons=Gtk.Box(spacing=9);box.add(buttons)
 def add(text,command):
  b=Gtk.Button(label=text)
  b.connect('clicked',lambda *_:subprocess.Popen(command,stdin=subprocess.DEVNULL,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL))
  buttons.add(b);return b
 add('Открыть Muse',['/usr/local/bin/muse24-open']).set_name('primary')
 add('Окна Linux',['/usr/local/bin/linux-windows'])
 add('Chrome',['/usr/bin/google-chrome-stable'])
 from linux_projects90 import Projects
 from gi.repository import Pango
 projects=Projects()
 def open_folder(*_):
  try:folder=projects.active()
  except (OSError,ValueError):
   try:folder=projects.base()
   except (OSError,ValueError):return
  subprocess.Popen(['/usr/bin/thunar',str(folder)])
 download=Gtk.Button(label='Загрузки')
 download.connect('clicked',open_folder)
 buttons.add(download)
 project=Gtk.Button()
 title90=Gtk.Label(xalign=0)
 title90.set_ellipsize(Pango.EllipsizeMode.MIDDLE)
 title90.set_max_width_chars(27)
 project.add(title90)
 voice=Gtk.Button(label='Расшифровать аудио или видео')
 voice.connect('clicked',lambda *_:voice92(w,projects))
 box.add(voice)
 box.add(project)
 current90=[]
 def refresh90():
  try:folder=projects.active()
  except (OSError,ValueError,RecursionError):folder=None
  if current90 and current90[0]==folder:
   current90[1]()
   return
  if current90:current90[2].destroy()
  if folder is None:
   title90.set_text('Выберите папку для сохранения')
   panel=Gtk.Label(label='Рабочая папка недоступна')
   refresh87=lambda:None
  else:
   title90.set_text('Проект   ·   '+('Общая папка' if folder==projects.root else folder.name))
   panel,refresh87=panel87(folder)
  project.set_tooltip_text('Сменить рабочую папку'+(' — '+str(folder) if folder else ''))
  box.add(panel)
  panel.show_all()
  current90[:]=[folder,refresh87,panel]
 def select90(*_):
  choose90(w,projects)
  refresh90()
 project.connect('clicked',select90)
 def refresh():
  refresh90()
  title,link,count,details,ok=pulse93()
  color='#63efbd' if ok else '#ffd08a'
  stage93.set_markup(f'<span foreground="{color}">●  {title}</span>')
  stage93.set_tooltip_text(details)
  summary93.set_text(f'Muse   ·   {link}       Субагенты   ·   {count}')
  summary93.set_tooltip_text('Последний статус соединения и число субагентов по данным Muse')
  threading.Thread(target=collect85,daemon=True).start()
  pressure103.set_text(memory103())
  sample=resources83()
  if sample:
   free,total=sample
   usage.set_text(f'Память Linux   ·   доступно {free:.1f} из {total:.1f} ГиБ')
   bar.set_fraction(1-free/total)
   bar.set_tooltip_text(f'Занято {100*(1-free/total):.0f}% памяти системы')
  else:
   usage.set_text('Нет сведений о памяти')
   bar.set_fraction(0)
  state=status();color='#63efbd' if state=='ready' else '#ffd08a'
  light.set_markup(f'<span foreground="{color}">●  {states[state]}</span>')
  return True
 refresh();GLib.timeout_add_seconds(2,refresh)
 w.show_all()
 if sys.argv[1:]==['--snapshot']:
  def snap():
   win=w.get_window()
   ok,raw=Gdk.pixbuf_get_from_window(win,0,0,win.get_width(),win.get_height()).save_to_bufferv('png',[],[])
   if ok:sys.stdout.buffer.write(raw)
   Gtk.main_quit()
   return False
  GLib.timeout_add(600,snap)
 Gtk.main()
