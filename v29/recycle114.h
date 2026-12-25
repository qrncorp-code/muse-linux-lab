// Ordinary and worker reply receive rights participate. Never wrap a guest-visible name.
static _Atomic U retired114[PORTS20];
static _Atomic unsigned ordinaryName114[PORTS20],cursor114,reused114;
static inline void retire114(unsigned i,unsigned old){
 if(i<168 || (old>>8)!=i+1 || (old&255)>251 || (old&3)!=3)return;
 if(!atomic_compare_exchange_strong(&ordinaryName114[i],&old,0))return;
 atomic_store(&retired114[i],(mono()&~255UL)|((old+4)&255));
}
static unsigned ordinary114(unsigned *name){
 unsigned n=port_count;
 if(n>=512 && n<=PORTS20){
  unsigned span=n-168, count=n>=PORTS20?span:128;
  unsigned start=atomic_fetch_add(&cursor114,count)%span;
  U now=mono();
  for(unsigned k=0;k<count;k++){
   unsigned i=168+(start+k)%span;
   U record=atomic_load(&retired114[i]);
   if(!record || now<(record&~255UL)+10000000512UL)continue;
   if(!atomic_compare_exchange_strong(&retired114[i],&record,0))continue;
   *name=(i+1)*256+(record&255);
   ordinaryName114[i]=*name;
   atomic_fetch_add(&reused114,1);
   return i;
  }
 }
 unsigned i=reserve_port();
 if(i<PORTS20){*name=(i+1)*256+3;ordinaryName114[i]=*name;}
 return i;
}
