// Count AppKit delegate invocations without forwarding events a second time.
typedef void (*Event15)(U,U,U);
static Event15 callbacks15[4];
#define DELIVERY15(n) static void deliver##n(U a,U b,U c){trace->sent15[n]++;callbacks15[n](a,b,c);trace->back15[n]++;}
DELIVERY15(0) DELIVERY15(1) DELIVERY15(2) DELIVERY15(3)
static void observeDelegate15(void){
 U cls=((U(*)(const char*))0x7ff802a2ca26)("Endo.AppDelegate");
 if(!cls)return;
 const char*names[]={"applicationWillFinishLaunching:","applicationDidFinishLaunching:","applicationDidBecomeActive:","applicationWillBecomeActive:"};
 Event15 wraps[]={deliver0,deliver1,deliver2,deliver3};
 for(int j=0;j<4;j++){
 U method=((U(*)(U,U))0x7ff802a2ea3b)(cls,sel9(names[j]));
 if(!method)continue;
 callbacks15[j]=((Event15(*)(U,Event15))0x7ff802a35a86)(method,wraps[j]);
 trace->delegate15|=1<<j;
 }
}
