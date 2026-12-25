"""Host-side UI state. Pass data via stdin, never via the command line."""
import json,re,struct,base64,threading
from vault24 import Vault
LAYOUT='hatch:preference:layout-state'
PIN='hatch:preference:side-chats-upgrade-pin-v1:'
FIELDS=set('version sideChatsPanelWidth dockPrimaryListHeight fullChatStatusPanelOpen libraryArtifactsView librarySearchView goalsFirstSection goalsOrder goalsShowSubtitles sideChatsChannelsExpanded sideChatsExpanded sideChatsByUser skeletonHintsByUser connectionsByUser'.split())
PREFIX82='hatch:preference:'
EXTRA82=tuple(PREFIX82+k for k in ('audio-playback-rate','voice-call-position','side-panel-chat-width','side-panel-chat-width-phone-call','panel-width-side-panel-shopping'))
UI105={PREFIX82+"chat-theme-sync":("on","off"),PREFIX82+"library-artifacts-sort":("auto","modified","date","name")}
def extra82(key,value):
 if value=='':return True
 if len(value)>256:return False
 if key==EXTRA82[0]:return bool(re.fullmatch(r'[0-4](?:[.][0-9]{1,8})?',value)) and 0<float(value)<=4
 if key==EXTRA82[1]:
  try:d=json.loads(value)
  except ValueError:return False
  if not isinstance(d,dict) or not d or set(d)-{'side','fraction','width'}:return False
  if 'side' in d or 'fraction' in d:
   if d.get('side') not in ('left','right') or type(d.get('fraction')) not in (int,float) or not 0<=d['fraction']<=1:return False
  return 'width' not in d or type(d['width']) in (int,float) and 150<=d['width']<=330
 return bool(re.fullmatch('[0-9]{3,4}',value)) and 320<=int(value)<=8192
def valid(key,value):
 if not isinstance(key,str) or not isinstance(value,str) or len(value)>16384:return False
 if key in UI105:return not value or value in UI105[key]
 if key in EXTRA82:return extra82(key,value)
 if key.startswith(PIN):return bool(re.fullmatch('[a-zA-Z0-9_.:-]{1,180}',key[len(PIN):])) and value=='1'
 if key!=LAYOUT:return False
 state=json.loads(value)
 return isinstance(state,dict) and 'version' in state and not set(state)-FIELDS
class Preferences:
 def __init__(self,path):
  self.lock=threading.Lock()
  self.vault=Vault(path)
  self.data=json.loads(self.vault.raw or b'{}')
 def receive(self,packet):
  try:
   obj=json.loads(base64.b64decode(packet,validate=True))
   key,value=obj['key'],obj['value']
   if not valid(key,value):return False
   with self.lock:
    if self.data.get(key)==value:return True
    update=dict(self.data)
    if (key in EXTRA82 or key in UI105) and not value:update.pop(key,None)
    else:update[key]=value
    if len(update)>32:return False
    self.vault.save(json.dumps(update).encode())
    self.data=update
   return True
  except (ValueError,TypeError,KeyError,RecursionError,OSError):return False
 def inject(self,scripts):
  with self.lock:values=json.dumps(list(self.data.items()),ensure_ascii=True)
  code=('''(()=>{
 if(window.origin!=='https://muse.ai'||location.pathname!=='/'||window.top!==window)return;
 try{
  for(const [k,v] of VALUES)localStorage.setItem(k,v);
  const keys=KEYS,previous=new Map(keys.map(k=>[k,localStorage.getItem(k)]));
  function sync(){
   for(const key of keys){
    const current=localStorage.getItem(key);
    if(previous.get(key)===current||current?.length>256)continue;
    window.webkit.messageHandlers.endoHatch.postMessage({action:'setDurablePreference',key,value:current??''});
    previous.set(key,current);
   }
  }
  setInterval(sync,650);
  addEventListener('pagehide',sync);
  addEventListener('visibilitychange',sync);
 }catch{}
})()'''.replace('KEYS',json.dumps(EXTRA82+tuple(UI105))).replace('VALUES',values)).encode()
  return struct.pack('<II',0,len(code))+code+scripts
