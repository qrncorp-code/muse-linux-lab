"""Compatibility layer for list queries in the pinned desktop page only."""
SKILL=b'async function nr(e){try{return{skills:tr(await e(`skills.list`,{}))??[]}}catch{return{skills:[]}}}'
CUSTOM=b'noiseFn:async e=>Yn(await e.sendRequest(`custom_connectors.list`,{}))'
HELPER="""
async function linuxCatalog88(kind,request,parse){
 const skills=kind==='skills';
 function report(code){
  try{
   const id='linux88-'+kind;
   document.getElementById(id)?.remove();
   if(!code)return;
   const lang=(navigator.languages?.[0]||'en').slice(0,2);
   const words={
    ru:['Навыки','Коннекторы','Не удалось получить список','Некорректный ответ'],
    vi:['Kỹ năng','Trình kết nối','Không tải được danh sách','Phản hồi không hợp lệ'],
    en:['Skills','Connectors','Could not load list','Invalid response']
   };
   const labels=words[lang]||words.en;
   const el=document.createElement('div');
   el.id=id;el.setAttribute('role','status');
   el.textContent=labels[skills?0:1]+' · '+labels[code];
   el.style.cssText='position:fixed;z-index:2147483646;left:50%;transform:translateX(-50%);pointer-events:none;box-sizing:border-box;width:max-content;max-width:95%;padding:10px 14px;border-radius:12px;background:#182334;color:#ffe2ac;font:14px/20px system-ui;bottom:'+(skills?68:136)+'px';
   (document.querySelector('dialog[open]')||document.body).appendChild(el);
   setTimeout(()=>el.remove(),7000);
  }catch{}
 }
 let raw;
 try{
  try{raw=await request()}
  catch(err){
   if(err?.status||err?.response||!['NetworkError','TimeoutError'].includes(err?.name))throw err;
   await new Promise(resolve=>setTimeout(resolve,450));
   raw=await request()
  }
 }catch(err){report(2);throw err}
 try{
  const out=parse(raw);
  report(Array.isArray(raw?.[kind])&&Array.isArray(out)&&(!skills||!raw.skills.length||out.length)?0:3);
  return out
 }catch(err){report(3);throw err}
}
""".encode()
NEW_SKILL=b'async function nr(e){try{return{skills:await linuxCatalog88("skills",()=>e(`skills.list`,{}),tr)??[]}}catch{return{skills:[]}}}'
NEW_CUSTOM=b'noiseFn:async e=>linuxCatalog88("connectors",()=>e.sendRequest(`custom_connectors.list`,{}),Yn)'
def adapt(page):
 if page.count(SKILL)!=1 or page.count(CUSTOM)!=1 or b'linuxCatalog88' in page:return page
 a,b=page.index(CUSTOM),page.index(SKILL)
 if a>=b or b'//# endo-chunk=' in page[a:b]:return page
 from permissions119 import adapt as display119
 from media120 import adapt as media120
 from settings125 import adapt as linux125
 import devices150
 return devices150.adapt(linux125(media120(display119(page.replace(CUSTOM,NEW_CUSTOM).replace(SKILL,HELPER+NEW_SKILL)))))
