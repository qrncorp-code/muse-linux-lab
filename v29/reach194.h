// The default startup monitor only. All explicit policy and permission errors win.
struct Reach194 {unsigned ok,seq;U stamp;};
static const struct Reach194 *reach194;
static int measured194(int native,int reason,int standard,const struct Reach194 *r,U now,unsigned seq){
 if(!standard||native!=2||reason!=0||!r||r->ok!=1||!seq||(seq&1)||r->seq!=seq||now<r->stamp||now-r->stamp>=25000000000UL)return native;
 return 1;
}
static void setup194(void){
 const char *s=getenv("REACH194");
 if(!s)return;
 void *v=mmap(0,16,PROT_READ,MAP_SHARED,atoi(s),0);
 if(v!=MAP_FAILED)reach194=v;
}
static int path194(U path,int native,int standard){
 if(native!=2||!standard||!routes150||!path)return native;
 int reason=((int(*)(U))0x7ff80c1922b0)(path);
 unsigned seq=__atomic_load_n(&routes150[2].seq,__ATOMIC_ACQUIRE);
 int result=measured194(native,reason,standard,reach194,mono(),seq);
 trace->native194=native;trace->reason194=reason;
 return result;
}
