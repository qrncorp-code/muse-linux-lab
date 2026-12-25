#include "queue13.h"
// All timers run through Darwin libdispatch and the guest kqueue.
typedef void (*Task10)(U);
static void after10(U t,U q,U a,Task10 f){
 ((void(*)(U,U,U,Task10))0x7ff802ce8f70)(t,q,a,f);
}
static void install_delays(void){
 for(int group=0;group<2;group++){
 U end=group?0x104baa000:0x7ff840080000;
 for(U p=group?0x10494d000:0x7ff840000000;p<end;p+=8){
 U old=*(U*)p;
 if(old==0x7ff802cd9e6e||old==0x7ff802cd9cf0||old==0x7ff802cdf89c){U fn=old==0x7ff802cd9e6e?(U)async13:old==0x7ff802cd9cf0?(U)function13:(U)swift13;if(group)*(U*)p=fn;else bind_local(p,old,fn);}
 }
 }
}
