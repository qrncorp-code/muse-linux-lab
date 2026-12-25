#include <linux/futex.h>
#include <errno.h>
static long wait_inner11(int*addr,int val,U ns){
 U start=mono();
 for(;;){
  checkpoint();
  U elapsed=mono()-start;
  if(ns&&elapsed>=ns){errno=ETIMEDOUT;return -1;}
  struct timespec ts={0,(ns&&ns-elapsed<2000000)?ns-elapsed:2000000};
  long result=syscall(SYS_futex,addr,FUTEX_WAIT_PRIVATE,val,&ts,NULL,0);
  if(result>=0||errno!=ETIMEDOUT)return result;
 }
}
static long wait_checkpoint(int*addr,int val,U ns){
 unsigned bit=in_worker?1u<<in_worker:0;
 if(bit&&help&&!(help&bit)){
  help|=bit;long r=wait_inner11(addr,val,ns);help&=~bit;return r;
 }
 return wait_inner11(addr,val,ns);
}
static int locks(greg_t *r){
 int call=r[REG_RAX],op=r[REG_RDI]&255;
 if(call!=0x2000203 && call!=0x2000204 && call!=0x2000220)return 0;
 if(op!=1&&op!=2)return 0;
 int *addr=(int*)r[REG_RSI];int err=0;
 if(call==0x2000204){
  long wake=syscall(SYS_futex,addr,FUTEX_WAKE_PRIVATE,(r[REG_RDI]&0x100)?0x7fffffff:1,NULL,NULL,0);
  if(!wake)err=2;
 }else{
  U ns=r[REG_R10];if(call==0x2000203)ns*=1000;
  if(wait_checkpoint(addr,(int)r[REG_RDX],ns)<0){
   if(errno==ETIMEDOUT)err=60;
   else if(errno!=EAGAIN)err=4;
  }
 }
 if(err && (r[REG_RDI]&0x1000000))err=-err;
 r[REG_RAX]=err;if(err>0)r[REG_EFL]|=1;else r[REG_EFL]&=~1UL;
 return 1;
}
