// Guest-only descriptors. No Linux file descriptors enter the guest.
typedef struct {unsigned open,flags[2],clo[2],head,n;unsigned char data[16384];} Pipe14;
static Pipe14 pipes14[32];
static _Atomic int sequence14;
static int pipe14(greg_t*r){
 U op=r[REG_RAX],fd=r[REG_RDI],b=r[REG_RSI],c=r[REG_RDX],result=0;
 int error=0;
 if(op==0x200002a){
  take();unsigned i=0;while(i<32&&pipes14[i].open)i++;
  if(i<32){pipes14[i]=(Pipe14){.open=3,.flags={0,1}};result=384+2*i;r[REG_RDX]=result+1;trace->pipes14++;}
  else error=24;
  release();
 }else{
 if(fd<384||fd>=448||op>>24!=2)return 0;
 Pipe14*p=pipes14+(fd-384)/2;unsigned side=fd&1;
 take();
 if(!(p->open&(1<<side)))error=9;
 else switch(op&0xffffff){
 case 6:case 399:p->open&=~(1<<side);break;
 case 92:case 406:
 if(b==1)result=p->clo[side];else if(b==2)p->clo[side]=c&1;
 else if(b==3)result=p->flags[side];else if(b==4)p->flags[side]=side|(c&4);else error=22;
 break;
 case 3:case 396:
 if(side)error=9;
 else if(!p->n&&c&&(p->open&2))error=35;
 else{result=c<p->n?c:p->n;for(U i=0;i<result;i++)((unsigned char*)b)[i]=p->data[(p->head+i)%sizeof p->data];p->head=(p->head+result)%sizeof p->data;p->n-=result;trace->reads14++;}
 break;
 case 4:case 397:
 if(!side)error=9;
 else if(!(p->open&1))error=32;
 else if(c>sizeof p->data-p->n)error=35;
 else{for(U i=0;i<c;i++)p->data[(p->head+p->n+i)%sizeof p->data]=((unsigned char*)b)[i];p->n+=c;result=c;trace->writes14++;}
 break;
 default:release();return 0;
 }
 release();
 }
 if(!error&&(op==0x2000004||op==0x200018d||op==0x2000006||op==0x200018f||op==0x2000003||op==0x200018c)){sequence14++;syscall(SYS_futex,&sequence14,FUTEX_WAKE_PRIVATE,0x7fffffff,NULL,NULL,0);}
 r[REG_RAX]=error?error:result;
 if(error)r[REG_EFL]|=1;else r[REG_EFL]&=~1UL;
 return 1;
}
