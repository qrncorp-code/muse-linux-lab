"""Render this client's actual membership in the bundled settings node.list query."""
ANCHOR=b'function Py({onClose:e,isMobile:t,onOpenHomeLinkClaim:n,focusHomeLinkClaim:r,onMobileChildNavigationChange:i})'
QUERY=b'let _=Nr(fo).deviceId,{data:v,isLoading:y,error:b,refetch:x}=Yt();'
CARD=b'children:[C?(0,$.jsx)(Ay,{}):b==null?'
STATE=r"""
function linuxNode150(id,data,loading,error){
 if(error)return 'error';
 if(loading||data==null)return 'loading';
 if(typeof id!=='string'||!id.trim()||!Array.isArray(data.nodes))return 'unknown';
 const rows=data.nodes.filter(n=>typeof n?.node_id==='string'&&yy(n.node_id,id));
 if(!rows.length)return 'missing';
 if(rows.length!==1)return 'unknown';
 const n=rows[0];
 if(n.connection_state==='wakeable')return 'wakeable';
 if(by(n)===true)return 'online';
 if(n.connection_state==='offline'||(n.connection_state==null&&n.online===false))return 'offline';
 return 'unknown';
}
"""
UI=r"""
function linuxDevice150(id,data,busy,error,reload,title){
 const status=linuxNode150(id,data,busy,error);
 const lang=/[а-яё]/i.test(title)?'ru':/Thiết bị/i.test(title)?'vi':(document.documentElement.lang||navigator.language||'en').slice(0,2);
 const labels=({
  ru:['Обновить','Проверяем подключение…','В сети','Не в сети','Доступен для пробуждения','Этого клиента нет в списке устройств','Не удалось получить список','Статус не определён'],
  vi:['Làm mới','Đang kiểm tra…','Trực tuyến','Ngoại tuyến','Có thể đánh thức','Không có trong danh sách thiết bị','Không tải được danh sách','Không rõ trạng thái']
 })[lang]||['Refresh','Checking…','Online','Offline','Wakeable','This client is absent from the device list','Could not load the list','Status unknown'];
 const idx=['','loading','online','offline','wakeable','missing','error','unknown'].indexOf(status);
 return (0,$.jsxs)('div',{role:'status',style:{display:'flex',alignItems:'center',gap:10,padding:'10px 14px',borderRadius:14,background:'rgba(125,132,150,.10)',fontSize:13},children:[
 (0,$.jsx)('span',{'aria-hidden':true,style:{width:8,height:8,flexShrink:0,borderRadius:'50%',background:status==='online'?'#27ab78':busy?'#8793a9':'#cf8526'}}),
 (0,$.jsxs)('div',{style:{flex:1,minWidth:0},children:[(0,$.jsx)('strong',{children:'Muse · Linux'}),(0,$.jsx)('div',{children:labels[idx]})]}),
 (0,$.jsx)('button',{type:'button',disabled:busy,onClick:()=>reload({cancelRefetch:false}),style:{padding:'7px 10px',borderRadius:10,background:'rgba(100,130,180,.14)',fontWeight:500},children:labels[0]})]})
}
"""
def adapt(page):
 if b'linuxNode150' in page or any(page.count(k)!=1 for k in (ANCHOR,QUERY,CARD)):return page
 a,b,c=map(page.index,(ANCHOR,QUERY,CARD))
 if not a<b<c<a+8000:return page
 return page.replace(ANCHOR,(STATE+UI).encode()+ANCHOR).replace(QUERY,QUERY.replace(b'error:b',b'isFetching:busy150,error:b')).replace(CARD,b'children:[linuxDevice150(_,v,!!(busy150||y),b,x,U._(`Devices`,null,{hk:`3SOa0E`})),C?(0,$.jsx)(Ay,{}):b==null?')
