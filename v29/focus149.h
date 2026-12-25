// Track the actual focused native window even when X11 changes the window
// without an intervening unfocused frame. Keep it alive through resignation.
static void focus11(U app,U win){
 static int updating;
 unsigned next=trace->xstate11==3;
 if(updating||(next==focused11&&win==window11&&app==app11))return;
 updating=1;
 unsigned was=focused11;
 U old=window11;
 if(next&&!was)notify149(5,app);
 if(!next&&was)notify149(10,app11);
 if(win!=old)send9(win,"retain");
 app11=app;window11=win;focused11=next;
 if(was&&(!next||win!=old)){
  notify149(12,old);notify149(13,old);
 }
 if(was&&!next)notify149(11,app);
 if(next){
  if(!was)notify149(1,app);
  notify149(3,win);notify149(2,win);
  notify149(6,win);notify149(7,app);
 }
 if(old&&win!=old)send9(old,"release");
 updating=0;
}
