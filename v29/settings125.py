"""Settings integration for the pinned Muse resources."""
HELPER=r"""
function linuxWatch125(f){
 window.addEventListener("linuxChrome125",f);
 return ()=>window.removeEventListener("linuxChrome125",f)
}
function linuxState125(){return window.linuxChrome125||"off"}
function watchProbe139(f){
 window.addEventListener('linuxProbe139',f);
 return ()=>window.removeEventListener('linuxProbe139',f)
}
function stateProbe139(){return window.linuxProbe139??-1}
function native142(native,ru,vi){
 const t=ru?['Авторизация Muse','готово','нет доступа','нет данных','нужен перезапуск','недоступно','Интерфейс','Запись экрана']:
 vi?['Quyền Muse','sẵn sàng','chưa cấp','chưa rõ','cần khởi động lại','không khả dụng','Trợ năng','Ghi màn hình']:
 ['Muse authorization','ready','not granted','unknown','restart required','unavailable','Accessibility','Screen Recording'];
 function value(v){return t[v===true?1:v===false?2:3]}
 const os=Array.isArray(native?.osPermissions)?native.osPermissions:[];
 return [t[0]+' · '+value(native?.authorizationReady),...['accessibility','screenRecording'].map((id,i)=>{
  const row=os.find(x=>x?.id===id);
  return t[i+6]+' · '+(row?.isAvailable===false?t[5]:row?.requiresRestart===true?t[4]:value(row?.isUsable??row?.granted))
 })].join('   /   ')
}
function linuxCard125({kind,native}){
 const mask=Q.useSyncExternalStore(watchProbe139,stateProbe139,stateProbe139);
 const state=Q.useSyncExternalStore(linuxWatch125,linuxState125,linuxState125);
 const locale=(document.documentElement.lang||navigator.language||'en').slice(0,2);
 const ru=locale==='ru'||document.querySelector('[role=dialog]')?.textContent.includes('Настройки');
 const vi=!ru&&locale==='vi';
 const words=ru?['Проект Linux','Открыть в Chrome','Папка проекта','Окна Linux','Открыть панель','Выберите вкладку проекта в панели Muse. Доступ на 30 минут.','Выберите окно в панели. «После ответа» выполняет разрешённое действие один раз. Shift+F3 открывает предпросмотр. Системные разрешения ниже относятся к macOS.','Подключено','Подключение…','Войдите в Muse в Chrome','Нет связи','Расширение Chrome','Открыть проект']:
 vi?['Dự án Linux','Mở trong Chrome','Thư mục dự án','Cửa sổ Linux','Mở bảng điều khiển','Chọn thẻ dự án trong Muse. Truy cập trong 30 phút.','Shift+F3 xem trước thao tác Linux từ câu trả lời cuối. Quyền bên dưới dành cho macOS.','Đã kết nối','Đang kết nối…','Đăng nhập Muse trong Chrome','Mất kết nối','Tiện ích Chrome','Mở dự án']:
 ['Linux project','Open in Chrome','Project folder','Linux windows','Open controls','Share the project tab in Muse. Access lasts 30 minutes.','Shift+F3 previews the Linux action from the last reply. Permissions below apply to macOS.','Connected','Connecting…','Sign in to Muse in Chrome','Disconnected','Chrome extension','Open project'];
 const chrome=kind==='browser',pc=kind==='pc';
 const labels=ru?['Проверить доступ Linux','Проверяю…','Ошибка проверки','Интерфейс','Снимок экрана','Чтение и запись проекта','доступно','недоступно']:
 vi?['Kiểm tra Linux','Đang kiểm tra…','Lỗi kiểm tra','Giao diện','Ảnh màn hình','Đọc và ghi dự án','có','không']:
 ['Check Linux access','Checking…','Check failed','Accessibility','Screen capture','Project read/write','available','unavailable'];
 const report=mask===33?labels[1]:mask<40?labels[2]:[0,1,2].filter(i=>pc||i===2).map(i=>labels[i+3]+': '+labels[mask&(1<<i)?6:7]).join(' · ');
 const text=words[chrome?11:pc?3:0],ok=state==='ready';
 const sub=words[chrome?(ok?7:state==='connecting'?8:state==='signed_out'?9:10):pc?6:5];
 const button=(label,action)=>(0,$.jsx)('button',{type:'button',style:{padding:'7px 12px',fontSize:14,color:'white',fontWeight:500,borderRadius:12,background:'#235ac7',cursor:'pointer'},onClick:event=>{
  if(event.isTrusted)window.webkit.messageHandlers.endoHatch.postMessage({action})
 },children:label});
 return (0,$.jsxs)('section',{'data-linux-card':kind,style:{display:'grid',gap:6,background:'rgba(65,130,220,.10)',padding:'13px 16px',borderRadius:16},children:[
 pc&&(0,$.jsx)('div',{role:'status',style:{fontSize:14,lineHeight:1.45,borderBottom:'1px solid #8995af50',paddingBottom:6},children:native142(native,ru,vi)}),
 (0,$.jsx)('strong',{style:{fontSize:16},children:text}),
 (0,$.jsx)('div',{role:'status',style:{fontSize:14,lineHeight:1.35},children:(chrome?(ok?'🟢 ':'● '):'')+sub}),
 (0,$.jsxs)('div',{style:{display:'flex',gap:7,flexWrap:'wrap'},children:[
 pc?button(ru?'Диагностика':vi?'Chẩn đoán':'Diagnostics','linuxReadiness207'):!chrome&&button(labels[0],'linuxProbe139'),
 pc&&button(ru?'После ответа':vi?'Sau phản hồi':'After reply','linuxAfter140'),
 pc?button(words[4],'linuxWindows125'):button(words[chrome?12:1],'linuxProject125'),
 !pc&&!chrome&&button(words[2],'linuxFolder125')]}),
 !chrome&&mask>=0&&(0,$.jsx)('div',{role:'status',style:{fontSize:14,lineHeight:1.4},children:report})]})
}
""".encode()
A=b'function ap(){return np((0,Q.useSyncExternalStore)(yn,Bc,ip)?.chromeExtension)?'
B=b'o=t?.chromeExtension,s=rp(o);return n==null&&s==null?null:'
C=b'backBusy:c!=null,children:[i==null?(0,$.jsx)(i_,{})'
D=b'children:U._(`Computer use`,null,{hk:`2hnN0Y`})}),children:['
E=b'children:i._(`Browsers on this device`,null,{hk:`256bpl`,project:`meta-ai-macos`})'
def adapt(page):
 if page.count(b'm=r?.authorizationReady===!0;return r==null?null:')!=1:return page
 if b'linuxCard125' in page or any(page.count(x)!=1 for x in (A,B,C,D,E)):return page
 watch=b'(0,Q.useSyncExternalStore)(linuxWatch125,linuxState125,linuxState125)'
 card=b'(0,$.jsx)(linuxCard125,{kind:"browser"})'
 return (page.replace(A,HELPER+A.replace(b'return np(',b'const is125='+watch+b';return np(').replace(b'Extension)?',b'Extension)&&is125==="off"?'))
  .replace(B,b'o=t?.chromeExtension,s=rp(o),status125='+watch+b';return n==null&&s==null&&status125==="off"?null:')
  .replace(b's===`status`&&o!=null&&(0,$.jsx)(yw,{chromeExtension:o}),s===`upsell`&&(0,$.jsx)(op,{subsurface:`browser`})',b'status125!=="off"?'+card+b':s===`status`&&o!=null&&(0,$.jsx)(yw,{chromeExtension:o}),status125==="off"&&s===`upsell`&&(0,$.jsx)(op,{subsurface:`browser`})')
  .replace(C,C.replace(b'children:[',b'children:[ye==null&&(0,$.jsx)(linuxCard125,{kind:"files"}),'))
  .replace(D,D+b'(0,$.jsx)(linuxCard125,{kind:"pc",native:r}),'))
