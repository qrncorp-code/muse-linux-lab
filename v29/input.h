typedef struct {double x,y;} XY10;
#include "text32.h"
static U chars10(unsigned u){
 unsigned short s[2]={u,0};U n=u?1:0;
 if(u>65535&&u<=0x10ffff){u-=65536;s[0]=0xd800+(u>>10);s[1]=0xdc00+(u&1023);n=2;}
 U cls=((U(*)(const char*))0x7ff802a2ca26)("NSString");
 return ((U(*)(U,U,void*,U))0x7ff802a28080)(cls,sel9("stringWithCharacters:length:"),s,n);
}
// Avoid AppKit's nested mouse tracking loop: Linux pumps input between frames.
static U pressed16;
static int click16(U win,XY10 point,U type){
 if(type!=1&&type!=2)return 0;
 if(type==2&&!pressed16)return 0;
 U view=send9(win,"contentView");
 U hit=((U(*)(U,U,XY10))0x7ff802a28080)(view,sel9("hitTest:"),point);
 U button=((U(*)(const char*))0x7ff802a2ca26)("NSButton");
 for(int n=0;hit&&n<32;n++){
  if(((Imp)0x7ff802a28080)(hit,sel9("isKindOfClass:"),button,0,0,0)&1)break;
  hit=send9(hit,"superview");
  if(n==31)hit=0;
 }
 U old=pressed16;
 pressed16=type==1&&hit?send9(hit,"retain"):0;
 if(type==2&&hit&&hit==old&&(send9(hit,"isEnabled")&1)){
  trace->clicked20=trace->frames;
  ((Imp)0x7ff802a28080)(hit,sel9("performClick:"),0,0,0,0);
  trace->clicks16++;
 }
 if(old)send9(old,"release");
 return type==2||pressed16;
}
static void input10(U app,U win){
 unsigned n=trace->events;trace->events=0;
 if(!n||n>32)return;
 U cls=((U(*)(const char*))0x7ff802a2ca26)("NSEvent");
 U num=send9(win,"windowNumber");
 static unsigned serial;
 for(unsigned i=0;i<n;i++){
  int*e=trace->batch[i];U type=e[0],evt=0;
  XY10 loc={e[1],(double)trace->height-e[2]};
  double t=mono()/1e9;
  if(type==10||type==11){
   evt=((U(*)(U,U,U,XY10,U,double,U,U,U,U,U,U))0x7ff802a28080)(cls,sel9("keyEventWithType:location:modifierFlags:timestamp:windowNumber:context:characters:charactersIgnoringModifiers:isARepeat:keyCode:"),type,loc,e[3],t,num,0,chars10(e[4]),chars10(e[5]),0,e[6]);
  }else if(type>=1&&type<=7){
   evt=((U(*)(U,U,U,XY10,U,double,U,U,U,U,float))0x7ff802a28080)(cls,sel9("mouseEventWithType:location:modifierFlags:timestamp:windowNumber:context:eventNumber:clickCount:pressure:"),type,loc,e[3],t,num,0,++serial,type<=4,0.0f);
  }
  if(evt){
   event13(type);
   if(type>=10){U target=send9(win,"firstResponder");if(!target)continue;((void(*)(U,U,U))0x7ff802a28080)(target,sel9(type==10?"keyDown:":"keyUp:"),evt);}
   else if(!textClick32(win,loc,type)&&!click16(win,loc,type))((void(*)(U,U,U))0x7ff802a28080)(app,sel9("sendEvent:"),evt);
   if(type>=10)trace->keys++;else trace->mouse++;
  }
  memset(e,0,28);
 }
}
