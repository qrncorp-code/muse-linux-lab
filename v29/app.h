typedef U(*Imp)(U,U,U,U,U,U);
static Imp originals[8];
#define HOOK(i) static U hook##i(U a,U b,U c,U d,U e,U f){__atomic_fetch_add(&trace->hooks[i],1,__ATOMIC_RELAXED);U result=originals[i](a,b,c,d,e,f);__atomic_fetch_add(&trace->done[i],1,__ATOMIC_RELAXED);return result;}
HOOK(0) HOOK(2) HOOK(3) HOOK(4) HOOK(5) HOOK(6) HOOK(7)
static U sel9(const char*s){return ((U(*)(const char*))0x7ff802a2e889)(s);}
static U send9(U obj,const char*s){return ((U(*)(U,U))0x7ff802a28080)(obj,sel9(s));}
#include "lifecycle.h"
#include "delegate15.h"
#include "spotlight.h"
static void reopen14(U a){
 U delegate=send9(a,"delegate");
 U reopen=sel9("applicationShouldHandleReopen:hasVisibleWindows:");
 trace->reopen=delegate?1:0;
 if(delegate&&((unsigned char(*)(U,U,U))0x7ff802a28080)(delegate,sel9("respondsToSelector:"),reopen)){
 trace->reopen=2;
 trace->reopen=3+((unsigned char(*)(U,U,U,U))0x7ff802a28080)(delegate,reopen,a,0);
 }
 trace->after=send9(send9(a,"windows"),"count");
}
#include "capture.h"
static U hook1(U a,U b,U c,U d,U e,U f){
 trace->hooks[1]++;
 index13();
 observeDelegate15();
 observe13();
 U result=originals[1](a,b,c,d,e,f);
 trace->done[1]++;
 post13(4,a);
 post13(0,a);
 trace->nwin=send9(send9(a,"windows"),"count");
 late_frame(a);
 return result;
}
static void probe_app(void){
 focusHooks11();
 Imp callbacks[]={hook0,hook1,hook2,hook3,hook4,hook5,hook6,hook7};
 const char*names[]={"run","finishLaunching","sendEvent:","activateIgnoringOtherApps:","orderWindow:relativeTo:","makeKeyAndOrderFront:","setContentView:","setIsVisible:"};
 for(int i=0;i<8;i++){
 U cls=((U(*)(const char*))0x7ff802a2ca26)(i<4?"NSApplication":"NSWindow");
 U sel=((U(*)(const char*))0x7ff802a2e889)(names[i]);
 U method=((U(*)(U,U))0x7ff802a2ea3b)(cls,sel);
 if(method)originals[i]=((Imp(*)(U,Imp))0x7ff802a35a86)(method,callbacks[i]);
 if(originals[i])trace->installed|=1<<i;
 }
}
