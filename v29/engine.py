import gi,sys,os
gi.require_version("WebKit2","4.1")
from gi.repository import WebKit2 as W,Gtk,GLib
context=W.WebContext.new_ephemeral()
configure57(context,W)
view=W.WebView.new_with_context(context)
settings=view.get_settings()
settings.set_hardware_acceleration_policy(W.HardwareAccelerationPolicy.NEVER)
settings.set_enable_write_console_messages_to_stdout(False)
# WebKitGTK software rendering can leave a blank transition surface.
# Let pages use their built-in navigation fallback in this WebView.
def software_navigation102(settings):
 if settings.get_hardware_acceleration_policy()!=W.HardwareAccelerationPolicy.NEVER:return False
 if not hasattr(settings,'get_all_features'):return False
 features=settings.get_all_features()
 for i in range(features.get_length()):
  feature=features.get(i)
  if feature.get_identifier()=='ViewTransitions':
   settings.set_feature_enabled(feature,False)
   return not settings.get_feature_enabled(feature)
 return False
software_navigation102(settings)
from gi.repository import Gdk
win=Gtk.Window()
win.set_decorated(False)
win.move(0,0)
win.set_default_size(900,628)
win.add(view)
win.show_all()
def changed(v,event):
 print("Browser",event.value_nick,flush=True)
 if event==W.LoadEvent.STARTED:changed.failed=False
 if event==W.LoadEvent.FINISHED:GLib.timeout_add(16000,summary)
 if getattr(changed,'failed',False):return
 if event in (W.LoadEvent.STARTED,W.LoadEvent.COMMITTED,W.LoadEvent.FINISHED) and v.get_uri()==document:
  import base64
  print("RELAY",base64.b64encode(bytes([255,int(event)])).decode(),flush=True)
def failed(v,event,url,error):
 changed.failed=True
 print("Browser failed",flush=True)
 return True
view.connect("load-failed",failed)
def progress13(v,prop):
 import base64,struct
 packet=struct.pack("<BH",254,round(1000*v.get_estimated_load_progress()))
 print("RELAY",base64.b64encode(packet).decode(),flush=True)
view.connect("notify::estimated-load-progress",progress13)
view.connect("load-changed",changed)
view.connect("web-process-terminated",lambda v,why:os._exit(75))
def report(v,r):
 try:print("DOM",v.evaluate_javascript_finish(r).to_string(),flush=True)
 except Exception:print('DOM error',flush=True)
 print("Messages",messages,flush=True)
 snapshot11()
def probe101(v,result):
 try:
  count=v.evaluate_javascript_finish(result).to_int32()
  print('Browser diagnostic blank-controls',count,flush=True)
  if count>0:
   v.queue_resize()
   v.queue_draw()
 except Exception:pass

def blank_probe101(raw,now):
 if raw!=raw[:3]*(len(raw)//3):
  blank_probe101.since=None
  return
 if blank_probe101.since is None:blank_probe101.since=now
 if now-blank_probe101.since<3 or now<blank_probe101.next:return
 blank_probe101.next=now+12
 view.evaluate_javascript('document.querySelectorAll("button,[role=button]").length',-1,'FrameProbe101',None,None,probe101)
blank_probe101.since=None
blank_probe101.next=0
def snapshot11():
 pix=Gdk.pixbuf_get_from_window(win.get_window(),0,0,900,628)
 if pix and pix.get_width()==900 and pix.get_height()==628:
  import base64
  import time
  raw=pix.get_pixels()
  now=time.monotonic()
  blank_probe101(raw,now)
  if raw!=getattr(snapshot11,"previous",None) or now-snapshot11.sent>=1.9:
   print("PIXELS",base64.b64encode(raw).decode(),flush=True)
   snapshot11.previous=raw
   snapshot11.sent=now
 return True
def status12(v,r):
 try:print("Browser test input",v.evaluate_javascript_finish(r).to_int32(),flush=True)
 except Exception:print("Browser test unavailable",flush=True)
def summary():
 view.evaluate_javascript("globalThis.received12",-1,"LinuxInputTest",None,None,status12)
 view.evaluate_javascript('JSON.stringify([document.readyState,document.body.childElementCount,document.querySelectorAll("button").length,document.body.innerText.length,window.isSecureContext,typeof crypto.randomUUID,performance.getEntriesByType("resource").length])',-1,None,None,None,report)
 return False
import struct
stream=sys.stdin.buffer.raw
def exact(n):
 b=bytearray()
 while len(b)<n:
  v=stream.read(n-len(b))
  if not v:raise EOFError
  b.extend(v)
 return bytes(b)
document=exact(2048).split(b"\0")[0].decode("ascii")
size,=struct.unpack("<I",exact(4))
scripts=exact(size)
manager=view.get_user_content_manager()
manager.add_script(W.UserScript.new_for_world("window.payload86=null",W.UserContentInjectedFrames.TOP_FRAME,W.UserScriptInjectionTime.START,"LinuxClip86",["https://muse.ai/*"],None))
manager.add_script(W.UserScript.new_for_world(labels68,W.UserContentInjectedFrames.TOP_FRAME,W.UserScriptInjectionTime.END,"DesktopLabels",["https://muse.ai/*","https://example.invalid/*"],None))
probe12="""globalThis.received12=0;
addEventListener('mousemove',e=>{if(e.isTrusted&&e.clientX===180&&e.clientY===180)received12|=1},true);
addEventListener('keydown',e=>{if(e.isTrusted&&e.key==='F9')received12|=2},true);"""
manager.add_script(W.UserScript.new_for_world(probe12,W.UserContentInjectedFrames.TOP_FRAME,W.UserScriptInjectionTime.START,"LinuxInputTest",None,None))
while scripts:
 time,n=struct.unpack("<II",scripts[:8])
 source=scripts[8:8+n].decode()
 scripts=scripts[8+n:]
 manager.add_script(W.UserScript.new(source,W.UserContentInjectedFrames.TOP_FRAME,W.UserScriptInjectionTime.END if time else W.UserScriptInjectionTime.START,None,None))
messages=0
class Boot61:
 waiting=False
 ready=False
 touched=False
 refreshed=False
 cookies=False
def reload61(manual=False):
 if not manual:
  if Boot61.refreshed or Boot61.touched or Boot61.ready or not Boot61.waiting or not Boot61.cookies:return False
 Boot61.refreshed=True
 policy.started=False
 print('Browser refresh', 'manual' if manual else 'startup',flush=True)
 view.load_html(html,document)
 return False

pending78={}
serial78=0
def complete78(idx,shown):
 import json
 callback=pending78.pop(idx,None)
 if callback and view.get_uri()==document:
  args=json.dumps([*callback,shown is True],ensure_ascii=True)
  view.evaluate_javascript('window.endoHatch?.provideLinkedBrowserTaskShown?.(...'+args+')',-1,None,None,None)
 return False
def dispatch78(obj):
 global serial78
 import json
 sid,identity=obj.get('accountSession'),obj.get('id')
 if type(sid) not in (str,int) or type(identity) not in (str,int):return
 serial78=(serial78%4294967295)+1
 i=serial78
 pending78[i]=(sid,identity)
 if len(pending78)>8 or obj.get('control') not in (None,False):return complete78(i,False)
 task,target=obj.get('browserTaskId'),obj.get('targetId')
 if not isinstance(task,str) or not task or (target!=None and not isinstance(target,str)):return complete78(i,False)
 GLib.timeout_add_seconds(10,complete78,i,False)
 print('TASK78',json.dumps([i,task,target],ensure_ascii=True),flush=True)

class Startup83:
 packet=None
 started=None
 last=None
 sent=None
 busy=False
 blocked=False
 pending=False
 generation=None
 @classmethod
 def observe(cls,action,obj,original):
  if action=='ready':
   import json,base64
   gen=obj.get('generation')
   if not set(obj)-{'action','generation'} and (gen is None or type(gen)==int or type(gen)==str and len(gen)<=128):
    cls.generation=gen
    cls.packet=base64.b64encode(json.dumps(original,ensure_ascii=True).encode()).decode()
   else:cls.packet=None
  elif action=='bootSkeletonVisible' and obj.get('generation')!=cls.generation:
   cls.packet=None
  elif action in ('agentStatus','registerDictationComposer','connectionState','requestVmToken','approvalSurfaceReady','linkedBrowserTaskShow','saveFile','shareFile'):
   cls.blocked=True
 @classmethod
 def eligible(cls):
  return bool(cls.packet and Boot61.waiting and not (Boot61.touched or Boot61.refreshed or Boot61.ready or cls.blocked or pending78))
 @classmethod
 def tick(cls):
  import time
  now=time.monotonic()
  if not cls.eligible() or document!='https://muse.ai/' or view.get_uri()!=document or os.getenv('MUSE_PROXY57')!='1':
   cls.started=None
   return
  if cls.last is None or now-cls.last>6:cls.started=now
  cls.last=now
  if cls.started is None:cls.started=now
  if cls.pending or now-cls.started<35:return
  if cls.sent is not None and (now-cls.sent<45 or not Boot61.cookies):return
  cls.pending=True
  packet=cls.packet
  def done(v,r):
   cls.pending=False
   try:safe=v.evaluate_javascript_finish(r).to_boolean()
   except Exception:return
   if not safe or not cls.eligible() or packet!=cls.packet or v.get_uri()!=document or time.monotonic()-now>2:return
   if cls.sent is None:
    cls.sent=time.monotonic()
    print('Browser startup retry-ready',flush=True)
    print('RELAY',packet,flush=True)
   else:reload61()
  vcheck="""(()=>{
   if(location.origin!=='https://muse.ai'||window.frames.length||!window.endoHatch)return false;
   const risky='dialog[open],[role=dialog],[role=textbox],textarea,input,select,[contenteditable=true],audio,video';
   return !Array.from(document.querySelectorAll(risky)).some(n=>n.getClientRects().length || n.value || n.isContentEditable);
  })()"""
  view.evaluate_javascript(vcheck,-1,None,None,None,done)

def submission120(obj):
 action=obj.get('action')
 if action in ('chatTurnStarted','chatTurnStopped'):
  fields={'action','accountSession','gatewayUrl'}
  if not fields<=obj.keys() or not obj.get('accountSession') or not isinstance(obj.get('gatewayUrl'),str):return False
  if action=='chatTurnStopped':return obj.keys()==fields
  fields.update(('id','sessionId','startedAt','expiresAt'))
  return fields<=obj.keys() and obj.keys()-fields<={'cancellationGeneration'} and all(type(obj[k]) in (int,float) for k in ('startedAt','expiresAt'))
 if action=='turnFinished':return set(obj)=={'action','payload'} and isinstance(obj['payload'],dict)
 common={'action','generation','accountSession','id'}
 if not common<=obj.keys() or any(type(obj[k]) not in (int,str) for k in ('generation','id')) or not obj['accountSession']:return False
 extra=obj.keys()-common
 if action=='localUserMessageSubmitted':
  return 'deadlineUnixMs' in extra and extra<={'deadlineUnixMs','cancellationGeneration','startedAt'} and type(obj['deadlineUnixMs']) in (int,float)
 if action=='confirmLocalUserSubmission':
  return extra in ({'permit'},{'permit','chatSessionId'}) and isinstance(obj['permit'],str) and bool(obj['permit'])
 return action=='cancelLocalUserSubmission' and extra<={'permit'}

class Turn141:
 pending=None
 started=False
 @staticmethod
 def valid(v):
  return type(v) in (str,int) and bool(v) and len(str(v))<=256
 @classmethod
 def reset(cls):
  cls.pending=None
  cls.started=False
 @classmethod
 def event(cls,obj):
  action=obj['action']
  if action=='confirmLocalUserSubmission':
   if cls.pending:
    cls.reset();return 'C'
   cls.pending=(obj.get('accountSession'),obj.get('chatSessionId'))
   return 'B'
  if action in ('cancelLocalUserSubmission','chatTurnStopped'):
   cls.reset();return 'C'
  if not cls.pending:return
  account,sid=cls.pending
  if action=='chatTurnStarted':
   current=obj.get('sessionId')
   print('Browser diagnostic scope141',str(account==obj.get('accountSession'))+'-'+str(current is None)+'-'+str(sid==current),flush=True)
   if account!=obj.get('accountSession') or (current is not None and not cls.valid(current)) or (sid is not None and sid!=current) or cls.started:
    cls.reset();return 'C'
   cls.started=True
   cls.pending=(account,current)
   return
  if action!='turnFinished':return
  ready=cls.started
  print('Browser diagnostic turn141',ready,str(bool(obj['payload'].get('message_id')))+'-'+str(bool(obj['payload'].get('subagent_id'))),flush=True)
  cls.reset()
  data=obj['payload']
  if not ready or (sid is not None and data.get('session_id')!=sid) or data.get('status')!='completed' or data.get('subagent_id') or not cls.valid(data.get('message_id')):return 'C'
  return 'F'

 @classmethod
 def handle(cls,obj):
  import json
  default=cls.pending and cls.pending[1] is None
  signal=cls.event(obj)
  if signal=='B':
   cls.anchor=None
   cls.capture_id=object()
   captured=cls.capture_id
   def anchor(v,r):
    if captured is not cls.capture_id:return
    try:cls.anchor=json.loads(v.evaluate_javascript_finish(r).to_string())
    except Exception:pass
   view.evaluate_javascript('JSON.stringify(Array.from(document.querySelectorAll("[data-message-item][data-message-id]"),e=>e.dataset.messageId).slice(-6))',-1,'DesktopDraft96',None,None,anchor)
  if signal=='F' and default and not getattr(cls,'anchor',None):signal='C'
  if not signal:return
  cls.serial=getattr(cls,'serial',0)+1
  serial=cls.serial
  if signal!='F':
   print('TURN140',signal,flush=True);return
  message=json.dumps(str(obj['payload']['message_id']))
  script="""(()=>{
   if(window.frames.length||window.top!==window||location.origin!=='https://muse.ai')return '';
   const rows=[...document.querySelectorAll('[data-message-item][data-message-id]')].filter(e=>e.getClientRects().length&&!e.closest('[aria-hidden=true],[hidden]'));
   const row=rows.at(-1);
   if(!row||row.dataset.messageId!==ID141)return '';
   const previous=PREV141;
   if(previous&&(!rows.slice(0,-1).some(r=>previous.includes(r.dataset.messageId))||previous.includes(row.dataset.messageId)))return '';
   const body=row.querySelector('[data-hatch-assistant-message-body]');
   if(!body||body.querySelector('[data-hatch-markdown-streaming=true]'))return '';
   const nodes=[...body.querySelectorAll('[data-hatch-markdown-streaming=false]')];
   if(!nodes.length)return '';
   const text=body.innerText.trim();
   return /^linux [123]$/i.test(text)?text.slice(-1):'F'
  })()""".replace('PREV141',json.dumps(cls.anchor if default else None)).replace('ID141',message)
  def collect(attempt):
   if serial!=cls.serial:return False
   def done(v,r):
    if serial!=cls.serial:return
    try:out=v.evaluate_javascript_finish(r).to_string()
    except Exception:out=''
    if v.get_uri()!=document:out='C'
    if out in ('1','2','3','F'):
     print('Browser diagnostic matched141',out,flush=True)
     print('TURN140',out,flush=True)
    elif attempt<6:GLib.timeout_add(450,collect,attempt+1)
    else:
     print('Browser diagnostic unmatched141',flush=True)
     print('TURN140 C',flush=True)
   view.evaluate_javascript(script,-1,'DesktopDraft96',None,None,done)
   return False
  GLib.timeout_add(400,collect,0)

class Dictation138:
 active=None
 @classmethod
 def emit(cls,phase,text=''):
  import json
  if cls.active is None or view.get_uri()!=document:return
  obj=dict(cls.active,phase=phase,source='web')
  if text:obj['transcript']=text
  script='window.endoHatch?.onDictationUpdate?.('+json.dumps(obj)+')'
  view.evaluate_javascript(script,-1,None,None,None,None)
 @classmethod
 def begin(cls,obj):
  import re,uuid
  if cls.active or not all(isinstance(obj.get(k),str) and re.fullmatch('[0-9a-fA-F-]{36}',obj[k]) for k in ('composerId','requestId')):return
  cls.active=dict(composerId=obj['composerId'],requestId=obj['requestId'],sessionId=str(uuid.uuid4()))
  cls.emit('accepted')
  print('VOICE138',flush=True)
 @classmethod
 def finish(cls,raw):
  if cls.active:
   try:text=raw.decode().strip()
   except UnicodeError:text=''
   if text:
    cls.emit('finishing')
    cls.emit('final',text)
   else:cls.emit('cancelled')
   cls.active=None
  return False

def lifecycle148(obj):
 # Only surface state and lifecycle notifications. No approval decisions.
 action=obj.get('action')
 if action=='approvalSurfaceReady':
  return set(obj)=={'action','ready'} and type(obj['ready']) is bool
 if action=='approvalStatus':
  if set(obj)!={'action','hasPendingApproval','approvalIds','sharedApprovalIds'} or type(obj['hasPendingApproval']) is not bool:return False
  return all(type(ids) is list and len(ids)<=128 and all(type(v) is str and 0<len(v)<=256 for v in ids) for ids in (obj['approvalIds'],obj['sharedApprovalIds']))
 if action=='computerUseActivityEnded':
  return set(obj)=={'action','agentId'} and type(obj['agentId']) is str and 0<len(obj['agentId'])<=256
 return False

def capability148(args):
 # Emit only field presence and explicit permission booleans from the native bridge.
 import json
 result=set()
 def walk(value,depth):
  if depth>5:return
  if isinstance(value,dict):
   for k,v in value.items():
    if k in ('nodeId','computerControlGeneration','cuaSettings','systemPermissions','deviceCapabilities'):
     result.add(k+('+' if v is not None and v!='' else '-'))
    if k=='authorizationReady' and type(v) is bool:result.add('authorized='+str(int(v)))
    if isinstance(v,(dict,list)) or depth==0:walk(v,depth+1)
  elif isinstance(value,list):
   for v in value[:16]:walk(v,depth+1)
  elif isinstance(value,str) and value.startswith(('{','[')):
   try:walk(json.loads(value),depth+1)
   except (ValueError,RecursionError):pass
 walk(args,0)
 return ','.join(sorted(result))

def received(manager,result):
 global messages
 messages+=1
 import json,re
 try:
  obj=json.loads(result.get_js_value().to_json(0))
  original=obj
  if isinstance(obj,str):obj=json.loads(obj)

  if isinstance(obj,dict):
   action=obj.get("action","")
   if action=='startDictation' and Boot61.touched and document=='https://muse.ai/' and view.get_uri()==document and os.getenv('MUSE_PROXY57')=='1' and os.getenv('MUSE_DESK')=='1':
    Dictation138.begin(obj)
    return
   if action in ('draftOwner','draftAnon','draftChat','draftOther','draftInit'):
    print('Browser composer',action,flush=True)
    return
   Startup83.observe(action,obj,original)
   if action=='agentStatus' and document=='https://muse.ai/' and view.get_uri()==document:
    count=obj.get('subagentCount')
    if type(count) is int and 0<=count<=100000:print('Browser subagents',count,flush=True)
   if action=='connectionState':
    state=obj.get('state')
    if state in ('offline','idle','waiting','connecting','connected','disconnected','error','reconnecting','online'):print('Browser state',state,flush=True)
   if action=="bootSkeletonVisible":
    Boot61.waiting=obj.get("visible") is True
    if obj.get("visible") is False:Boot61.ready=True
    print("Browser skeleton",Boot61.waiting,flush=True)
   if action=="onboardingEvent":
    event=obj.get("eventName","")
    metadata=obj.get("metadata") or {}
    if isinstance(metadata,dict):print("Browser onboarding",[(k,v) for k,v in metadata.items() if k in ("state","variant") and isinstance(v,str) and re.fullmatch("[a-zA-Z_]{1,44}",v)],flush=True)
    if isinstance(event,str) and re.fullmatch("onboarding_[a-z_]{1,55}",event):print("Browser stage",event,flush=True)
   if action=="debugLog":
    text=str(obj.get("message","")).lower()
    tags=[word for word in ("dictation","debug","ping","wait","health","boot","flag","socket","probe","upload","logging","bootstrap","diagnostic","fetch","load","websocket","timeout","network","error","auth","session","token","connection","request","client","login","bridge","failed","init","retry","unavailable","storage","indexeddb","worker","offline","ready","reconnect","config","asset","cache","font","image","keychain","permission","state") if word in text]
    print("Browser diagnostic",",".join(tags),flush=True)
   if isinstance(action,str) and re.fullmatch("[a-zA-Z_.]{1,55}",action):print("Messages action",action if ("action:"+chr(96)+action+chr(96)) in html else "other",flush=True)
   permission209=obj.get('permissionId') if action=='openCuaSystemSettings' else obj.get('permission') if action=='openSystemPermissionSettings' else None
   panel107=Boot61.touched and permission209 in ('accessibility','screenRecording')
   if not panel107 and action in ('openCuaSystemSettings','openDictationPermissionSettings','openSystemPermissionSettings','openLocalConnectorSettings') and Boot61.touched and document=='https://muse.ai/' and view.get_uri()==document:
    notice74(False,'Это разрешение macOS. В Linux для передачи файла или снимка из буфера выберите поле сообщения и нажмите F6.')
    return
   session60=action in ('connectionState','refreshToken','requestVmToken','gatewayRecoveryNeeded','revalidateAccount','requestNameRequirement')
   if action=='requestSubscription' and set(obj) in ({'action','id','accountSession','subscriptionViewerKey'},{'action','id','accountSession','subscriptionViewerKey','includeAgreement'}):
    session60=type(obj['id']) in (int,str) and type(obj.get('includeAgreement',False)) is bool and all(obj[k] and type(obj[k]) in (int,str,dict) for k in ('accountSession','subscriptionViewerKey'))
   if action=='getRecoverySecret' and set(obj)=={'action','id','ownerId'} and all(type(obj[k]) in (int,str) for k in ('id','ownerId')):
    session60=True
   if action in ('readCvmProvisioningPins','readCvmHostDataPin') and set(obj)=={'action','id','ownerId','envId'} and all(type(obj[k]) in (int,str) for k in ('id','ownerId','envId')):
    session60=True
   if action in ('refreshAppBehaviorSettings','refreshDictationSettings','refreshLocalConnectors') and set(obj)=={'action'}:session60=True
   if action in ('setLanguagePreference','setConnectorPermissionDefault','setCuaPermissionPolicy','setLocalConnectorHitlMode','setLocalConnectorAutoSync','setLocalConnectorEnabled','setVoiceCaptionsPreference','setFileSystemAppAccess','grantFileSystemAppFolder','revokeFileSystemAppFolder','requestLocalConnectorPermission','setCuaKeepScreenAwake') and Boot61.touched:session60=True
   if Boot61.touched and submission120(obj):session60=True
   saving67=action in ('saveFile','playLinuxVideo') and Boot61.touched and isinstance(obj.get('filename'),str) and isinstance(obj.get('dataBase64'),str) and len(obj['dataBase64'])<90000000
   sharing74=action=='shareFile' and Boot61.touched and isinstance(obj.get('mimeType'),str) and isinstance(obj.get('dataBase64'),str) and len(obj['dataBase64'])<=55924056
   if sharing74:saving67=True
   if session60:print("Browser connection",action,flush=True)
   draft135=action=='linuxDraft135' and set(obj)=={'action','key','value'} and isinstance(obj['value'],str) and isinstance(obj['key'],str)
   pref73=action=='setDurablePreference' and set(obj)=={'action','key','value'} and isinstance(obj['key'],str) and isinstance(obj['value'],str) and (obj['key'] in ('hatch:preference:chat-theme-sync','hatch:preference:library-artifacts-sort','hatch:preference:layout-state','hatch:preference:audio-playback-rate','hatch:preference:voice-call-position','hatch:preference:side-panel-chat-width','hatch:preference:side-panel-chat-width-phone-call','hatch:preference:panel-width-side-panel-shopping') or obj['key'].startswith('hatch:preference:side-chats-upgrade-pin-v1:'))
   opening75=action=='openLink' and Boot61.touched and isinstance(obj.get('url'),str) and len(obj['url'])<=4096
   linux125=Boot61.touched and set(obj)=={'action'} and action in ('linuxProject125','linuxFolder125','linuxWindows125','linuxProbe139','linuxAfter140','linuxReadiness207')
   chrome76=action in ('openChromeExtensionInstall','openChromeExtensionDetails') and Boot61.touched and set(obj)=={'action'}
   task78=action=='linkedBrowserTaskShow' and Boot61.touched
   lifecycle=lifecycle148(obj)
   if ((lifecycle or draft135 or linux125 or panel107 or session60 or saving67 or pref73 or opening75 or chrome76 or task78) and document=='https://muse.ai/' and os.getenv('MUSE_PROXY57')=='1') or action in ('ready','bootSkeletonVisible','onboardingEvent','windowDragRegions','modelLockState'):
    import base64
    data=b'' if saving67 else json.dumps(obj if pref73 or draft135 else original,ensure_ascii=True).encode()
    def verify(v,r):
     try:
      origin=W.SecurityOrigin.new_for_uri(document)
      actual=v.evaluate_javascript_finish(r).to_string()
      if v.get_uri()==document and origin.get_protocol()=="https" and actual=="https://"+origin.get_host() and len(data)<=(210000 if draft135 else 16384):
       if session60:Reply122.event(action)
       if session60 and Boot61.touched and document=='https://muse.ai/':
        Turn141.handle(obj)
       if linux125:print('DESK125',action,flush=True)
       elif panel107:
        print('DESK125','screen209' if permission209=='screenRecording' else 'access209',flush=True)
        notice74(True,'Выберите одно окно Linux. Системные разрешения macOS не изменены.')
       elif task78:dispatch78(obj)
       elif chrome76:emit75('https://chromewebstore.google.com/detail/jnakhhjmpmoohbjgfccbccfoifnmbdjd')
       elif opening75:emit75(obj['url'])
       elif draft135:print('DRAFT135',base64.b64encode(data).decode(),flush=True)
       elif pref73:print('PREF73',base64.b64encode(data).decode(),flush=True)
       elif saving67:
        encoded=obj['dataBase64']
        if re.fullmatch('[A-Za-z0-9+/]*={0,2}',encoded):print('PLAY120' if action=='playLinuxVideo' else 'SAVE67',base64.b64encode((export74(obj['mimeType']) if sharing74 else obj['filename']).encode()).decode(),encoded,flush=True)
       else:
        print("RELAY",base64.b64encode(data).decode(),flush=True)
        if lifecycle:print('Browser lifecycle148',action,flush=True)
     except Exception:print("Browser origin-unavailable",flush=True)
    view.evaluate_javascript("window.frames.length===0 && window.top===window ? window.origin : null",-1,None,None,None,verify)
 except Exception:print('Messages unknown',flush=True)
manager.connect("script-message-received::endoHatch",received)
manager.register_script_message_handler("endoHatch")
length,=struct.unpack("<I",stream.read(4))
assert length<=65*1024*1024
html=exact(length).decode()
aux36=W.WebView.new_with_context(context)
aux36.set_settings(settings)
aux36.load_html("<!doctype html><html></html>",document)
def init149(src):
 import json
 marker='window.endoHatch.init('
 pos=src.find(marker)
 if pos<0:return None
 try:
  payload,_=json.JSONDecoder().raw_decode(src[pos+len(marker):].lstrip())
  if not isinstance(payload,dict):return 'unknown'
  node=payload.get('nodeId')
  cua=payload.get('cuaSettings')
  ready=cua.get('authorizationReady') if isinstance(cua,dict) else None
  return 'node=%d authorized=%s gateway=%d'%(bool(isinstance(node,str) and node.strip()),str(int(ready)) if type(ready) is bool else 'unknown',bool(payload.get('gatewayUrl')))
 except (ValueError,RecursionError):return 'unknown'

def evaluate(idx,src):
 config=init149(src)
 if config is not None:print('Browser init149',config,flush=True)
 is_async=src.startswith(("\x1eA","\x1eM"))
 if is_async:
  import json
  body,args=json.loads(src[2:])
  flags=capability148(args)
  if flags:print('Browser native148',flags,flush=True)
  target=aux36 if src[1]=="A" else view
  src=""

 import re
 if not is_async:
  flags=[k for k in ('nodeId','computerControlGeneration','cuaSettings','systemPermissions','deviceCapabilities','authorizationReady') if k in src]
  if flags:print('Browser native148 script',','.join(flags),flush=True)
 methods=re.findall(r"endoHatch[?.]*([a-zA-Z_]{3,50})",src)
 known=[m for m in methods if m in {'connect','disconnect','setState','initialize','bootstrap','reconnect','setAccount','setSession','setConfig','setConnectionState','setGateway','setAuth','setToken','updateConfig'}]
 print('Browser API',idx,known,flush=True)
 import re
 def finish(v,r):
  import base64
  try:
   val=v.call_async_javascript_function_finish(r) if is_async else v.evaluate_javascript_finish(r)
   out=struct.pack("<BIB",0,idx,0) if val.is_undefined() else struct.pack("<BIB",0,idx,1)+val.to_json(0).encode()
   if len(out)>16384:raise ValueError
   print("Browser evaluated",flush=True)
  except Exception:
   out=struct.pack("<BIB",0,idx,2)
   print("Browser eval-error",flush=True)
  if config is not None:
   status='error' if out[5]==2 else 'ok' if out[6:]==b'"OK"' else 'missing' if out[6:]==b'"NO_BRIDGE"' else 'other'
   print('Browser init149 result',status,flush=True)
  print("RELAY",base64.b64encode(out).decode(),flush=True)
 if is_async:
  # Each argument is passed as data. No values or script text go to logs.
  keys=list(args)
  if any(not re.fullmatch(r"[a-zA-Z_$][a-zA-Z0-9_$]*",k) for k in keys):
   import base64
   print("RELAY",base64.b64encode(struct.pack("<BIB",0,idx,2)).decode(),flush=True)
   return False
  values=GLib.Variant("a{sv}",{"json36":GLib.Variant("s",json.dumps([args[k] for k in keys]))})
  code="return await (async function("+",".join(keys)+"){\n"+body+"\n})(...JSON.parse(json36));"
  target.call_async_javascript_function(code,-1,values,None,None,None,finish)
 else:view.evaluate_javascript(src,-1,None,None,None,finish)
 return False
import ctypes as ct
xlib=ct.CDLL('libX11.so.6')
xt=ct.CDLL('libXtst.so.6')
xlib.XOpenDisplay.restype=ct.c_void_p
display12=ct.c_void_p(xlib.XOpenDisplay(None))
view.grab_focus()
def motion12(v,e):
 if not getattr(motion12,"seen",False):
  print("Browser pointer received",flush=True)
  motion12.seen=True
 return False
view.connect("motion-notify-event",motion12)
def repaint66():
 repaint66.source=None
 view.queue_draw()
 return False
repaint66.source=None
def refresh_labels68():
 refresh_labels68.source=None
 view.queue_draw()
 return False
refresh_labels68.source=None
def settle70():
 # Repaint alternating backing buffers once a panel transition has settled.
 view.queue_draw()
 settle70.remaining-=1
 if not settle70.remaining:settle70.source=None
 return bool(settle70.remaining)
settle70.source=None
def input12(t,x,y,key):
 if t==5 and key==1:
  if settle70.source is not None:GLib.source_remove(settle70.source)
  settle70.remaining=3
  settle70.source=GLib.timeout_add(450,settle70)
 if t in (3,5,6):
  if refresh_labels68.source is not None:GLib.source_remove(refresh_labels68.source)
  refresh_labels68.source=GLib.timeout_add(5620,refresh_labels68)
  if repaint66.source is not None:GLib.source_remove(repaint66.source)
  repaint66.source=GLib.timeout_add(610,repaint66)
 if t in (2,4):Boot61.touched=True
 if not display12 or x>=900 or y>=628:return False
 if t in (4,5,6):xt.XTestFakeMotionEvent(display12,0,x,y,0)
 if t in (4,5) and key in (1,3,4,5):xt.XTestFakeButtonEvent(display12,key,t==4,0)
 if t in (2,3) and 8<=key<=255:xt.XTestFakeKeyEvent(display12,key,t==2,0)
 xlib.XFlush(display12)
 return False
def cookie58(raw):
 if document!='https://muse.ai/' or not os.path.exists('/run/muse57.sock'):return False
 try:
  gi.require_version('Soup','3.0')
  from gi.repository import Soup
  item=Soup.Cookie.parse(raw.decode('ascii'),GLib.Uri.parse(document,GLib.UriFlags.NONE))
  if not item or not item.get_secure() or item.get_domain().lower() not in ('muse.ai','.muse.ai'):return False
  def done(m,result):
   try:
    if m.add_cookie_finish(result):
     if not Boot61.cookies:
      Boot61.cookies=True
      print('Browser store updated',flush=True)
      # Only a visible workspace can initiate automatic recovery.
   except Exception:print('Browser store rejected',flush=True)
  context.get_cookie_manager().add_cookie(item,None,done)
 except Exception:print('Browser store error',flush=True)
 return False
def paste70(value):
 import json
 # Never emulate Return. Long text belongs only in multiline editors.
 script="""(()=>{
 const el=document.activeElement;
 if(!el||!(el.isContentEditable||el.tagName==='TEXTAREA')||
 el.readOnly||el.disabled||el.getAttribute('aria-multiline')==='false')return false;
 return document.execCommand('insertText',false,"""+json.dumps(value)+""");
 })()"""
 view.evaluate_javascript(script,-1,'DesktopPaste',None,None,None)
 return False
class Reply122:
 auto=os.getenv('MUSE_SAVE_REPLIES')=='1' and os.getenv('MUSE_DESK')=='1'
 active=False
 generation=0
 @classmethod
 def command(cls,kind):
  if document!='https://muse.ai/' or view.get_uri()!=document:return False
  Boot61.touched=True
  if kind==17:
   cls.auto=not cls.auto
   cls.active=False
   cls.generation+=1
   notice74(True,'Автосохранение включено и сохранено · Shift+F2 для отключения' if cls.auto else 'Автосохранение выключено')
  else:cls.capture(preview=kind==18)
  return False
 @classmethod
 def event(cls,action):
  if not cls.auto:return
  if action in ('confirmLocalUserSubmission','cancelLocalUserSubmission'):
   cls.generation+=1
   cls.active=action=='confirmLocalUserSubmission'
   if cls.active:
    gen=cls.generation
    cls.anchor=''
    def anchor(v,r):
     if gen!=cls.generation:return
     try:cls.anchor=v.evaluate_javascript_finish(r).to_string()
     except Exception:pass
    view.evaluate_javascript("""(()=>{
     const rows=[...document.querySelectorAll('[data-message-item][data-message-id]')];
     return JSON.stringify(rows.slice(-6).map(x=>[x.dataset.messageId,
      !!x.querySelector('[data-hatch-assistant-message-body] [data-hatch-markdown-streaming=false]')]));
    })()""",-1,'DesktopDraft96',None,None,anchor)
  elif action=='turnFinished' and cls.active:
   cls.active=False
   GLib.timeout_add(900,cls.capture,cls.generation)
 @classmethod
 def capture(cls,gen=None,retry=0,preview=False):
  import base64
  if gen is not None and gen!=cls.generation:return False
  script="""(()=>{
   if(window.frames.length||window.top!==window||location.origin!=='https://muse.ai')return '';
   const visible=e=>e.getClientRects().length&&!e.closest('[aria-hidden=true],[inert],[hidden]')&&getComputedStyle(e).visibility==='visible';
   const items=[...document.querySelectorAll('[data-message-item]')].filter(visible);
   const el=items.at(-1);
   if(!el||el.getBoundingClientRect().bottom<=0||el.getBoundingClientRect().top>=innerHeight)return '';
   if(AUTO122){
    const anchor=ANCHOR122;
    if(!anchor||!el.dataset.messageId)return '';
    const earlier=JSON.parse(anchor);
    if(earlier.some(([id,ready])=>id===el.dataset.messageId&&ready))return '';
    if(!items.slice(0,-1).some(x=>earlier.some(([id])=>x.dataset.messageId===id)))return '';
   }
   const body=el.querySelector('[data-hatch-assistant-message-body]');
   if(!body||!visible(body)||body.querySelector('[data-hatch-markdown-streaming=true]'))return '';
   const chunks=[...body.querySelectorAll('[data-hatch-markdown-streaming=false]')].filter(visible);
   return chunks.filter(x=>!chunks.some(y=>y!==x&&y.contains(x))).map(x=>x.innerText.trim()).join('\\n\\n');
  })()"""
  import json
  script=script.replace('ANCHOR122',json.dumps(getattr(cls,'anchor',''))).replace('AUTO122','true' if gen is not None else 'false')
  def done(v,r):
   if gen is not None and gen!=cls.generation:return
   try:
    raw=v.evaluate_javascript_finish(r).to_string().encode()
    if v.get_uri()!=document or not raw.strip():raise ValueError
    if len(raw)>65536:
     notice74(False,'Ответ превышает 64 КиБ. Файл не создан.')
     return
    print('VIEW136' if preview else 'AUTO122' if gen is not None else 'TEXT122',base64.b64encode(raw).decode(),flush=True)
   except Exception:
    if gen is not None and retry<3:GLib.timeout_add(1200,cls.capture,gen,retry+1)
    else:notice74(False,'Прокрутите к последнему готовому текстовому ответу.')
  view.evaluate_javascript(script,-1,'DesktopDraft96',None,None,done)
  return False

def draft96():
 import base64
 Boot61.touched=True
 if document!='https://muse.ai/' or view.get_uri()!=document or os.getenv('MUSE_PROXY57')!='1':return False
 def done(v,r):
  try:
   raw=v.evaluate_javascript_finish(r).to_string().encode('utf8')
   if v.get_uri()!=document or not raw.strip():raise ValueError
   if len(raw)>65536:
    notice74(False,'Черновик больше 64 КиБ. Сохраните текст по частям.')
    return
   print('DRAFT96',base64.b64encode(raw).decode(),flush=True)
  except Exception:notice74(False,'Выберите непустое поле сообщения')
 script="""(()=>{
 const e=document.activeElement;
 if(!e||window.frames.length||location.origin!=='https://muse.ai'||!e.getClientRects().length||
 e.closest('[role=search],[aria-hidden=true],[aria-multiline=false],[aria-readonly=true]')||
 e.readOnly||e.disabled||getComputedStyle(e).webkitTextSecurity!=='none')return '';
 if(e.tagName==='TEXTAREA')return e.value;
 if(!e.isContentEditable||e.querySelector('input,textarea,[contenteditable=false]'))return '';
 return e.innerText;
 })()"""
 view.evaluate_javascript(script,-1,'DesktopDraft96',None,None,done)
 return False

def guard96():
 def done(v,r):
  try:empty=v.evaluate_javascript_finish(r).to_boolean()
  except Exception:empty=False
  if empty:reload61(True)
  else:notice74(False,'Есть текст в редакторе. Ctrl+S сохранит его. Shift+F5 обновит страницу без сохранения.')
 script="""()=>Array.from(document.querySelectorAll('textarea,[contenteditable]')).every(e=>{
 if(!e.getClientRects().length||e.disabled||e.readOnly)return true;
 return !(e.tagName==='TEXTAREA'?e.value:e.isContentEditable?e.innerText:'').trim()
 })"""
 view.evaluate_javascript('('+script+')()',-1,'DesktopDraft96',None,None,done)

def copy74():
 def result(v,r):
  try:
   import base64
   raw=v.evaluate_javascript_finish(r).to_string().encode('utf8')
   if 0<len(raw)<=32768 and b'\x00' not in raw:
    print('COPY74',base64.b64encode(raw).decode(),flush=True)
  except Exception:pass
 js="""(()=>{
 let el=document.activeElement;
 while(el?.shadowRoot?.activeElement)el=el.shadowRoot.activeElement;
 if(!el||el.closest('[aria-hidden=true], [inert]'))return '';
 if(el.tagName==='INPUT'||el.tagName==='TEXTAREA'){
  if(!['text','search','url','tel','textarea'].includes(el.type))return '';
  return el.value.slice(el.selectionStart,el.selectionEnd)
 }
 return window.getSelection()?.toString()||''
 })()"""
 view.evaluate_javascript(js,-1,'DesktopCopy',None,None,result)
 return False

def export74(mime):
 import time
 extensions={'image/png':'png','image/jpeg':'jpg','image/webp':'webp','image/gif':'gif','application/pdf':'pdf','text/plain':'txt','text/csv':'csv','application/json':'json','audio/mpeg':'mp3','audio/wav':'wav','audio/mp4':'m4a','video/mp4':'mp4','video/quicktime':'mov','video/webm':'webm','application/zip':'zip'}
 ext=extensions.get(mime.split(';',1)[0].strip().lower(),'bin')
 return time.strftime('Export-%Y%m%d-%H%M%S',time.gmtime())+'.'+ext

class Chrome79:
 names=('off','connecting','ready','signed_out','error')
 labels=('нет связи','подключение','подключён','нужен вход','недоступен')
 current=0
 updated=0
 reported=None
 node=None
 @classmethod
 def update(cls,code,node=None):
  import time,json
  Startup83.tick()
  if code>=len(cls.names) or document!='https://muse.ai/' or view.get_uri()!=document or os.getenv('MUSE_PROXY57')!='1':return False
  now=time.monotonic()
  if code==cls.current and node==cls.node and now-cls.updated<8:return False
  cls.node=node
  cls.current=code
  cls.updated=now
  def done(v,result):
   try:ok=v.evaluate_javascript_finish(result).to_boolean()
   except Exception:ok=False
   if not ok:cls.updated=0
   elif cls.reported!=code:
    cls.reported=code
    print('Browser extension',cls.names[code],flush=True)
  script="""(()=>{
 const api=window.endoHatch,account=window.__HATCH_EMBED__?.accountSession;
 if(account==null||typeof api?.setBrowserExtension!=='function')return false;
 api.setBrowserExtension(account,{status:'STATUS',nodeId:NODE80});
 window.linuxChrome125='STATUS';
 window.dispatchEvent(new Event('linuxChrome125'));
 return true
 })()""" .replace('STATUS',cls.names[code]).replace('NODE80',json.dumps(node))
  view.evaluate_javascript(script,-1,None,None,None,done)
  return False

def display139(code):
 if document=='https://muse.ai/' and view.get_uri()==document and os.getenv('MUSE_PROXY57')=='1':
  view.evaluate_javascript("window.linuxProbe139=%d;window.dispatchEvent(new Event('linuxProbe139'))"%code,-1,None,None,None,None)
 return False

def notify207(code):
 if document!='https://muse.ai/' or view.get_uri()!=document or os.getenv('MUSE_PROXY57')!='1':return False
 labels={48:'Linux · Включение подтверждено',49:'Linux · Выключение подтверждено',
         50:'Linux · Результат не подтверждён. Проверьте окно.',51:'Linux · Переключение отменено'}
 if code not in labels:return False
 notice74(code in (48,49),labels[code],True)
 return False

def notice74(success,custom=None,local207=False):
 import json
 js="""(()=>{
 document.querySelector('[data-local-notice74]')?.remove();
 const el=document.createElement('div');
 el.setAttribute('data-local-notice74','');
 el.setAttribute('role','status');
 el.style.cssText='position:fixed;z-index:2147483647;bottom:76px;left:50%;transform:translateX(-50%);padding:12px 18px;border-radius:16px;background:#152337;color:white;font:15px system-ui;pointer-events:none;box-shadow:0 4px 24px #0003';
 el.textContent=CUSTOM??(SUCCESS?'✓  Файл сохранён в Downloads/Muse':'Не удалось сохранить файл');
 (document.querySelector('dialog[open]')||document.body).appendChild(el);
 setTimeout(()=>el.remove(),3200);
 })()""".replace('SUCCESS','true' if success else 'false').replace('CUSTOM',json.dumps(custom))
 if local207:
  js=js.replace('notice74','outcome207').replace('bottom:76px','top:64px').replace('3200','5500')
 view.evaluate_javascript(js,-1,'DesktopNotice',None,None,None)
 return False

class Clip86:
 pending=False
 @classmethod
 def begin(cls,note=False):
  if cls.pending or pending66 is not None or document!='https://muse.ai/' or view.get_uri()!=document or os.getenv('MUSE_PROXY57')!='1':return False
  cls.pending=True
  cls.note=note
  Boot61.touched=True
  def checked(v,r):
   try:allowed=v.evaluate_javascript_finish(r).to_boolean()
   except Exception:allowed=False
   if allowed and view.get_uri()==document:
    print('NOTE95' if note else 'PICK86',flush=True)
   else:
    cls.pending=False
    notice74(False,'Сначала выберите поле сообщения')
  js="""(()=>{
   const e=document.activeElement;
   if(!e||(!e.isContentEditable&&e.tagName!=='TEXTAREA')||e.disabled||e.readOnly||
      e.closest('[role=search],[aria-multiline=false]')||location.origin!=='https://muse.ai'||window.frames.length)return false;
   window.payload86={e,draft:e.tagName==="TEXTAREA"?e.value:e.innerHTML,url:location.href,files:new DataTransfer(),chunks:[]};
   return true
  })()"""
  view.evaluate_javascript(js,-1,'LinuxClip86',None,None,checked)
  return False
 @classmethod
 def finish(cls,payload):
  import json,base64,mimetypes
  if not cls.pending:return False
  def end(error=False):
   cls.pending=False
   view.evaluate_javascript('delete window.payload86',-1,'LinuxClip86',None,None,None)
   if error:notice74(False,'Вставка отменена. Проверьте поле сообщения или используйте окно вложений.')
  if not payload:
   end();return False
  if cls.note:
   try:
    value=payload.decode('utf8')
    if len(payload)>65536 or not value.strip() or any(ord(c)<32 and c not in '\n\t' for c in value):raise ValueError
   except ValueError:end(True);return False
   rows=[]
  else:
   try:rows=unpack66(payload)
   except (ValueError,struct.error):end(True);return False
  def commands():
   if cls.note:
    yield r"""const el=p.e,area=el.tagName==='TEXTAREA';
     if(p.draft!==(area?el.value:el.innerHTML)||el.closest('[role=search],[aria-multiline=false]'))return false;
     const before=area?el.value:el.innerText;
     if(area)el.setSelectionRange(before.length,before.length);
     else{const sel=getSelection(),r=document.createRange();r.selectNodeContents(el);r.collapse(false);sel.removeAllRanges();sel.addRange(r)}
     const text=(before.trim()&&!before.endsWith('\n')?'\n':'')+"""+json.dumps(value)+""";
     return document.execCommand('insertText',false,text)"""
    return
   for name,data in rows:
    for i in range(0,len(data),384*1024):
     chunk=base64.b64encode(data[i:i+384*1024]).decode()
     yield 'p.chunks.push(Uint8Array.from(atob("'+chunk+'"),c=>c.charCodeAt(0)));return true'
    mime=mimetypes.guess_type(name)[0] or 'application/octet-stream'
    yield 'p.files.items.add(new File(p.chunks,'+json.dumps(name)+',{type:'+json.dumps(mime)+'}));p.chunks=[];return true'
   yield """const ev=new ClipboardEvent('paste',{clipboardData:p.files,bubbles:true,cancelable:true});
    if(!ev.clipboardData||ev.clipboardData.files.length!==p.files.files.length)return false;
    p.e.dispatchEvent(ev);return ev.defaultPrevented"""
  seq=commands()
  def send(v=None,r=None):
   if v:
    try:ok=v.evaluate_javascript_finish(r).to_boolean()
    except Exception:ok=False
    if not ok:end(True);return
   part=next(seq,None)
   if part is None:end();return
   if view.get_uri()!=document:end(True);return
   js="""(()=>{const p=window.payload86;
    if(!p||p.url!==location.href||!p.e.isConnected||document.activeElement!==p.e||window.frames.length||
     p.e.disabled||p.e.readOnly||(!p.e.isContentEditable&&p.e.tagName!=='TEXTAREA'))return false;
    """+part+'})()'
   view.evaluate_javascript(js,-1,'LinuxClip86',None,None,send)
  send()
  return False

def listen():
 idx=int(os.getenv("MUSE_INDEX","0"))
 while True:
  raw=stream.read(4)
  if len(raw)!=4:
   GLib.idle_add(Gtk.main_quit)
   return
  n,=struct.unpack("<I",raw)
  if n==0xfffffffa:
   size,=struct.unpack('<I',exact(4))
   if size>65536:return
   GLib.idle_add(Dictation138.finish,exact(size))
   continue
  if n==0xfffffffb:
   size,=struct.unpack('<I',exact(4))
   if size>64*1024*1024:return
   GLib.idle_add(Clip86.finish,exact(size))
   continue
  if n==0xfffffffc:
   code,size=struct.unpack('<IB',exact(5))
   if code!=2 or not 0<size<=128:return
   GLib.idle_add(Chrome79.update,code,exact(size).decode('ascii'))
   continue
  if n==0xfffffffd:
   idx78,answer=struct.unpack('<IB',exact(5))
   GLib.idle_add(complete78,idx78,answer==1)
   continue
  if n==0xfffffffe:
   size,=struct.unpack('<I',exact(4))
   if size>64*1024*1024:return
   GLib.idle_add(finish66,exact(size))
   continue
  if n==0xffffffff:
   length,=struct.unpack('<I',exact(4))
   if not 0<length<=4096:return
   GLib.idle_add(cookie58,exact(length))
   continue
  if n==0:
   event=struct.unpack("<BHHI",exact(9))
   if event[0] in (16,17,18):GLib.idle_add(Reply122.command,event[0])
   elif event[0]==15:GLib.idle_add(draft96)
   elif event[0] in (13,14):GLib.idle_add(Clip86.begin,event[0]==14)
   elif event[0]==12:GLib.idle_add(Chrome79.update,event[3])
   elif event[0]==10 and 48<=event[3]<=51:GLib.idle_add(notify207,event[3])
   elif event[0]==10 and 32<=event[3]<=47:GLib.idle_add(display139,event[3])
   elif event[0]==10:
    custom={7:'Нужен ответ LinuxButton, LinuxField или Linux с действительным кодом.',8:'Не удалось открыть окно Linux.',6:'Настройка не сохранена. Проверьте папку параметров.',4:'✓ Ответ сохранён в проекте. Открыть — F4',5:'Не удалось сохранить ответ.',2:'✓ Черновик сохранён в проекте. Открыть — F4',3:'Не удалось сохранить черновик. Проверьте папку проекта.'}
    GLib.idle_add(notice74,event[3] in (1,2,4),custom.get(event[3]))
   elif event[0]==9:GLib.idle_add(copy74)
   elif event[0]==8:
    Boot61.touched=True
    if not 1<=event[3]<=32768:return
    value=exact(event[3]).decode('utf8')
    if all(ch.isprintable() or ch in '\n\t\u200d\u00a0' for ch in value):
     GLib.idle_add(paste70,value)
   elif event[0]==7:
    if not 1<=event[3]<=1016:return
    Boot61.touched=True
    value=exact(event[3]).decode('utf8')
    if len(value)<=254 and value.isprintable():
     GLib.idle_add(view.execute_editing_command_with_argument,'InsertText',value)
   else:GLib.idle_add(input12,*event)
   continue
  if not 0<n<=4194304:return
  GLib.idle_add(evaluate,idx,exact(n).decode())
  idx=(idx+1)&0xffffffff
import threading
threading.Thread(target=listen,daemon=True).start()
import struct
def emit75(url):
 import base64
 if document=='https://muse.ai/' and view.get_uri()==document and os.getenv('MUSE_PROXY57')=='1' and url.startswith('https://') and len(url.encode())<=4096:
  print('OPEN75',base64.b64encode(url.encode()).decode(),flush=True)
def policy(v,decision,kind):
 if kind in (W.PolicyDecisionType.NAVIGATION_ACTION,W.PolicyDecisionType.NEW_WINDOW_ACTION) and getattr(policy,'started',False):
  nav=decision.get_navigation_action()
  if nav.is_user_gesture() and nav.get_navigation_type()==W.NavigationType.LINK_CLICKED:
   emit75(nav.get_request().get_uri())
 if kind==W.PolicyDecisionType.NAVIGATION_ACTION:
  if getattr(policy,"started",False) or decision.get_request().get_uri()!=document:
   decision.ignore()
   return True
  policy.started=True
 if kind==W.PolicyDecisionType.NEW_WINDOW_ACTION:
  decision.ignore()
  return True
 return False
view.connect("decide-policy",policy)
def key61(widget,event):
 if event.keyval==Gdk.KEY_F3 and document=='https://muse.ai/' and view.get_uri()==document:
  script="""(async()=>{
   if(window.frames.length||location.origin!=='https://muse.ai')return;
   const media=[...document.querySelectorAll('video,img')].filter(m=>{
    const r=m.getBoundingClientRect();
    return r.width>96&&r.height>60&&r.left<=X120&&X120<r.right&&r.top<=Y120&&Y120<r.bottom
   }).sort((a,b)=>Number(b.tagName==='VIDEO')-Number(a.tagName==='VIDEO'));
   const m=media[0],url=m?.currentSrc||m?.src;
   try{
    if(!url||!url.startsWith('blob:'+location.origin+'/'))throw Error();
    const blob=await (await fetch(url)).blob();
    const ext={'image/png':'png','image/jpeg':'jpg','image/webp':'webp','video/mp4':'mp4','video/webm':'webm'}[blob.type.split(';')[0]];
    if(!ext||!blob.size||blob.size>67108864)throw Error();
    const reader=new FileReader();
    reader.onload=()=>window.webkit.messageHandlers.endoHatch.postMessage({action:'saveFile',filename:'Muse-'+Date.now()+'.'+ext,dataBase64:reader.result.split(',')[1]});
    reader.readAsDataURL(blob);
   }catch{
    const msg=document.createElement('div');msg.textContent='Откройте оригинал и наведите курсор на изображение или видео';
    msg.style.cssText='position:fixed;bottom:70px;left:15%;background:#213044;color:white;z-index:2147483646;padding:10px;border-radius:10px';
    (document.querySelector('dialog[open]')||document.body).appendChild(msg);setTimeout(()=>msg.remove(),3000)
   }
  })()"""
  x,y=widget.get_pointer()
  view.evaluate_javascript(script.replace('X120',str(int(x))).replace('Y120',str(int(y))),-1,None,None,None,None)
  return True
 if event.keyval==Gdk.KEY_F7:
  notice74(False,'Chrome · '+Chrome79.labels[Chrome79.current]+'  |  Alt+M в Chrome')
  return True
 if event.keyval==Gdk.KEY_F5 and not event.state & (Gdk.ModifierType.CONTROL_MASK|Gdk.ModifierType.MOD1_MASK):
  if event.state & Gdk.ModifierType.SHIFT_MASK:reload61(True)
  else:guard96()
  return True
 return False
view.connect('key-press-event',key61)
def resource(v,item,req):
 from urllib.parse import urlsplit
 u=urlsplit(req.get_uri())
 if u.scheme not in ("http","https"):return
 host=u.hostname or ""
 import re
 public=host if host in ('muse.ai','nest-static.fbcdn.net','external.xx.fbcdn.net','fonts.gstatic.com','fonts.googleapis.com','cdnjs.cloudflare.com','api.muse.ai','www.google.com','www.gstatic.com','logo.clearbit.com','cdn.brandfetch.io','icons.duckduckgo.com') else 'other'
 if public=='other':
  for suffix in ('fbcdn.net','googleusercontent.com','gstatic.com','googleapis.com','cloudfront.net','meta.com','facebook.net','githubusercontent.com','museai.com','metaaivm.com','amazonaws.com','cloudflare.com'):
   if host.endswith('.'+suffix):public='cdn-'+suffix;break
  if public=='other' and u.path.lower().endswith(('.png','.svg','.ico','.jpg','.webp')):public='other-image' 
 if u.path in ("/","/api/falco","/api/hatch/token","/api/auth/check"):print("Browser route",u.path,flush=True)
 print("Browser category",u.scheme,public,"same" if urlsplit(document).hostname==host else "remote",os.path.splitext(u.path)[1] if u.path.endswith((".js",".css",".png",".woff",".svg",".ico",".json")) else "unknown",flush=True)
 print("Browser resource",req.get_http_method(),public,flush=True)
 def response60(resource,prop):
  reply=resource.get_response()
  if reply:
   print('Browser response',public,reply.get_status_code(),flush=True)
 item.connect("notify::response",response60)
 item.connect("failed",lambda r,error:print("Browser resource-failure",error.code,flush=True))
view.connect("resource-load-started",resource)
view.connect("run-file-chooser",chooser66)
view.load_html(html,document)
GLib.timeout_add(400,snapshot11)
if not os.getenv("MUSE_DESK"):GLib.timeout_add_seconds(74,Gtk.main_quit)
Gtk.main()
