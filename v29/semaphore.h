#include <linux/futex.h>
static _Atomic int sems[PORTS20];
static unsigned is_sem[PORTS20];
static int sem_msg(unsigned*m,U size){
 if(size==40&&m[5]==3418&&!m[2]&&port_count<PORTS20&&m[9]<=0x7fffffff){
 unsigned i=reserve_port();if(i>=PORTS20)return 0;unsigned p=(i+1)*256+3;
 ports[i]=p;refs[i]=1;is_sem[i]=1;sems[i]=m[9];
 unsigned reply[]={0x80001200,40,0,m[3],0,3518,1,p,0,0x110000};
 memcpy(m,reply,40);trace->nsem++;return 1;
 }
 if(size==40&&m[5]==3419&&!m[2]){
 for(unsigned i=0;i<port_count;i++)if(is_sem[i]&&ports[i]==m[7]){
 is_sem[i]=0;ports[i]=0;unsigned reply[]={0x1200,36,0,m[3],0,3519,0,1,0};
 memcpy(m,reply,36);return 1;}}
 return 0;
}
static int sem_call(greg_t*r){
 unsigned op=r[REG_RAX]-0x1000000;
 if(op!=33&&op!=36&&op!=38)return 0;
 for(unsigned i=0;i<port_count;i++)if(is_sem[i]&&ports[i]==r[REG_RDI]){
 if(op==33){sems[i]++;syscall(SYS_futex,sems+i,FUTEX_WAKE_PRIVATE,1,NULL,NULL,0);r[REG_RAX]=0;return 1;}
 U end=op==38?mono()+1000000000UL*r[REG_RSI]+r[REG_RDX]:~0UL;
 for(;;){
 int v=sems[i];if(v>0){if(__atomic_compare_exchange_n((int*)&sems[i],&v,v-1,0,__ATOMIC_ACQUIRE,__ATOMIC_RELAXED)){r[REG_RAX]=0;return 1;}continue;}
 U now=mono();if(now>=end){r[REG_RAX]=49;return 1;}
 U ns=end-now;struct timespec t={ns/1000000000,ns%1000000000};
 syscall(SYS_futex,sems+i,FUTEX_WAIT_PRIVATE,0,op==38?&t:NULL,NULL,0);
 }}
 return 0;
}
