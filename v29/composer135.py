import base64,json,re,threading,time,struct
from vault24 import Vault
class Drafts:
 def __init__(self,path):
  self.lock=threading.Lock()
  self.v=Vault(path)
  self.rows=json.loads(self.v.raw or b'{}')
  self.purge()
 def purge(self):
  cutoff=time.time()-86400
  new={k:v for k,v in self.rows.items() if v[0]>cutoff}
  if new!=self.rows:self.commit(new)
 def commit(self,d):
  self.v.save(json.dumps(d,ensure_ascii=False).encode())
  self.rows=d
 def receive(self,raw):
  try:
   obj=json.loads(base64.b64decode(raw,validate=True))
   k,v=obj['key'],obj['value']
   if not re.fullmatch(r'[a-zA-Z0-9_-]{43}/(?:main|draft|thread:[a-zA-Z0-9_.:-]{1,200})',k) or not isinstance(v,str) or len(v.encode())>32768:return False
   with self.lock:
    d=dict(self.rows)
    d.pop(k,None)
    if v:d[k]=[time.time(),v]
    if len(d)>12:d.pop(next(iter(d)))
    self.commit(d)
   return True
  except (ValueError,OSError,TypeError,KeyError,RecursionError):return False
 def inject(self,scripts):
  with self.lock:
   self.purge()
   data=json.dumps(list(self.rows.items()))
  code=("if(window.top===window&&window.origin==='https://muse.ai'&&location.pathname==='/')window.linuxRestore135="+data+";").encode()
  return struct.pack('<II',0,len(code))+code+scripts

JS=r"""
const linuxText135=(()=>{
 const check135=action=>{try{window.webkit.messageHandlers.endoHatch.postMessage({action})}catch{}};
 check135('draftInit');
 const saved=new Map(Array.isArray(window.linuxRestore135)?window.linuxRestore135:[]),jobs=new Map();
 try{delete window.linuxRestore135}catch{}
 try{for(const k of saved.keys())if(sessionStorage.getItem('cleared135/'+k))saved.delete(k)}catch{}
 let owner=null,current=null;
 function flush(key){
   const job=jobs.get(key);
   if(!job)return;
   clearTimeout(job.timer);
   try{
     window.webkit.messageHandlers.endoHatch.postMessage({action:'linuxDraft135',key,value:job.text});
     jobs.delete(key);
   }catch{}
 }
 function put(route,text){
   if(!owner||!route||!ov(route)||typeof text!=='string')return;
   const key=owner+'/'+route;
   if(!text&&!saved.has(key))return;
   try{if(!text)sessionStorage.setItem('cleared135/'+key,'1')}catch{}
   if(text)saved.set(key,[Date.now()/1000,text]);else saved.delete(key);
   clearTimeout(jobs.get(key)?.timer);
   jobs.set(key,{text,timer:setTimeout(()=>flush(key),350)});
   if(!text)flush(key);
 }
 function activate(e){
   current=e;
   check135(ov(iv(e)?.activeRouteKey||'')?'draftChat':'draftOther');
   const route=iv(e)?.activeRouteKey,id=owner;
   if(!id||!route)return;
   setTimeout(()=>{
     if(e!==current||id!==owner||route!==iv(e)?.activeRouteKey)return;
     const row=saved.get(id+'/'+route),c=e.getState().composer;
     if(row&&Date.now()/1000-row[0]<86400&&!c.inputValue&&!c.pendingSend&&!c.pendingAttachments?.length)
       I8e(e,row[1],'composer/restoreLinuxDraft',false);
   },30);
 }
 function all(){for(const k of jobs.keys())flush(k)}
 window.addEventListener('pagehide',all);
 window.addEventListener('visibilitychange',all);
 return {activate,put,scope(id){if(owner!==id){all();owner=id;check135(id?'draftOwner':'draftAnon');if(current)activate(current)}},
 reset(e){if(e===current){all();current=null}}};
})();
"""
PATCH=[
 ('a.some(e=>i[e]!==r[e])&&e.setState(i,!1,n)}function N8e','a.some(e=>i[e]!==r[e])&&e.setState(i,!1,n);if(i.composer&&i.composer.inputValue!==r.composer?.inputValue)linuxText135.put(iv(e)?.activeRouteKey,i.composer.inputValue)}function N8e'),
 ('var VPe=new WeakMap;function iv(e)',JS+'var VPe=new WeakMap;function iv(e)'),
 ('function gla({children:e,viewerKey:t}){let n=hla(t),','function gla({children:e,viewerKey:t}){let n=hla(t);linuxText135.scope(n);let '),
 ('function UPe(e){VPe.delete(e)}','function UPe(e){linuxText135.reset(e);VPe.delete(e)}'),
 ('n.generation+=1,r==null&&ov(t))return','n.generation+=1,r==null&&ov(t))return linuxText135.activate(e)'),
 ('nw(e,()=>r??HC,`composer/activateRoute(${t})`)}','nw(e,()=>r??HC,`composer/activateRoute(${t})`);linuxText135.activate(e)}'),
 ('e.setState({composer:i},!1,n)}function rw','e.setState({composer:i},!1,n);if(r.inputValue!==i.inputValue&&!String(n).startsWith("composer/activateRoute")&&n!=="composer/restoreLinuxDraft")linuxText135.put(a?.activeRouteKey,i.inputValue)}function rw'),
 ('return n.activeRouteKey=t,n.activeScope=a,n.routeScopes.set(a,a)','return linuxText135.put("draft",""),n.activeRouteKey=t,n.activeScope=a,n.routeScopes.set(a,a)')]
def adapt(page):
 if b'linuxText135' in page or any(page.count(a.encode())!=1 for a,b in PATCH):return page
 for a,b in PATCH:page=page.replace(a.encode(),b.encode())
 return page
