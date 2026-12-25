#include <stdatomic.h>
#include <setjmp.h>
static _Atomic unsigned pending,ready;
static unsigned requests[64];static _Atomic unsigned request_count;
#include "events.h"
static void drain_requests(void){take();unsigned p=0;if(request_count&&atomic_compare_exchange_strong(&pending,&p,requests[0])){request_count--;memmove(requests,requests+1,request_count*sizeof(unsigned));trace->drained++;}release();}
static _Thread_local unsigned priority;
static _Thread_local unsigned local_bank;
static _Thread_local sigjmp_buf idle;
static _Thread_local unsigned char *stackbase,*self;
static _Thread_local unsigned tid;
static _Atomic unsigned int tsdoff;
static struct sock_fprog *workerfilter;
// Bounded waits keep guest timers and cooperative suspension responsive.
static void rest23(long ns){
 static int wait23;
 struct timespec t={0,ns};
 syscall(SYS_futex,&wait23,FUTEX_WAIT_PRIVATE,0,&t,NULL,0);
}
static int needed10(void){return in_worker==2?help!=0:help>=(1u<<(in_worker-1));}
static void *run_queue(void *unused){
 stackbase=mmap(NULL,0x104000,3,MAP_ANONYMOUS|MAP_PRIVATE,-1,0);
 assert(stackbase!=MAP_FAILED);
 assert(!mprotect(stackbase,4096,0));
 stackbase+=4096;self=stackbase+0x100000;
 tls_init();
 static unsigned char alt[4][131072];
 stack_t ss={.ss_sp=alt[(U)unused-1],.ss_size=sizeof alt[0]};
 assert(!sigaltstack(&ss,NULL));
 in_worker=(U)unused;
 tid=syscall(SYS_gettid);if(in_worker==1)trace->worker_tid=tid;
 ready++;
 while(!tsdoff)__asm__ volatile("pause":::"memory");
 assert(!syscall(SYS_arch_prctl,0x1001,self+tsdoff));
 assert(!prctl(PR_SET_SECCOMP,SECCOMP_MODE_FILTER,workerfilter));
 ready++;volatile unsigned runs=0;
 for(;;){
  if(sigsetjmp(idle,1)&&in_worker==1)pending=0;
  if(in_worker>=2){
    for(;;){
     while((!needed10()||(!queued&&!request_count))&&!(in_worker==2&&request_count)){checkpoint();rest23(800000);}
     if(in_worker==2&&request_count){
      take();
      if(request_count&&(requests[0]&0x08000000u)){
       priority=requests[0];request_count--;memmove(requests,requests+1,request_count*sizeof(unsigned));
       trace->parallel16++;trace->drained++;release();goto got_work;
      }
      release();
     }
     take();prune();if(needed10()&&!queued&&request_count){priority=requests[0];request_count--;memmove(requests,requests+1,request_count*sizeof(unsigned));trace->drained++;release();goto got_work;}if(!needed10()||!queued){release();continue;}
     delivery[0]=tickets[0].event;frame.id=tickets[0].id;
     queued--;memmove(tickets,tickets+1,queued*sizeof(Ticket));release();break;
    }
    priority=frame.id?0x40010800:0x40000800;
  }else{
  while(pending<2){checkpoint();timer_poll();drain_requests();pump_next();pressure_poll();if(pending<2)rest23(250000);}
  priority=pending;}
  got_work:;unsigned qos=(priority>>8)&63;
  unsigned flags=0x244000|(qos?32-__builtin_clz(qos):4);
  if(priority&0x80000000u)flags|=0x10000;
  if(priority&0x08000000u){flags|=0x01000000;__atomic_fetch_add(&trace->coop16,1,__ATOMIC_RELAXED);}
  int event=priority==0x40000800;if(event){flags|=0x80000;if((delivery[0].ident==1&&delivery[0].filter==-10)||delivery[0].filter==-7)flags|=0x100000;}else if(priority==0x40010800){event=1;flags|=0x400000;}
  __atomic_fetch_add(&trace->runs,1,__ATOMIC_RELAXED);if(runs++)flags|=0x20000;
  register U fl __asm__("r8")=flags;
  register U num __asm__("r9")=event;
  __asm__ volatile("mov %%rdi,%%rsp; xor %%ebp,%%ebp; jmp *%%rax"::"D"(self),"S"((U)(0x8203+256*in_worker)),"d"(stackbase),"c"(event?delivery:NULL),"r"(fl),"r"(num),"a"(trace->bsd[1]):"memory");
  __builtin_unreachable();
 }
}
static void setup_pool(struct sock_fprog *f){
 workerfilter=f;
 pthread_t th[4];for(int k=0;k<4;k++)assert(!pthread_create(th+k,NULL,run_queue,(void*)(U)(k+1)));
 while(ready!=4)__asm__ volatile("pause");
}
static int work(greg_t *r){
 int op=r[REG_RDI],ret=0,error=0;
 switch(r[REG_RAX]){
 case 0x2000174:ret=in_worker?(int)tid:((int)local_ids[5]);break;
 case 0x200016e:{
  U *reg=(U*)r[REG_R10];
  if(!reg||r[REG_R8]<40||reg[0]<40||r[REG_RDX]!=8192||r[REG_RSI]!=0x7ff802e8a80c)return 0;
  unsigned off=*(unsigned*)(reg+3);
  if(!off||off>4096)return 0;
  reg[2]=priority=0x800;
  trace->offset=off;
  __atomic_store_n(&tsdoff,off,__ATOMIC_RELEASE);
  while(ready!=8)__asm__ volatile("pause");
  ret=0x400000df;break;
 }
 case 0x2000176:case 0x2000177:
  if(!r[REG_RDX])break;
  if(!r[REG_RSI]||(U)r[REG_RDX]>16){error=22;break;}
  if(r[REG_RDX]>1&&r[REG_RDX]<=16){current_id=r[REG_RAX]==0x2000177?r[REG_RDI]:0;KEvent*ev=(void*)r[REG_RSI];for(int j=0;j<r[REG_RDX];j++){error=post_event(ev+j);if(error){memcpy(trace->vm,ev,72);trace->vm[9]=current_id;trace->vm[10]=j;trace->vm[11]=queued;break;}}break;}if(r[REG_RDX]!=1)return 0;
  if(trace->nev<10){U *row=trace->eventlog+10*trace->nev++;row[0]=r[REG_RDI];memcpy(row+1,(void*)r[REG_RSI],72);}
  current_id=r[REG_RAX]==0x2000177?r[REG_RDI]:0;error=post_event((KEvent*)r[REG_RSI]);if(error)memcpy(trace->vm,(void*)r[REG_RSI],72);break;
 case 0x200016f:trace->opened++;break;
 case 0x20001de:
  trace->ctl[0]=op;trace->ctl[1]=r[REG_RSI];trace->ctl[2]=r[REG_RDX];trace->ctl[3]=r[REG_R10];
  if(op==0x800)ret=1;
  else if(op==0x100 && !(r[REG_R10]&~3UL)){if(r[REG_R10]&1)priority=r[REG_RSI];if(r[REG_R10]&2){unsigned b=r[REG_RDX];if(b==~0u)b=0;int found=!b;for(int k=0;k<16;k++)if(banks[k].port==b&&banks[k].owner==local_ids[5])found=1;if(!found)error=22;else local_bank=b;}}
  else return 0;
  break;
 case 0x2000170:
  trace->last_op=op;
  if(op==0x100 && r[REG_RDX]>0 && trace->nev<10){U *row=trace->eventlog+10*trace->nev++;row[0]=r[REG_RDX];memcpy(row+1,(void*)r[REG_RSI],72);}
  if((op==0x100||op==0x40) && in_worker && (U)r[REG_RDX]<=16 && r[REG_RSI]){KEvent *ev=(KEvent*)r[REG_RSI];current_id=op==0x40?0:frame.id;for(int j=0;j<r[REG_RDX];j++)post_event(ev+j);}
  if((op==4||op==0x40||op==0x100) && in_worker){__atomic_fetch_add(&trace->returns,1,__ATOMIC_RELAXED);siglongjmp(idle,1);}
  if(op==0x20 || op==0x30){
   unsigned p=r[REG_R10];
   take();unsigned n=r[REG_RDX];if(!n||n>64-request_count)error=35;else while(n--)requests[request_count++]=p<2?0x800:p;release();
  }else if(op==0x80){priority=r[REG_R10];}else if(op==0x400 || op==0x10)trace->setup++;
  else if(op==0x200)ret=0;
  else return 0;
  break;
 default:return 0;
 }
 r[REG_RAX]=error?error:ret;
 if(error)r[REG_EFL]|=1;else r[REG_EFL]&=~1UL;
 return 1;
}
static _Atomic int seen;
static void test_callback(unsigned pri){
 if(in_worker && pri)seen++;
}
static void event_cb(KEvent **p,int *n){if(in_worker && *n==1 && (*p)->ident==1234)seen++;*n=0;}
static int selftest(void){
 U cfg[]={2UL<<32,(U)event_cb,0,(U)test_callback,0,0};
 int rc=((int(*)(U*,U))0x7ff802e8b31c)(cfg,sizeof cfg);
 if(rc)return 10;
 for(int i=1;i<=2;i++){
  pending=0x800;
  while(pending)__asm__ volatile("pause");
  if(seen!=i)return 11;
 }
 KEvent e={.ident=1234,.filter=-10,.flags=1,.fflags=0x1000000};
 if(post_event(&e))return 12;
 while(pending)__asm__ volatile("pause");
 if(seen!=3)return 13;
 return 0;
}
