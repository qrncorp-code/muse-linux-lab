#include "audio13.h"
// The guest desktop contains only Muse. Never sample input from other clients.
static _Atomic U last13[33],initial13;
static void event13(unsigned kind){
 U now=mono();
 last13[32]=now;
 if(kind<32)last13[kind]=now;
}
static double elapsed13(int source,unsigned kind){
 trace->elapsed13++;
 U stamp=last13[kind<32?kind:32];
 if(!stamp)stamp=initial13;
 U now=mono();
 return now>stamp?(double)(now-stamp)*1e-9:0;
}
static void idle13(void){
 initial13=mono();
 for(U p=0x10494d000;p<0x104baa000;p+=8)
 if(*(U*)p==0x7ff805a82330)*(U*)p=(U)audioSize13;else if(*(U*)p==0x7ff805a7b73f)*(U*)p=(U)devices13;else if(*(U*)p==0x7ff8092b3fe8){*(U*)p=(U)elapsed13;trace->idleSlots13++;}
}
