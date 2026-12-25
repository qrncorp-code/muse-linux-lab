#include "descriptors152.h"
// poll only virtual descriptors, never expose inherited host files.
static int pollfd14(greg_t*r){
 if(r[REG_RAX]!=0x20000e6&&r[REG_RAX]!=0x20001a1)return 0;
 struct pollfd*f=(void*)r[REG_RDI];
 U n=r[REG_RSI];int timeout=(int)r[REG_RDX];
 if(n>1024||(!f&&n)){r[REG_RAX]=22;r[REG_EFL]|=1;return 1;}
 U end=timeout<0?~0UL:mono()+(U)timeout*1000000;
 unsigned count=0;
 __atomic_fetch_add(&trace->poll14,1,__ATOMIC_RELAXED);
 for(;;){
 int before=sequence14;
 take();
 for(unsigned i=0;i<n;i++){
 int fd=f[i].fd;short ready=0;
 if(fd<0){f[i].revents=0;continue;}
 if(fd>=384&&fd<448){
 Pipe14*p=pipes14+(fd-384)/2;
 if(!(p->open&(1<<(fd&1))))ready=POLLNVAL;
 else if(fd&1){
 if(!(p->open&1))ready=POLLERR;
 else if(p->n<sizeof p->data)ready=f[i].events&(POLLOUT|0x100);
 }else{
 if(p->n)ready=f[i].events&(POLLIN|0x40);
 if(!(p->open&2))ready|=POLLHUP;
 }
 }else if(fd>=TCP152&&fd<TCPEND152)ready=ready151(fd,f[i].events);
 else ready=POLLNVAL;
 f[i].revents=ready;count+=!!ready;
 }
 release();
 U now=mono();if(count||now>=end)break;
 U ns=end-now;if(ns>50000000)ns=50000000;
 struct timespec ts={0,ns};
 syscall(SYS_futex,&sequence14,FUTEX_WAIT_PRIVATE,before,&ts,NULL,0);
 checkpoint();
 }
 r[REG_RAX]=count;r[REG_EFL]&=~1UL;return 1;
}
