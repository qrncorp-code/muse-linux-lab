#define PORTS20 8192
#include <stdatomic.h>
static U physical_memory;static unsigned cores;
static _Thread_local int in_worker;static _Atomic unsigned help;
static int priority_info[8];
#include "lookup.h"
static int bootstrap_refs;
static unsigned ports[PORTS20];
static _Atomic unsigned port_count;
static unsigned reserve_port(void){
 unsigned old=port_count;
 while(old<PORTS20){
  unsigned idx=old==120?168:old;
  if(atomic_compare_exchange_weak(&port_count,&old,idx+1))return idx;
 }
 return PORTS20;
}
static int refs[PORTS20];
static unsigned calendar14[4];
static unsigned send_possible14[PORTS20];
static unsigned dead_watch[PORTS20],dead_pending[PORTS20];
static unsigned nosenders[PORTS20],nosenders_pending[PORTS20];
struct LocalBank { unsigned port,owner; U created,closed; };
static struct LocalBank banks[16];
static int deliver_local(unsigned*,U);
static struct mailbox{_Atomic unsigned len; unsigned data[32768];} mailboxes[PORTS20];
#include "semaphore.h"
#include "pause.h"
#include "recycle114.h"
#include "reply33.h"
#include "portset.h"
#include "wake.h"
static int mach(greg_t *r){
 if(r[REG_RAX]==0x100002f&&retry155(r))return 1;
 if(r[REG_RAX]==0x100001b){unsigned p;__asm__ volatile("movl %%gs:24,%0":"=r"(p));r[REG_RAX]=p;return 1;}
 if(r[REG_RAX]==0x1000012&&(r[REG_RSI]==(((U)local_ids[5]<<2)|3)||((r[REG_RSI]&255)==3&&r[REG_RSI]>=0x8303&&r[REG_RSI]<=0x9f03))){r[REG_RAX]=0;return 1;}

 if(r[REG_RAX]==0x100002f||r[REG_RAX]==0x1000019||r[REG_RAX]==0x1000013){U*l=trace->log[__atomic_fetch_add(&trace->nm,1,__ATOMIC_RELAXED)%128];l[0]=r[REG_RAX];l[1]=r[REG_RSI];l[2]=r[REG_RDX];l[3]=r[REG_R10];l[4]=r[REG_R8];l[5]=r[REG_R9];}
 if(sem_call(r))return 1;
 if(portset(r))return 1;
 if(r[REG_RAX]==0x1000015 && !r[REG_RDI] && r[REG_RSI]==r[REG_RDX] && r[REG_R10]==20){for(unsigned i=0;i<port_count;i++)if(ports[i]&&ports[i]==r[REG_RSI]&&!sets[i]){r[REG_RAX]=refs[i]?13:0;refs[i]=1;return 1;}}
 if(r[REG_RAX]==0x100002b && !r[REG_RDI] && r[REG_RSI]>0 && r[REG_RSI]<=65536){static U activity=1;*(U*)r[REG_RDX]=((U)local_ids[5]<<32)+__atomic_fetch_add(&activity,r[REG_RSI],__ATOMIC_RELAXED);r[REG_RAX]=0;return 1;}
 if(r[REG_RAX]==0x1000012 && r[REG_RSI]>=0x103 && ((U)r[REG_RSI]>>8)<=port_count && ports[((U)r[REG_RSI]>>8)-1]!=r[REG_RSI]){r[REG_RAX]=15;return 1;}
 if(r[REG_RAX]==0x1000012 && !r[REG_RSI]){r[REG_RAX]=15;return 1;}
 if(r[REG_RAX]==0x100002f&&runloop_receive(r))return 1;
 if(r[REG_RAX]==0x100002f&&dispatch_wake(r))return 1;
 if(r[REG_RAX]==0x100002f && (r[REG_RSI]&3)==2 && ((U)r[REG_R9]>>32)>=0x103 && ((U)r[REG_R9]>>40)<=port_count && (r[REG_RSI]&0x200)){unsigned dst=(U)r[REG_R9]>>32;
  if(in_worker){help|=1u<<in_worker;}U deadline=mono()+6000000000UL;struct mailbox *box=mailboxes+(dst>>8)-1;for(;;){if(__atomic_load_n(&ports[(dst>>8)-1],__ATOMIC_ACQUIRE)!=dst){if(in_worker||is_main)help&=~(1u<<in_worker);r[REG_RAX]=0x10004009;return 1;}if(box->len>=24)break;checkpoint();if(mono()>deadline){help&=~(1u<<in_worker);trace->timeouts++;return 0;}if(is_main&&mono()+5800000000UL>=deadline)help|=1u<<in_worker;__asm__ volatile("pause");}
  if(in_worker||is_main){help&=~(1u<<in_worker);}U cap=*(unsigned*)((U)r[REG_RSP]+8);if(cap<box->len){r[REG_RAX]=0x10004004;return 1;}
  memcpy((void*)r[REG_RDI],box->data,box->len);box->len=0;r[REG_RAX]=0;return 1;}
 if(r[REG_RAX]==0x100004d&&r[REG_RDX]==66){for(unsigned i=0;i<port_count;i++)if(ports[i]==r[REG_RSI]){unsigned *old=((unsigned**)r[REG_RSP])[1];*old=__atomic_exchange_n(send_possible14+i,(unsigned)r[REG_R8],__ATOMIC_RELAXED);r[REG_RAX]=0;return 1;}r[REG_RAX]=15;return 1;}
 if(r[REG_RAX]==0x100004d && r[REG_RDX]==70){for(unsigned i=0;i<port_count;i++)if(ports[i]==r[REG_RSI]){unsigned *old=((unsigned**)r[REG_RSP])[1];*old=nosenders[i];nosenders[i]=r[REG_R8];r[REG_RAX]=0;return 1;}}
 if(r[REG_RAX]==0x1000046){
  unsigned *recipe=(unsigned*)r[REG_RSI];r[REG_RAX]=46;
  if(r[REG_RDI]==0x8203 && r[REG_RDX]==16 && recipe[0]==3 && recipe[1]==610 && !recipe[2] && !recipe[3] && port_count<PORTS20){
   for(unsigned i=0;i<16;i++)if(!banks[i].port){
    unsigned slot=reserve_port();if(slot>=PORTS20)break;unsigned p=256*(slot+1)+3;banks[i]=(struct LocalBank){p,local_ids[5],__builtin_ia32_rdtsc(),0};
    refs[slot]=1;ports[slot]=p;*(unsigned*)r[REG_R10]=p;trace->banks++;r[REG_RAX]=0;break;
   }
  }return 1;
 }
 if(r[REG_RAX]==0x100004d && r[REG_RDX]==69){for(unsigned i=0;i<port_count;i++)if(ports[i]==r[REG_RSI]){unsigned *old=((unsigned**)r[REG_RSP])[1];*old=dead_watch[i];dead_watch[i]=r[REG_R8];r[REG_RAX]=0;return 1;}}
 if((r[REG_RAX]==0x1000013||r[REG_RAX]==0x1000012||r[REG_RAX]==0x1000019) && r[REG_RSI])for(unsigned i=0;i<port_count;i++)if(ports[i]==r[REG_RSI]){
  if(r[REG_RAX]==0x1000019 || (r[REG_RAX]==0x1000013 && r[REG_RDX]==1 && (int)r[REG_R10]==-1)){if(guarded[i]&&(r[REG_RAX]!=0x1000019||guards[i]!=r[REG_R10])){r[REG_RAX]=4;return 1;}unsigned old=r[REG_RSI];
   if(!__atomic_compare_exchange_n(&ports[i],&old,0,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED)){r[REG_RAX]=15;return 1;}
   send_possible14[i]=0;guarded[i]=0;guards[i]=0;qlimit[i]=0;
   memset(member[i],0,PORTS20);wake[i]=0;if(dead_watch[i])dead_pending[i]=old;refs[i]=0;
   if(!sets[i]&&!timer[i]&&!is_sem[i]&&!dead_watch[i]&&!dead_pending[i]&&!nosenders[i]&&!nosenders_pending[i]&&!mailboxes[i].len&&!due[i])retire114(i,old);
   r[REG_RAX]=0;return 1;}
  if(r[REG_RAX]==0x1000013 && r[REG_RDX])return 0;
  int delta=r[REG_RAX]==0x1000012?-1:(int)r[REG_R10];
  if(delta < -refs[i]||delta>65535-refs[i]){r[REG_RAX]=19;return 1;}refs[i]+=delta;if(!refs[i]&&nosenders[i])nosenders_pending[i]=1;if(!refs[i])for(unsigned j=0;j<16;j++)if(banks[j].port==ports[i]){banks[j].closed=__builtin_ia32_rdtsc();banks[j].port=0;ports[i]=0;break;}r[REG_RAX]=0;return 1;}
 if(r[REG_RAX]==0x1000013&&!r[REG_RDI]&&r[REG_RDX]==1&&(int)r[REG_R10]==-1){r[REG_RAX]=15;return 1;}
 if(r[REG_RAX]==0x100001d){r[REG_RAX]=0x8203;return 1;}
 if(r[REG_RAX]==0x1000012 && r[REG_RSI]==0x8203){r[REG_RAX]=0;return 1;}
 if(r[REG_RAX]==0x1000012 && r[REG_RSI]==0x8103 && bootstrap_refs){bootstrap_refs--;r[REG_RAX]=0;return 1;}
 if(r[REG_RAX]==0x1000032){r[REG_RAX]=special33(in_worker);return 1;}
 if(r[REG_RAX]==0x1000013 && r[REG_RSI]==0x8103 && !r[REG_RDX]){int delta=r[REG_R10];if(delta < -bootstrap_refs||delta>65535-bootstrap_refs)return 0;bootstrap_refs+=delta;r[REG_RAX]=0;return 1;}
 if(r[REG_RAX]==0x100002f){unsigned *m=(unsigned*)r[REG_RDI];U size=(U)r[REG_RDX]>>32;if(r[REG_RSI]&0x100000000UL){U *v=(U*)m;m=(unsigned*)v[0];size=((unsigned*)v)[4];}if(size)memset(trace->messages,0,sizeof trace->messages);memcpy(trace->messages,m,size>512?512:size);
 if((r[REG_RSI]&1)&&size>=24&&size<=4096&&m[2]==0x8103){
  trace->xpc154[0]++;
  if(memmem(m,size,"com.apple.trustd",sizeof("com.apple.trustd")))trace->xpc154[1]++;
  if(memmem(m,size,"com.apple.trustd.agent",sizeof("com.apple.trustd.agent")))trace->xpc154[2]++;
 }
 if((r[REG_RSI]&3)==1 && size>=24 && size<=4096 && deliver_local(m,size)){r[REG_RAX]=0;return 1;}
 unsigned reply_port=m[2],iport=reply_port>>8;
 if(size>=24 && size<sizeof(mailboxes[0].data)-64 && iport && iport<=port_count && ports[iport-1]==reply_port && mailboxes[iport-1].len==1){
 unsigned*reply_data=mailboxes[iport-1].data;memcpy(reply_data,m,size);reply_data[0]=(m[0]&0x80000000)|0x1200;reply_data[2]=0;reply_data[3]=reply_port;unsigned *tr=reply_data+size/4;memset(tr,0,52);tr[1]=52;memcpy(tr+5,local_ids,32);mailboxes[iport-1].len=size+52;r[REG_RAX]=0;return 1;}
 if(size==48&&m[5]==0xc92&&!m[2]&&m[9]==1&&m[10]==1){unsigned a[]={0x1200,36,0,m[3],0,0xcf6,0,1,15};for(unsigned i=0;i<port_count;i++)if(m[8]&&ports[i]==m[8]&&!sets[i]){if(!m[11]||m[11]>1024)a[8]=4;else{qlimit[i]=m[11];a[8]=0;}break;}memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if(size==56&&m[5]==0x12c7&&!m[2]){U v[3];memcpy(v,m+8,24);U src=v[0]-(U)pages,len=v[1],dst=v[2]-(U)pages;unsigned a[]={0x1200,36,0,m[3],0,0x132b,0,1,1};if(src<=cursor&&dst<=cursor&&len<=cursor-src&&len<=cursor-dst){memmove(pages+dst,pages+src,len);a[8]=0;trace->copies++;}memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if(suspension(m,size)){r[REG_RAX]=0;return 1;}
 if(sem_msg(m,size)){r[REG_RAX]=0;return 1;}
 if(large_map(m,size)){r[REG_RAX]=0;return 1;}
 if(m[5]==0x12cb&&size==100){memcpy(trace->vm,m+1,96);if(!m[2]&&!m[7]&&((m[12]==0x43359000&&m[13]==0x7ff9)||(m[12]==0x43a07000&&m[13]==0x7ff8))&&m[14]==0x4000&&!m[15]&&m[18]==0x4080&&m[22]==3&&m[23]==3){memset((void*)(((U)m[13]<<32)|m[12]),0,16384);unsigned a[]={0x1200,44,0,m[3],0,0x132f,0,1,0,m[12],m[13]};memcpy(m,a,44);trace->jsc++;r[REG_RAX]=0;return 1;}}
 if(trmap(m,size)){r[REG_RAX]=0;return 1;}
 if(m[5]==0x12cd&&size==92)memcpy(trace->vm,m,92);
 if(lookup(r))return 1;
 if(m[5]==217&&size==52&&m[2]==0x8203&&m[6]==1){unsigned a[]={0x1200,36,0,m[3],0,317,0,1,46};if(m[12]<4&&m[7]){calendar14[m[12]]=m[7];a[8]=0;}memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if(m[5]==200&&size==40&&m[2]==0x8203&&m[8]==1&&m[9]==12){unsigned a[]={0x1200,88,0,m[3],0,300,0,1,0,12,cores,cores,physical_memory>0xffffffff?0xffffffff:physical_memory,0x1000007,3,0,cores,cores,cores,cores,physical_memory,physical_memory>>32};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if((U)r[REG_R8]>>32==0xc9c && size==36 && !m[2]){unsigned a[]={0x1200,44,0,m[3],0,0xd00,0,1,15,0,0};for(unsigned i=0;i<port_count;i++)if(ports[i]&&ports[i]==m[8]){a[8]=0;memcpy(a+9,guards+i,8);break;}if(a[8])a[1]=36;memcpy(m,a,a[1]);r[REG_RAX]=0;return 1;}
 if((U)r[REG_R8]>>32==200 && size==40 && m[2]==0x8203 && m[8]==12 && m[9]==2){unsigned a[]={0x1200,48,0,m[3],0,300,0,1,0,2,0x1000007,3};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if((U)r[REG_R8]>>32==3420 && size==48 && !m[2]){unsigned a[]={0x1200,36,0,m[3],0,3520,0,1,46};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if(!(unsigned)r[REG_R10] && m[5]>=0x7000 && (m[5]<0x8000||m[5]==0x80ff) && size>=24){trace->ws++;r[REG_RAX]=0x10000003;return 1;}
 if(!(unsigned)r[REG_R10] && (r[REG_RSI]&1) && (U)r[REG_R8]>>32>=2800 && (U)r[REG_R8]>>32<3000){r[REG_RAX]=0x10000003;return 1;}
 if((U)r[REG_R8]>>32==0xb3d && size==24){r[REG_RAX]=0x10000003;return 1;}
 if((U)r[REG_R8]>>32==205 && size==24 && m[2]==0x8203){unsigned a[]={0x1200,36,0,m[3],0,305,0,1,46};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if((U)r[REG_R8]>>32==412 && size==40 && m[2]==0x8203){unsigned a[]={0x1200,36,0,m[3],0,512,0,1,8};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if((U)r[REG_R8]>>32==200 && size==40 && m[2]==0x8203 && m[8]==5 && m[9]==8){unsigned a[18]={0x1200,72,0,m[3],0,300,0,1,0,8};memcpy(a+10,priority_info,32);memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if(m[5]==3605&&size==24&&m[2]>=0x8803&&m[2]<=0x9f03){unsigned a[]={0x1200,36,0,m[3],0,3705,0,1,46};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if(m[5]==3612&&size==40&&m[2]){trace->threadFlavor=m[8];unsigned a[]={0x1200,36,0,m[3],0,3712,0,1,4};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if(m[5]==3405&&size==40&&!m[2]&&m[8]!=17&&m[8]!=15){trace->unknownTask=m[8];unsigned a[]={0x1200,36,0,m[3],0,3505,0,1,4};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if(m[5]==3405&&size==40&&!m[2]&&m[8]==17&&m[9]==5){U ptr=(U)&infos;unsigned a[]={0x1200,60,0,m[3],0,3505,0,1,0,5,ptr,ptr>>32,sizeof infos,0,1};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if((U)r[REG_R8]>>32==3405 && size==40 && !m[2] && m[8]==15 && m[9]==8){unsigned a[18]={0x1200,72,0,m[3],0,3505,0,1,0,8};memcpy(a+10,local_ids,sizeof local_ids);memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}
 if((U)r[REG_R8]>>32==3409 && size==36 && m[8]==4 && port_count){if(request155(66)!=66)return 0;bootstrap_refs++;unsigned a[]={0x80001200,40,0,ports[0],0,3509,1,0x8103,0,0x110000};memcpy(m,a,sizeof a);r[REG_RAX]=0;return 1;}}
 if(r[REG_RAX]==0x100002f && (r[REG_RSI]&0x103)==0x102){unsigned p=(U)r[REG_R9]>>32;r[REG_RAX]=0x10004002;for(unsigned i=0;i<port_count;i++)if(ports[i]==p)r[REG_RAX]=0x10004003;return 1;}
 if(r[REG_RAX]==0x1000059){unsigned *tb=(unsigned*)r[REG_RDI];tb[0]=tb[1]=1;r[REG_RAX]=0;return 1;}
 if(r[REG_RAX]==0x1000018 && !r[REG_RDI]){
  unsigned name,slot=ordinary114(&name);if(slot>=PORTS20)return 0;
  refs[slot]=!!(*(unsigned*)r[REG_RSI]&16);
  __atomic_store_n(&ports[slot],name,__ATOMIC_RELEASE);
  *(unsigned *)r[REG_R10]=name;
  r[REG_RAX]=0;return 1;
 }
 if(r[REG_RAX]==0x100002f && ((U)r[REG_R8]>>32==8000||(U)r[REG_R8]>>32==8001) && port_count && !(unsigned)r[REG_R10]){
  unsigned *m=(unsigned*)r[REG_RDI];
  unsigned reply[9]={0x1200,36,0,(U)r[REG_R10]>>32,0,100+((U)r[REG_R8]>>32),0,1,(unsigned)-303};
  memcpy(m,reply,sizeof reply);r[REG_RAX]=0;return 1;
 }
 return 0;
}
