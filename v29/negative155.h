// A synchronous RPC uses the calling thread's reply port.
static _Thread_local struct {unsigned port,bytes,reply[29];} pending155;
static int retry155(greg_t*r){
 if(!pending155.port||(r[REG_RSI]&3)!=2||((U)r[REG_R9]>>32)!=pending155.port)return 0;
 unsigned *dst=(void*)r[REG_RDI];
 U cap=*(unsigned*)((U)r[REG_RSP]+8);
 if(r[REG_RSI]&0x100000000UL){
  U *vec=(U*)dst;
  if(!vec)return 0;
  cap=dst[5];dst=(unsigned*)(vec[1]?vec[1]:vec[0]);
 }
 if(!dst||cap<24)return 0;
 if(cap<pending155.bytes){dst[1]=64;r[REG_RAX]=0x10004004;return 1;}
 memcpy(dst,pending155.reply,pending155.bytes);
 pending155.port=0;r[REG_RAX]=0;return 1;
}
// Transport succeeded, but the service lookup failed. Do not destroy the bootstrap pipe.
static int negative155(greg_t *r,unsigned *m,U n,unsigned error){
 if((r[REG_RSI]&3)!=3||n<44||n>4096||!m||m[1]!=n||m[2]!=0x8103||!m[3]||
    ((U)r[REG_R9]>>32)!=m[3]||!error)return 0;
 unsigned *dst=m;
 U cap;
 if(r[REG_RSI]&0x100000000UL){
  U *vec=(U*)r[REG_RDI];
  if(!vec||!((U)r[REG_RDX]>>32)||vec[0]!=(U)m)return 0;
  if(vec[1])dst=(unsigned*)vec[1];
  cap=((unsigned*)vec)[5];
 }else cap=*(unsigned*)((U)r[REG_RSP]+8);
 // XPC dictionary {error: int64}. Only errors, no port rights.
 unsigned a[]={0x1200,64,0,m[3],0,0x20000000,0x40585043,5,0xf000,24,1,0x6f727265,0x72,0x3000,error,0};
 unsigned trailer[13]={0,8};
 unsigned kind=((U)r[REG_RSI]>>24)&15;
 if(kind>3)return 0;
 trailer[1]=kind==3?52:kind==2?20:kind==1?12:8;
 if(kind>=2){trailer[3]=local_ids[1];trailer[4]=local_ids[2];}
 if(kind==3)memcpy(trailer+5,local_ids,32);
 pending155.port=0;
 if(cap<sizeof a+trailer[1]){
  if(cap<24||!(r[REG_RSI]&4))return 0;
  memcpy(pending155.reply,a,sizeof a);memcpy(pending155.reply+16,trailer,trailer[1]);
  pending155.bytes=sizeof a+trailer[1];pending155.port=m[3];
  dst[1]=sizeof a;r[REG_RAX]=0x10004004;return 1;
 }
 memcpy(dst,a,sizeof a);memcpy(dst+16,trailer,trailer[1]);
 r[REG_RAX]=0;return 1;
}
