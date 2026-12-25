// Observe the pinned application's imports without changing return values.
// Every imported function below has only integer/pointer arguments.
static struct stats143 {unsigned calls[12],yes[5];} *observed143;
#define API143(idx,name,slot,addr) \
static U seen143_##name(U a,U b,U c,U d,U e,U f){ \
 __atomic_fetch_add(&observed143->calls[idx],1,__ATOMIC_RELAXED); \
 U result=((U(*)(U,U,U,U,U,U))addr)(a,b,c,d,e,f); \
 if((idx)<5 && (result&255))__atomic_fetch_add(&observed143->yes[idx],1,__ATOMIC_RELAXED); \
 return result; \
}
#include "slots143.h"
#undef API143
static void attach143(void){
 if(!observed143)return;
#define API143(idx,name,slot,addr) if(*(U*)slot!=addr)return;
#include "slots143.h"
#undef API143
#define API143(idx,name,slot,addr) *(U*)slot=(U)seen143_##name;
#include "slots143.h"
#undef API143
 puts("Native143 imports=12");fflush(stdout);
}
static void report143(void){
 static struct stats143 prev;
 if(!observed143)return;
#define API143(idx,name,slot,addr) do{ \
 unsigned count=__atomic_load_n(&observed143->calls[idx],__ATOMIC_RELAXED); \
 unsigned yes=(idx)<5?__atomic_load_n(&observed143->yes[idx],__ATOMIC_RELAXED):0; \
 if(count!=prev.calls[idx]||((idx)<5&&yes!=prev.yes[idx])){ \
  printf("Native143 %s count=%u",#name,count); \
  if((idx)<5){printf(" true=%u",yes);prev.yes[idx]=yes;} \
  putchar(10);fflush(stdout);prev.calls[idx]=count; \
 } \
}while(0);
#include "slots143.h"
#undef API143
}
