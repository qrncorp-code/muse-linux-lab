"""Display-only changes to connector settings in the pinned WebKit page."""
SUB=b'e.modeSource===`user_override`?U._(`Custom`,null,{hk:`1UjwEP`}):void 0'
TOP=b'children:[(0,$.jsx)(LS,{pending:f}),s.map((e,t)=>'
JS=r"""
function linux119(method,custom){
 const label=method.modeSource==='user_override'?
  (/[а-я]/i.test(method.label)?'Изменено вручную':typeof custom==='string'?custom:'Custom'):'';
 const key=typeof method.key==='string'&&/^[a-zA-Z][a-zA-Z0-9_.:/-]{0,95}$/.test(method.key)?method.key:'';
 return [label,key&&key!==method.label?key:''].filter(Boolean).join(' · ')||undefined
}
function mismatch119(connector,sections){
 if(![connector?.displayName,connector?.slug].some(x=>/^eleven[-_ ]?labs$/i.test(x)))return false;
 return sections.some(s=>s.groups.some(g=>g.methods.some(m=>/tool_ads_|campaign|ad_account|adset|ad_creative|рекламн|кампани[ий]|chiến dịch/i.test(m.key+' '+m.label))))
}
function locale119(sections){
 for(const section of sections)for(const group of section.groups)for(const m of group.methods){
  if(/[а-яё]/i.test(m.label))return 'ru';
  if(/[ăđơưẠ-ỹ]/i.test(m.label))return 'vi';
 }
 return (navigator.language||'en').slice(0,2)
}
function message119(lang){
 return ({ru:'В списке ElevenLabs есть рекламные операции. Проверьте назначение прав перед изменением.',vi:'Danh sách ElevenLabs có thao tác quảng cáo. Kiểm tra quyền trước khi thay đổi.'})[lang]||'Advertising actions appear under ElevenLabs. Check the permissions before changing them.'
}
"""
ANCHOR=b'function LC(e){return e.modeOptions??FC}'
NEW_SUB=b'linux119(e,U._(`Custom`,null,{hk:`1UjwEP`}))'
NEW_TOP=TOP.replace(b's.map','mismatch119(hn,s)&&(0,$.jsx)(`div`,{role:`status`,style:{padding:`10px 14px`,background:`#fff1cd`,color:`#643500`,borderRadius:12,fontSize:13},children:message119(locale119(s))}),s.map'.encode())
def adapt(page):
 if b'function linux119(' in page or any(page.count(marker)!=1 for marker in (SUB,TOP,ANCHOR)):return page
 return page.replace(ANCHOR,ANCHOR+JS.encode()).replace(SUB,NEW_SUB).replace(TOP,NEW_TOP)
