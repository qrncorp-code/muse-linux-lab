// Preserve native results. Compare public gateway certificates independently.
#include <sys/socket.h>
#include "chain154.h"
#include "trust153.h"
#define API152(i,name,slot,addr) \
static U called152_##name(U a,U b,U c,U d,U e,U f){ \
 U local=0; \
 U result=((U(*)(U,U,U,U,U,U))addr)(a,(i==0&&!b)?(U)&local:b,c,d,e,f); \
 int ok=i==0?(result&255)!=0:i<4?(int)result==0:result!=0; \
 if(i==0&&!ok)observeError153(b?*(U*)b:local); \
 if(local)((void(*)(U))0x7ff802ed726d)(local); \
 if(i==4&&ok){gateway154=observePolicy153(a,b)==3?result:0;} \
 if(i==1&&ok)capture154(a,b); \
 trace->tls152[i][ok]++;return result; \
}
#include "tlslots152.h"
#undef API152
static void attach152(void){
 if(!observed143)return;
#define API152(i,name,slot,addr) if(*(U*)slot!=addr)return;
#include "tlslots152.h"
#undef API152
#define API152(i,name,slot,addr) *(U*)slot=(U)called152_##name;
#include "tlslots152.h"
#undef API152
 puts("Native152 TLS-observation=6");fflush(stdout);
}
static void report152(void){
 static unsigned old[6][2];
#define API152(i,name,slot,addr) do{ \
 unsigned a=trace->tls152[i][0],b=trace->tls152[i][1]; \
 if(a!=old[i][0]||b!=old[i][1]){old[i][0]=a;old[i][1]=b; \
 printf("Native152 %s failed=%u ok=%u\n",#name,a,b);fflush(stdout);} \
}while(0);
#include "tlslots152.h"
#undef API152
}
