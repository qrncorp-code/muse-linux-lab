// Process-private generic-password records for the temporary guest profile.
// Optional private local persistence via a dedicated encrypted store.
static U records15[32];
static atomic_flag keylock15=ATOMIC_FLAG_INIT;
static U get15(U obj,U key){
 return ((Imp)0x7ff802a28080)(obj,sel9("objectForKey:"),*(U*)key,0,0,0);
}
static int generic15(U q){return get15(q,0x7ff8406334d0)==*(U*)0x7ff8406334e0;}
static int flag15(U q,U key){return !!(send9(get15(q,key),"boolValue")&1);}
static int supported15(U q){
 return !get15(q,0x7ff8406325b8)&&(!get15(q,0x7ff840632680)||get15(q,0x7ff840632680)==*(U*)0x7ff8406270d0||!flag15(q,0x7ff840632680))&&!get15(q,0x7ff840633630)&&!get15(q,0x7ff840633650);
}
static int same15(U a,U b){
 return a==b||(((Imp)0x7ff802a28080)(a,sel9("isEqual:"),b,0,0,0)&1);
}
#include "store24.h"
#include "update34.h"
static int store21(int op,U q,U arg){
 const U service=0x7ff840634128,account=0x7ff840634140,data=0x7ff840634120;
 int all=get15(q,0x7ff840632e38)==*(U*)0x7ff840632e48;
 U key=get15(q,account);
 if(!supported15(q)||!get15(q,service)||(op>1&&!key)||(op&&all))return -25291;
 if(op==1&&(flag15(q,0x7ff840632658)||flag15(q,0x7ff8406326c0)))return -25291;
 // Default account for adds only. A missing account in searches is a wildcard.
 if(op==1&&!key)key=send9(((U(*)(const char*))0x7ff802a2ca26)("NSString"),"string");
 if(op==1&&!key)return -108;
 U list=all&&arg?send9(((U(*)(const char*))0x7ff802a2ca26)("NSMutableArray"),"new"):0;
 int rc=-25300,freeSlot=-1;
 while(atomic_flag_test_and_set(&keylock15))__asm__ volatile("pause");
 for(int i=0;i<32;i++){
 U obj=records15[i];
 if(!obj){freeSlot=i;continue;}
 if(!same15(get15(q,0x7ff8406325c0),get15(obj,0x7ff8406325c0))||!same15(get15(q,service),get15(obj,service))||(key&&!same15(key,get15(obj,account))))continue;
 rc=0;
 if(!op){
 int attrs=flag15(q,0x7ff8406326c0),want=flag15(q,0x7ff840632658);
 if(!arg||(!attrs&&!want))break;
 U answer;
 if(!attrs){U value=get15(obj,data);if(!value)value=send9(((U(*)(const char*))0x7ff802a2ca26)("NSData"),"data");answer=send9(value,"copy");}
 else{
 U out=send9(obj,"mutableCopy");
 if(!want)((Imp)0x7ff802a28080)(out,sel9("removeObjectForKey:"),*(U*)data,0,0,0);
 answer=out;
 }
 if(!answer){rc=-108;break;}
 if(list){
 ((Imp)0x7ff802a28080)(list,sel9("addObject:"),answer,0,0,0);
 send9(answer,"release");continue;
 }
 *(U*)arg=answer;
 }else if(op==1)rc=-25299;
 else if(op==2)rc=merge34(obj,arg);
 else{records15[i]=0;send9(obj,"release");}
 break;
 }
 if(op==1&&rc==-25300){
 if(freeSlot>=0&&(records15[freeSlot]=send9(q,"mutableCopy"))){
 if(!get15(q,account))((Imp)0x7ff802a28080)(records15[freeSlot],sel9("setObject:forKey:"),key,*(U*)account,0,0);
 rc=0;
 }else rc=-108;
 }
 atomic_flag_clear(&keylock15);
 if(list){if(!rc&&send9(list,"count"))*(U*)arg=list;else send9(list,"release");}
 return rc;
}
static int profile15(int op,U q,U arg){
 static atomic_flag transaction=ATOMIC_FLAG_INIT;
 while(atomic_flag_test_and_set(&transaction))rest23(500000);
 if(trace->enabled24&&!loaded24)loaded24=load24()?1:-1;
 int rc=loaded24<0?-25291:store21(op,q,arg);
 if(trace->enabled24&&op&&rc==0&&!save24()){loaded24=-1;rc=-25291;}
 if(loaded24<0)trace->failed24++;
 atomic_flag_clear(&transaction);
 if(op||rc!=-25300||get15(q,0x7ff8406325c0)){
 unsigned slot=__atomic_fetch_add(&trace->nok21,1,__ATOMIC_RELAXED);
 if(slot<128){
 U checks[]={0x7ff840634128,0x7ff840634140,0x7ff840634120,0x7ff8406325b8,0x7ff840632680,0x7ff8406325c0,0x7ff840633630,0x7ff840633650,0x7ff840632658,0x7ff8406326c0};
 unsigned flags=flag15(q,0x7ff840632680)?1024:0;
 for(int i=0;i<10;i++)if(get15(q,checks[i]))flags|=1u<<i;
 trace->diag21[slot]=(typeof(trace->diag21[0])){op,trace->frames,rc,flags};
 }
 }
 return rc;
}
static int item15(U q,U result){
 __atomic_fetch_add(&trace->item15,1,__ATOMIC_RELAXED);
 int rc=generic15(q)?profile15(0,q,result):((int(*)(U,U))0x7ff8064cd38a)(q,result);
 if(rc==-25300)__atomic_fetch_add(&trace->empty15,1,__ATOMIC_RELAXED);
 if(rc==-25291){
 U checks[]={0x7ff840634128,0x7ff840634140,0x7ff840634120,0x7ff8406325b8,0x7ff840632680,0x7ff8406325c0,0x7ff840633630,0x7ff840633650,0x7ff8406326e0,0x7ff840633638};
 for(int k=0;k<10;k++)if(get15(q,checks[k]))trace->keys15|=1<<k;
 }
 trace->rc15=rc;
 __atomic_fetch_add(&trace->got15,1,__ATOMIC_RELAXED);
 return rc;
}
static int add15(U a,U b){
 if(!generic15(a))return ((int(*)(U,U))0x7ff8064cf711)(a,b);
 int rc=profile15(1,a,b);if(!rc)trace->write15++;return rc;
}
static int update15(U a,U b){return generic15(a)?profile15(2,a,b):((int(*)(U,U))0x7ff8064d005b)(a,b);}
static int delete15(U a){return generic15(a)?profile15(3,a,0):((int(*)(U))0x7ff8064d17fd)(a);}
