# Isolated WebKit world, no bridge calls or persistence.
labels68=r"""(()=>{
let timer,tip;
function hide(){clearTimeout(timer);tip?.remove();tip=null}
function queue(event){
 hide();
 const target=event.target;
 if(!(target instanceof HTMLElement)||target.isContentEditable||
    target.closest('input,textarea,select,[role=textbox],[aria-hidden=true]'))return;
 timer=setTimeout(()=>{
  if(!target.isConnected)return;
  const el=[target,...target.querySelectorAll('span,div')].slice(0,20)
    .find(n=>n.clientWidth>0&&n.scrollWidth>n.clientWidth+1&&getComputedStyle(n).textOverflow==='ellipsis');
  if(!el||el.isContentEditable||el.closest('input,textarea,select,[role=textbox],[aria-hidden=true]'))return;
  const label=el.innerText.trim();
  if(!label||label.length>180||label.includes('\n'))return;
  const r=el.getBoundingClientRect();
  tip=document.createElement('div');
  tip.setAttribute('aria-hidden','true');
  tip.dir='auto';
  tip.textContent=label;
  tip.style.cssText='position:fixed;z-index:2147483647;background:#192337;color:#fff;font:15px/21px system-ui,sans-serif;padding:6px 11px;max-width:min(440px,85vw);overflow-wrap:anywhere;border-radius:8px;pointer-events:none;box-shadow:0 2px 9px #0003;top:0;left:0';
  (el.closest('dialog[open]')||document.body).appendChild(tip);
  tip.style.left=Math.max(5,Math.min(r.left,innerWidth-tip.offsetWidth-6))+'px';
  tip.style.top=Math.max(5,r.bottom+tip.offsetHeight+10<innerHeight?r.bottom+5:r.top-tip.offsetHeight-5)+'px';
  timer=setTimeout(hide,5000)
 },390)
}
for(const e of ['mouseover','focusin'])addEventListener(e,queue,true);
for(const e of ['mouseout','focusout','pointerdown','keydown','scroll','resize','pagehide'])addEventListener(e,hide,true);
})();"""

# Adjust short dialog labels only. Retain native tooltip handling for longer content.
labels68+=r"""
;(()=>{
const scope='dialog[open],[role=dialog],[aria-modal=true]';
const translations89={
 'Computer use':'Управление ПК','File system access':'Доступ к файлам','Dictation':'Диктовка',
 'Permissions required':'Нужны разрешения','Accessibility':'Универсальный доступ',
 'Screen Recording':'Запись экрана','Open System Settings':'Настройки системы',
 'Computer use enables Muse to click, type, and use apps on your computer.':'Muse может нажимать кнопки, вводить текст и работать с приложениями.',
 'Keep computer awake':'Не переходить в спящий режим','Muse keeps your computer from going to sleep':'Muse не даёт компьютеру перейти в спящий режим',
 'Off':'Выкл.','On':'Вкл.','Manage permissions':'Управление разрешениями','Computer control':'Управление ПК',
 'Ask every time':'Всегда спрашивать','Blocked apps':'Запрещённые приложения','Add app':'Добавить приложение',
 'Muse can’t see or use apps you add here.':'Muse не видит добавленные сюда приложения и не может ими пользоваться.',
 'App permissions':'Доступ к приложениям','Not installed':'Не установлено',
 'The first time you turn on an app, a window opens where you confirm. When you turn off an app here, Muse will be blocked from accessing it.':'При первом включении подтвердите доступ в открывшемся окне. При отключении Muse потеряет доступ к приложению.',
 'Allowed folders':'Разрешённые папки','Add folder':'Добавить папку','Blocked folders':'Запрещённые папки',
 'Muse can see and use the folders you add here and everything in them. A folder you block stays blocked, even if it’s inside one of these.':'Muse получит доступ ко всему содержимому этих папок, кроме запрещённых вложенных папок.',
 'Microphone':'Микрофон','Dictation enables Muse to turn speech to text.':'Диктовка преобразует речь в текст.',
 'Input device':'Устройство ввода','System default':'Как в системе','During dictation':'Во время диктовки',
 'Automatically send':'Автоотправка','Muse sends your message when you finish dictating':'Muse отправит сообщение по окончании диктовки',
 'Play audio cues':'Звуковые сигналы','Muse plays a sound when dictation starts and stops':'Звук в начале и конце диктовки',
 'Stream words as you speak':'Вводить текст сразу','Muse types into other apps as you speak and corrects the text as it goes':'Muse вводит и исправляет текст в других приложениях во время диктовки',
 'Shortcuts':'Сочетания клавиш','Your Device':'На устройстве','Featured apps':'Избранные приложения',
 'Files and Folders':'Файлы и папки','Get the Muse Chrome extension':'Установить расширение Muse для Chrome',
 'These defaults apply when no permission has been saved. “Always allow” choices do not expire.':'Эти настройки действуют, если разрешение ещё не сохранено. Выбор «Всегда разрешать» действует бессрочно.'
};
translations89['Choose when Muse keeps your computer from going to sleep']='Выберите, когда Muse будет предотвращать переход в спящий режим';
translations89['Computer use enables Muse to click, type and use apps on your computer.']=translations89['Computer use enables Muse to click, type, and use apps on your computer.'];
translations89['Browsers on this device']='Браузеры на этом устройстве';
const originals89=new WeakMap();
function localize89(box){
 const text=box.textContent;
 const ru=text.includes('Настройки')&&text.includes('Коннекторы')&&text.includes('Разрешения')&&text.includes('Браузер');
 if(!ru&&!text.includes('Settings'))return;
 const walker=document.createTreeWalker(box,NodeFilter.SHOW_TEXT);
 for(let node=walker.nextNode();node;node=walker.nextNode()){
  if(node.length>240||node.parentElement.isContentEditable||node.parentElement.closest('input,textarea,select,code,pre,script,style,[role=textbox],[aria-hidden=true]'))continue;
  const prior=originals89.get(node);
  if(prior&&node.data===prior.out){
   if(!ru){node.data=prior.orig;originals89.delete(node)}
   continue
  }
  const key=node.data.trim().replaceAll("'",'’');
  if(!ru||!Object.hasOwn(translations89,key))continue;
  const orig=node.data,out=orig.replace(orig.trim(),translations89[key]);
  originals89.set(node,{orig,out});node.data=out;
 }
}
const tracked=new Map();
let pending;
function fit(){
 pending=null;
 for(const [el,old] of tracked){
  if(el.isConnected){
   for(const [k,v,p] of old)el.style.setProperty(k,v,p)
  }
 }
 tracked.clear();
 const keys=['font-size','letter-spacing','white-space','line-height','overflow-wrap'];
 for(const box of document.querySelectorAll(scope)){
  localize89(box);
  for(const el of box.querySelectorAll('span,div,button,label,a')){
   if(el.childElementCount||el.isContentEditable||el.closest('[aria-hidden=true],[role=textbox]')||
      !el.clientWidth||el.clientWidth>310||el.scrollWidth<=el.clientWidth+1||
      el.textContent.length>90||tracked.has(el))continue;
   const style=getComputedStyle(el);
   if(style.textOverflow!=='ellipsis')continue;
   const size=parseFloat(style.fontSize);
   if(size<12||size>20)continue;
   const old=keys.map(k=>[k,el.style.getPropertyValue(k),el.style.getPropertyPriority(k)]);
   tracked.set(el,old);
   const set=(k,v)=>el.style.setProperty(k,v,'important');
   set('font-size',Math.max(12,Math.floor(size*el.clientWidth/el.scrollWidth*2)/2)+'px');
   set('letter-spacing','-0.15px');
   if(el.scrollWidth<=el.clientWidth+1)continue;
   const row=el.closest('button,a,[role=button],[role=tab],[role=menuitem],[role=option]')||el.parentElement;
   if(row.clientHeight<28)continue;
   set('white-space','normal');set('line-height','14px');set('overflow-wrap','anywhere');
   if(el.scrollHeight>28||el.scrollHeight>el.clientHeight+1||row.scrollHeight>row.clientHeight+1){
    for(const [k,v,p] of old)el.style.setProperty(k,v,p);
    tracked.delete(el)
   }
  }
 }
}
function schedule(){if(!pending)pending=setTimeout(fit,100)}
new MutationObserver(records=>{
 if(records.some(r=>r.target.parentElement?.closest(scope)||r.target.closest?.(scope)||
 Array.from(r.addedNodes).some(n=>n.matches?.(scope)||n.querySelector?.(scope))))schedule()
}).observe(document.documentElement,{childList:true,subtree:true,characterData:true,attributes:true,attributeFilter:['open','aria-modal']});
addEventListener('resize',schedule);
schedule();
})();"""
