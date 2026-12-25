#include "descriptors152.h"
// Back guest random devices exclusively with Linux getrandom. Never persist data.
static int device14(greg_t*r){
 static unsigned dev[DEVCOUNT152];
 U op=r[REG_RAX],a=r[REG_RDI],b=r[REG_RSI],c=r[REG_RDX],res=0;
 int error=0;
 if((op==0x2000005||op==0x200018e)&&a){
 const char*p=(const char*)a;
 unsigned kind=!strcmp(p,"/dev/null")?1:(!strcmp(p,"/dev/urandom")||!strcmp(p,"/dev/random"))?2:0;
 if(!kind)return 0;
 if(kind==2&&(b&3))error=13;
 else{
 take();unsigned i=0;while(i<DEVCOUNT152&&dev[i])i++;
 if(i==DEVCOUNT152)error=24;else{dev[i]=kind|((b&3)<<2);res=DEV152+i;}release();
 }
 }else{
 if(a<DEV152||a>=(DEV152+DEVCOUNT152)||op>>24!=2)return 0;
 unsigned i=a-DEV152;
 take();unsigned kind=dev[i]&3,mode=dev[i]>>2;
 if(!kind){release();return 0;}
 if(op==0x2000006||op==0x200018f)dev[i]=0;
 release();
 switch(op&0xffffff){
 case 6:case 399:break;
 case 3:case 396:
 if(mode==1)error=9;
 else if(kind==2){
 ssize_t got;do{got=getrandom((void*)b,c,0);}while(got<0&&errno==EINTR);
 if(got<0)error=5;else{res=got;__atomic_fetch_add(&trace->random14,1,__ATOMIC_RELAXED);}
 }
 break;
 case 4:case 397:if(mode&&kind==1)res=c;else error=9;break;
 case 92:case 406:if(b==3)res=mode;else if(b!=2)error=45;break;
 case 339:memset((void*)b,0,144);*(short*)(b+4)=kind==1?0020666:0020444;*(int*)(b+112)=4096;break;
 default:return 0;
 }
 }
 r[REG_RAX]=error?error:res;
 if(error)r[REG_EFL]|=1;else r[REG_EFL]&=~1UL;
 return 1;
}
