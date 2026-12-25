#include "descriptors152.h"
// Virtual Darwin descriptors 480..487. A slot is never reused after a lost reply.
struct channel151 {_Atomic unsigned state;unsigned op,n,arg,error,result;_Atomic unsigned ready;unsigned reserved[9];unsigned char buf[65536];};
_Static_assert(sizeof(struct channel151)==65600,"channel ABI");
static struct channel151 *tcp151;
static struct sock151 {_Atomic unsigned used,lock;unsigned flags,clo,family;} socks151[8];
static void setup151(void){
 const char *s=getenv("TCP151");if(!s)return;
 void*p=mmap(NULL,8*sizeof *tcp151,3,MAP_SHARED,atoi(s),0);
 if(p!=MAP_FAILED)tcp151=p;
}
static short ready151(int fd,short events){
 int i=fd-TCP152;
 if(!tcp151||socks151[i].used!=1)return POLLNVAL;
 unsigned r=tcp151[i].ready;
 return (r&8)|((r&1)?events&(1|64):0)|((r&4)?events&(4|256):0);
}
static int call151(int i,unsigned op,unsigned n,unsigned arg,void*data,U*result){
 struct channel151 *p=tcp151+i;
 if(p->state||n>65536)return 5;
 p->op=op;p->n=n;p->arg=arg;
 if((op==4||op==98)&&n)memcpy(p->buf,data,n);
 U end=mono()+1500000000UL;
 p->state=1;
 while(p->state!=2){
  if(mono()>end){socks151[i].used=2;return 60;}
  rest23(500000);
 }
 unsigned err=p->error,res=p->result;
 if((op==3||op==4||op==262)&&res>n)err=5;
 if(!err&&(op==3||op==262)&&res)memcpy(data,p->buf,res);
 if(op==3||op==4||op==98||op==262)memset(p->buf,0,n);
 *result=res;p->state=0;
 return err;
}
static int socket151(greg_t*r){
 if(!tcp151||r[REG_RAX]>>24!=2)return 0;
 unsigned op=r[REG_RAX]&0xffffff;
 U a=r[REG_RDI],b=r[REG_RSI],c=r[REG_RDX],d=r[REG_R10],e=r[REG_R8],result=0;
 int err=0,i=0;
 if(op==97){
  if((a!=2&&a!=30)||b!=1||(c&&c!=6))return 0;
  for(;i<8;i++){unsigned old=0;if(atomic_compare_exchange_strong(&socks151[i].used,&old,3))break;}
  if(i==8){err=24;goto done;}
  err=call151(i,97,0,a,NULL,&result);
  socks151[i].flags=2;socks151[i].clo=0;socks151[i].family=a;
  if(socks151[i].used!=2)socks151[i].used=err?0:1;
  if(!err){result=i+TCP152;trace->net151[0]++;}
  goto done;
 }
 if(a<TCP152||a>=TCPEND152)return 0;
 i=a-TCP152;
 struct sock151 *p=socks151+i;
 if(p->used!=1)return 0;
 switch(op){
 case 3:case 4:case 6:case 29:case 30:case 31:case 32:case 54:case 92:
 case 98:case 105:case 118:case 120:case 121:case 133:case 134:case 151:
 case 396:case 397:case 399:case 401:case 402:case 403:case 406:case 409:
 case 411:case 412:case 413:break;
 default:return 0;
 }
 if(atomic_exchange(&p->lock,1)){err=35;goto done;}
 if(p->used!=1){err=9;goto unlock;}
 switch(op){
 case 6:case 399:
  err=call151(i,6,0,0,NULL,&result);trace->net151[5]++;break;
 case 92:case 406:
  if(b==1)result=p->clo;else if(b==2)p->clo=c&1;
  else if(b==3)result=p->flags;else if(b==4)p->flags=2|(c&4);
  else err=22;
  break;
 case 54:
  if((unsigned)b==0x8004667e&&c)p->flags=2|(*(int*)c?4:0);
  else err=25;
  break;
 case 98:case 409:{
  if(!b||c!=(p->family==2?16:28)){err=22;break;}
  err=call151(i,98,c,0,(void*)b,&result);
  if(!err||err==36)trace->net151[1]++;
  if(err==36&&!(p->flags&4)){
   U end=mono()+8000000000UL;
   while(!tcp151[i].ready&&mono()<end)rest23(2000000);
   if(!tcp151[i].ready)err=60;
   else {err=call151(i,118,0,0,NULL,&result);if(!err)err=result;result=0;}
  }
  if(!err)trace->net151[2]++;
  break;
 }
 case 105:{
  if(!d||e<4){err=22;break;}
  unsigned opt=b==6?(c==1?1:c==0x10?5:c==0x101?6:c==0x102?7:0):b==0xffff?(c==8?2:c==0x1001?3:c==0x1002?4:0):0;
  if(b==0xffff&&c==0x1022&&*(int*)d)break; // transport always uses MSG_NOSIGNAL
  if(opt)err=call151(i,105,opt,*(unsigned*)d,NULL,&result);
  else err=42;
  break;
 }
 case 118:
  if(!d||!e||*(unsigned*)e<4){err=22;break;}
  if(b==6&&c==0x106){
   unsigned size=*(unsigned*)e;
   err=call151(i,262,size<112?size:112,0,(void*)d,&result);
   if(!err)*(unsigned*)e=result;
   result=0;break;
  }
  if(b==0xffff&&c==0x1007){
   err=call151(i,118,0,0,NULL,&result);
   if(!err&&!result&&(tcp151[i].ready&4))trace->net151[2]++;
  }else if(b==0xffff&&c==0x1008)result=1;
  else {err=42;break;}
  if(!err){*(unsigned*)d=result;*(unsigned*)e=4;result=0;}
  break;
 case 134:err=call151(i,134,0,b,NULL,&result);break;
 case 3:case 396:case 29:case 403:case 4:case 397:case 133:case 413:{
  int readop=op==3||op==396||op==29||op==403;
  if(!b&&c){err=14;break;}
  if(!c)break;
  unsigned flags=(op==3||op==396||op==4||op==397)?0:d;
  U end=mono()+8000000000UL;
  for(;;){
   err=call151(i,readop?3:4,c>65536?65536:c,flags,(void*)b,&result);
   if(err!=35||(p->flags&4)||(flags&0x80)||mono()>end)break;
   rest23(1000000);
  }
  if(!err)trace->net151[readop?4:3]+=result;
  break;
 }
 default:err=45;break;
 }
unlock:
 if(err&&err!=35&&err!=36){trace->net151[6]=op;trace->net151[7]=err;}
 if((op==6||op==399)&&!err){p->used=3;p->lock=0;p->used=0;}
 else p->lock=0;
done:
 {
  unsigned pos=atomic_fetch_add(&trace->nops151,1);
  if(pos<64){
   unsigned option=(op==105||op==118)?c:(op==92||op==406||op==134)?b:0;
   trace->ops151[pos]=op|((err&255)<<10)|((option&0x3fff)<<18);
  }
 }
 r[REG_RAX]=err?(U)err:result;
 if(err)r[REG_EFL]|=1;else r[REG_EFL]&=~1UL;
 return 1;
}
