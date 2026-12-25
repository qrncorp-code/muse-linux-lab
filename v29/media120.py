HOST=b'GKi(async()=>{let e=crypto.randomUUID();return await uu({action:`begin`,id:e}),{write:async t=>{await uu({action:`write`,id:e,dataBase64:jqi(new Uint8Array(t).buffer)})},complete:async t=>{if((await uu({action:`complete`,id:e,filename:t})).cancelled)throw Rh()},discard:async()=>{await uu({action:`discard`,id:e})}}}),ucr((e,t)=>{let n=xd()?.platform;n==null||n===`macos`?Gqi(e,t):Wqi(e,t)})'
# Use the page's own blob accumulator and native saveFile path.
LINUX=b'GKi(null),ucr((e,t)=>Wqi(e,t))'
def adapt(page):
 if page.count(HOST)!=1 or b'function Wqi(e,t)' not in page:return page
 return inline128(playback(page.replace(HOST,LINUX)))

# The desktop adapter keeps a fallback player for local video blobs.
PLAYER=b'let N=e!=null&&j===e,P=(0,U.useCallback)(t=>{M(e),Di(K.MEDIA_VIEWER,`Could not play video`'
RETURN=b'Number.isFinite(xe)&&xe>0?jU(xe*1e3):null;'
FALLBACK="""if(n==="lightbox"&&typeof e==="string"&&e.startsWith("blob:"+location.origin+"/"))return(0,W.jsx)("div",{onClick:ev=>ev.stopPropagation(),style:{display:"flex",flexDirection:"column",alignItems:"center",gap:"8px",maxWidth:"100%",maxHeight:"100%"},children:[
 (0,W.jsx)("video",{src:e,controls:true,playsInline:true,preload:"metadata",style:{width:"min(84vw,960px)",maxHeight:"66vh",background:"#12141a",borderRadius:"14px"},onError:ev=>{ev.currentTarget.hidden=true;ev.currentTarget.nextElementSibling.hidden=false}},e),
 (0,W.jsx)("span",{hidden:true,style:{color:"white"},children:"Видео не открылось. Попробуйте плеер Linux."},e+"-error"),
 (0,W.jsx)("button",{type:"button",style:{padding:"10px 16px",background:"#20334b",color:"white",borderRadius:"16px"},children:"▶  Открыть видео в Linux",onClick:async ev=>{
 ev.stopPropagation();if(!ev.isTrusted)return;
 const btn=ev.currentTarget;btn.disabled=true;
 try{
  const b=await (await fetch(e)).blob();
  if(!b.size||b.size>67108864)throw Error();
  const a=await b.arrayBuffer();
  if(String.fromCharCode(...new Uint8Array(a,4,4))!=="ftyp")throw Error();
  window.webkit.messageHandlers.endoHatch.postMessage({action:`playLinuxVideo`,filename:"video.mp4",dataBase64:jqi(a)})
 }catch{btn.textContent="Используйте … → Сохранить"}finally{btn.disabled=false}
}},"external")]});""".encode()
def playback(page):
 if page.count(PLAYER)!=1:return page
 start=page.index(PLAYER)
 if page.count(RETURN,start,start+3000)!=1:return page
 return page[:start]+page[start:].replace(RETURN,RETURN+FALLBACK,1)

def inline128(page):
 from pathlib import Path
 head=b'function fgr({src:e,posterSrc:t,variant:n,'
 body=b'children:[F!=null&&(0,W.jsx)(lhr,{source:F,mediaId:ae'
 if page.count(head)!=1 or page.count(body)!=1:return page
 flag=b"renderInlineVideoAsPoster:!0}"
 if page.count(flag)!=1:return page
 page=page.replace(flag,b"renderInlineVideoAsPoster:!1}")
 js=Path(__file__).with_name('inline128.js').read_bytes()
 button="""n==='inline'&&(0,W.jsx)('button',{type:'button',style:{position:'absolute',right:8,top:8,zIndex:12,background:'#111827de',color:'white',padding:'6px 12px',borderRadius:20,fontSize:14},onPointerDown:ev=>ev.stopPropagation(),onClick:ev=>{if(!e)h?.(true);inline128(ev)},children:'▶ Видео'}),""".encode()
 return page.replace(head,js+head).replace(body,b'children:['+button+body[10:])
