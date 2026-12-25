// Compare the first gateway policy's public certificate inputs. No trust decision here.
static _Atomic U gateway154;
static U type154(U v){return v?((U(*)(U))0x7ff802eee13f)(v):0;}
static U count154(U v){return ((U(*)(U))0x7ff802eebd5b)(v);}
static U item154(U v,U i){return ((U(*)(U,U))0x7ff802eed924)(v,i);}
static void capture154(U certs,U policy){
 if(trace->chainStatus154||!policy||!certs)return;
 U array=((U(*)(void))0x7ff802f08e11)();
 if(type154(policy)==array){
  if(count154(policy)!=1)return;
  policy=item154(policy,0);
 }
 if(!policy||policy!=gateway154)return;
 int expected=0;
 if(!__atomic_compare_exchange_n(&trace->chainStatus154,&expected,1,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))return;
 int list=type154(certs)==array;
 U n=list?count154(certs):1,pos=1;
 if(!n||n>8)goto bad;
 trace->chain154[0]=n;
 for(U j=0;j<n;j++){
  U cert=list?item154(certs,j):certs;
  if(type154(cert)!=((U(*)(void))0x7ff80627c708)())goto bad;
  U data=((U(*)(U))0x7ff80627c76f)(cert);
  if(!data)goto bad;
  U len=((U(*)(U))0x7ff802ee925a)(data);
  const void *raw=((const void*(*)(U))0x7ff802ee9405)(data);
  int valid=raw&&len&&pos+2<=sizeof(trace->chain154)&&len<=sizeof(trace->chain154)-pos-2;
  if(valid){
   trace->chain154[pos++]=len>>8;trace->chain154[pos++]=len;
   memcpy(trace->chain154+pos,raw,len);pos+=len;
  }
  ((void(*)(U))0x7ff802ed726d)(data);
  if(!valid)goto bad;
 }
 trace->chainStatus154=pos;
 return;
bad:
 trace->chainStatus154=-1;
}
static void report154(void){
 static int done;
 static unsigned before[4];
 int len=trace->chainStatus154;
 if(!done&&(len<0||len>1)){
  done=1;
  char *fd=getenv("COMPARE154");
  int ok=fd&&len>1&&(U)len<=sizeof(trace->chain154)&&send(atoi(fd),trace->chain154,len,MSG_NOSIGNAL|MSG_DONTWAIT)==len;
  memset(trace->chain154,0,sizeof(trace->chain154));
  printf("Native154 submitted=%d\n",ok);fflush(stdout);
 }
 unsigned now[]={trace->xpc154[0],trace->xpc154[1],trace->xpc154[2],trace->tls152[0][0]+trace->tls152[0][1]};
 if(memcmp(before,now,sizeof now)){
  memcpy(before,now,sizeof now);
  printf("Native154 bootstrap=%u trustd=%u agent=%u evaluations=%u\n",now[0],now[1],now[2],now[3]);fflush(stdout);
 }
}
