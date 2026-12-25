static void stress26(void);
#include "fields14.h"
#include "focus.h"
static void relay10(void);
static void task_state(void);
#include "input.h"
#include "tree.h"
#include "labels19.h"
#include "drawing47.h"
static void capture(U app){
 U windows=send9(app,"windows"),count=send9(windows,"count"),win=0;
 double best=0;
 for(U i=0;i<count&&i<32;i++){
 U candidate=((Imp)0x7ff802a28080)(windows,sel9("objectAtIndex:"),i,0,0,0);
 U content=send9(candidate,"contentView");
 if(!content)continue;
 Rect size=((Rect(*)(U,U))0x7ff802a28840)(content,sel9("bounds"));
 if(size.w<80||size.h<64||size.w>2048||size.h>1536)continue;
 double score=size.w*size.h+((send9(candidate,"isVisible")&1)?5000000:0);
 if(score>best){win=candidate;best=score;}
 }
 if(!win)return;
 U view=send9(win,"contentView");
 if(!view)return;
 trace->frames++;
 trace->win11=(send9(app,"isActive")&1)|((send9(win,"isKeyWindow")&1)<<1)|((send9(win,"isVisible")&1)<<2)|((send9(win,"isMainWindow")&1)<<3)|((send9(win,"occlusionState")&0xffff)<<4);
 focus11(app,win);
 if(focused11&&trace->frames==3){send9(app,"updateWindows");send9(win,"displayIfNeeded");send9(((U(*)(const char*))0x7ff802a2ca26)("CATransaction"),"flush");}
 active28=0;vi=0;hierarchy(view,0);
 {send9(view,"layoutSubtreeIfNeeded");send9(view,"display");}
 trace->subviews=send9(send9(view,"subviews"),"count");
 Rect rect=((Rect(*)(U,U))0x7ff802a28840)(view,sel9("bounds"));
 if(!(rect.w>=1&&rect.h>=1&&rect.w<=2048&&rect.h<=1536))return;
 unsigned w=trace->width=rect.w,h=trace->height=rect.h;
 trace->rendered=1;
 U layer=send9(view,"layer");if(!layer)return;
 trace->layers=send9(send9(layer,"sublayers"),"count");
 trace->rendered=2;
 U color=rgb();
 U gc=((U(*)(void*,U,U,U,U,U,unsigned))0x7ff80977257c)(trace->pixels,w,h,8,4*w,color,0x2002);
 ((void(*)(U))0x7ff80975a2ca)(color);
 if(!gc)return;
 trace->rendered=3;
 if(trace->frames==2){
 U cls=((U(*)(const char*))0x7ff802a2ca26)("NSGraphicsContext");
 U ng=((U(*)(U,U,U,U))0x7ff802a28080)(cls,sel9("graphicsContextWithCGContext:flipped:"),gc,0);
 ((void(*)(U,U,Rect,U))0x7ff802a28080)(view,sel9("displayRectIgnoringOpacity:inContext:"),rect,ng);
 }else{
 ((void(*)(U,double,double))0x7ff8097b097c)(gc,0,h);
 ((void(*)(U,double,double))0x7ff8097752a5)(gc,1,-1);
 U presentation=send9(layer,"presentationLayer");if(presentation)layer=presentation;
 ((void(*)(U,U,U))0x7ff802a28080)(layer,sel9("renderInContext:"),gc);
 draw47(gc,view);
 // The old screen matchers now count test frames only.
 if(vi>19&&trace->dims[17].w==345&&trace->dims[19].w==45)trace->welcome20++;
 if(vi>30&&trace->dims[21].w==318&&trace->dims[22].w==438)trace->login20++;
 }
 ((void(*)(U))0x7ff8097e374a)(gc);
 trace->rendered=4;
 trace->ready9=1;while(trace->ready9){checkpoint();rest23(300000);}
 if(trace->events)burst28=12;
 input10(app,win);
 ((void(*)(U))0x7ff80978e3ac)(gc);
}
static void native14(U i){if(((U(*)(U,long))0x7ff802d02237)(0,0)<trace->due14)trace->early14++;trace->native14[i]++;}
static void now10(U v){trace->async++;}
static void later10(U v){trace->delayed++;}
static void sample_body104(U timer,U app){
 if(burst28||active28){
  if(burst28)--burst28;
  skip28=0;trace->fast28++;
 }else{
  if(skip28){--skip28;return;}
  skip28=3;trace->slow28++;
 }
 if(!trace->reopen&&!trace->frames){capture(app);if(!trace->frames)reopen14(app);}
 state15();
 if(trace->frames%8==4)((int(*)(U))0x7ff802d303de)(0);
 trace->used14=used;trace->reuse14=reused14;trace->fail14=failed14;
 trace->nports14=port_count;
 trace->q14[0]=pending;trace->q14[1]=request_count;trace->q14[2]=help;trace->q14[3]=queued;
 task_state();
 stress26();
 for(unsigned i=0;i<8;i++){unsigned before=trace->read10;relay10();if(before==trace->read10)break;}
 if(trace->frames==4){test10();if(!trace->enabled24)profiletest15();}
 if(trace->frames>5&&!trace->async){trace->forced++;((void(*)(U))0x7ff802ce1d2c)(0);}
 capture(app);
}
static void watch108(U app);
static void sample(U timer,U app){
 // A modal event loop can run inside a callback. Never relay a packet twice.
 static _Thread_local int busy;
 if(busy)return;
 busy=1;heartbeat108=0;watch108(app);sample_body104(timer,app);heartbeat108=mono();busy=0;
}
// afterWaiting callback runs in the app's run loop, outside the trap.
static _Atomic unsigned restores108;
static void resume108(U observer,U activity,U app){
 if(activity!=64||!recover108||!heartbeat108)return;
 recover108=0;
 U now=mono();
 if(now>=heartbeat108 && now-heartbeat108>=1500000000UL){
  restores108++;
  sample(0,app);
 }
}
static void watch108(U app){
 static int installed;
 if(installed||trace->frames<160)return;
 installed=1;
 U ctx[]={0,app,0,0,0};
 U loop=((U(*)(void))0x7ff802f12118)();
 U observer=((U(*)(U,U,int,long,void(*)(U,U,U),U*))0x7ff802f34eca)(0,64,1,0,resume108,ctx);
 if(observer)((void(*)(U,U,U))0x7ff802f3504e)(loop,observer,*(U*)0x7ff84020a558);
 }
static void late_frame(U app){
 ((void(*)(U,U,void(*)(U)))0x7ff802cd9cf0)(0x7ff8437ba780,0,now10);
 U dt=((U(*)(U,long))0x7ff802d02237)(0,250000000);
 after10(dt,0x7ff8437ba780,0,later10);
 trace->due14=dt;for(U i=0;i<2;i++){U q=i?((U(*)(U,U))0x7ff802ce1f6c)(21,0):0x7ff8437ba780;((void(*)(U,U,U,Task10))0x7ff802ce8f70)(dt,q,i,native14);}
 if(send9(send9(app,"windows"),"count")>1)capture(app);
 U ctx[]={0,app,0,0,0};
 double now=((double(*)(void))0x7ff802f11a99)();
 U timer=((U(*)(U,double,double,U,U,void(*)(U,U),U*))0x7ff802f11b6d)(0,now+.25,.0625,0,0,sample,ctx);
 U loop=((U(*)(void))0x7ff802f12118)();
 // kCFRunLoopCommonModes in this cache includes the default and tracking modes.
 if(timer)((void(*)(U,U,U))0x7ff802f1215c)(loop,timer,*(U*)0x7ff84020a558);
}
