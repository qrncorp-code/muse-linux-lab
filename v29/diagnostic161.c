// Isolated probe only. Emit module-relative PCs, no arguments or request data.
typedef unsigned long U;
extern int open(const char *,int,...),sigaction(int,const void*,void*);
extern long write(int,const void*,U);
extern void _exit(int);
typedef struct {const char *path;void *base;const char *symbol;void *addr;} Info;
extern int dladdr(const void*,Info*);
static int fd;
static void frame(U pc){
 Info info={0};char buf[180];unsigned n=0;
 if(!dladdr((void*)pc,&info)||!info.path){write(fd,"unknown\n",8);return;}
 const char *s=info.path;for(const char*t=s;*t;t++)if(*t=='/')s=t+1;
 while(*s&&n<60)buf[n++]=*s++;
 buf[n++]=' ';
 U off=pc-(U)info.base;
 for(int i=7;i>=0;i--)buf[n++]="0123456789abcdef"[(off>>(4*i))&15];
 buf[n++]=' ';
 s=info.symbol;
 while(s&&*s&&n<170)buf[n++]=*s++;
 buf[n++]='\n';write(fd,buf,n);
}
#include "ownership157.h"
static void dump(int sig,void *info,void *uctx){
 write(fd,"signal\n",7);
 U *mc=*(U**)((char*)uctx+48);
 if(mc){
  U *regs=mc+2;
  Info location={0};extern int strcmp(const char*,const char*);
  if(dladdr((void*)regs[16],&location)&&location.symbol&&!strcmp(location.symbol,"objc_msgSend")){
    const char *s=(const char*)regs[5];unsigned n=0;while(n<90&&((s[n]>=65&&s[n]<=90)||(s[n]>=97&&s[n]<=122)||s[n]==95||s[n]==58))n++;
    if(n&&!s[n]){write(fd,s,n);write(fd,"\n",1);}
  }
  frame(regs[16]);match157(regs[4]);U *bp=(U*)regs[6];
  for(int i=0;i<24&&bp&&(U)bp>=regs[7]&&(U)bp-regs[7]<1048576;i++){
   frame(bp[1]);if(bp[0]<=(U)bp)break;bp=(U*)bp[0];
  }
 }
 _exit(128+sig);
}
__attribute__((constructor)) static void init(void){
 fd=open("/tmp/trace156",0x209,0600);write(fd,"init\n",5);
 struct {void (*fn)(int,void*,void*);unsigned mask;int flags;} sa={dump,0,0x40};
 sigaction(11,&sa,0);sigaction(10,&sa,0);
 sigaction(6,&sa,0);sigaction(4,&sa,0);sigaction(5,&sa,0);
 install157();
}
