#include <linux/futex.h>
// Darwin fair-share and first-fit mutex waits.
static int psync(greg_t*r){
 unsigned op=r[REG_RAX]-0x2000000;
 if(op!=301&&op!=302)return 0;
 U key=r[REG_RDI];
 if(!key)return 0;
 // libsystem_pthread 25G429 stores the unlock generation in the
 // upper half of the aligned sequence pair. Fast-path unlocks never
 // enter psynch_mutexdrop, so a shadow generation can become stale.
 unsigned *g=(unsigned*)((key+0x27)&~7UL)+1;
 if(op==302){
 syscall(SYS_futex,g,FUTEX_WAKE_PRIVATE,INT_MAX,NULL,NULL,0);
 }else{
 unsigned ticket=((unsigned)r[REG_RSI]-256)&~255U;
 for(;;){
 unsigned val=__atomic_load_n(g,__ATOMIC_ACQUIRE);
 // First-fit wakes to retry in libpthread when the unlock sequence
 // changes. Only fair-share waiters own an exact ticket.
 int fair=(*(unsigned*)(key+12)&0x1c0)==0x40;
 if(is_main){trace->wait13[0]=*(unsigned*)(key+12);trace->wait13[1]=ticket;trace->wait13[2]=val;trace->wait13[3]=(unsigned)r[REG_RDX];trace->wait13[4]=*(U*)(key+16);trace->wait13[5]++;}
 if(in_worker){U *v=trace->args[in_worker];v[0]=key;v[1]=ticket;v[2]=val;}
 if(fair?((val&~255U)==ticket):(((val^(unsigned)r[REG_RDX])&~255U)!=0))break;
 checkpoint();struct timespec t={0,1000000};syscall(SYS_futex,g,FUTEX_WAIT_PRIVATE,val,&t,NULL,0);
 }
 }
 r[REG_RAX]=0;r[REG_EFL]&=~1;return 1;
}
static int cvsync(greg_t*r){
 unsigned op=r[REG_RAX]-0x2000000;
 if(op<303||op>305)return 0;
 static struct{U key;unsigned seq;} cvs[256];
 U key=r[REG_RDI];if(!key)return 0;
 for(int i=0;i<256;i++){
 U empty=0;
 if(!__atomic_compare_exchange_n(&cvs[i].key,&empty,key,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)&&empty!=key)continue;
 unsigned *g=&cvs[i].seq;
 if(op!=305){
 __atomic_add_fetch(g,1,__ATOMIC_RELEASE);
 syscall(SYS_futex,g,FUTEX_WAKE_PRIVATE,op==303?INT_MAX:1,NULL,NULL,0);
 r[REG_RAX]=0;r[REG_EFL]&=~1;return 1;
 }
 unsigned v=__atomic_load_n(g,__ATOMIC_ACQUIRE);
 if(r[REG_R10]){
 greg_t drop[NGREG]={0};drop[REG_RAX]=0x200012e;drop[REG_RDI]=r[REG_R10];drop[REG_RDX]=(U)r[REG_R8]>>32;psync(drop);
 }
 U *sp=(U*)r[REG_RSP],ns=sp[1]*1000000000UL+(sp[2]&0x3fffffff);
 long result=wait_checkpoint((int*)g,v,ns);
 if(result<0&&errno==ETIMEDOUT){r[REG_RAX]=60;r[REG_EFL]|=1;}else{r[REG_RAX]=256;r[REG_EFL]&=~1;}
 return 1;
 }
 return 0;
}
