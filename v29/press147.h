struct request147 {unsigned state,epoch,index,pid,xid,generation,result,pad;U deadline;};
_Static_assert(sizeof(struct request147)==40,"press ABI");

static int pressing147;
static int press147(AX145*o){
 struct request147*c=cmd147;
 if(!c||o->kind!=axNode146)return axAction145;
 struct header146 h;struct node146 n;
 if(!current146(o,&h,&n))return axInvalid145;
 if(!(n.enabled&2))return axAction145;
 if(__atomic_exchange_n(&pressing147,1,__ATOMIC_ACQUIRE))return axBusy145;
 unsigned state=__atomic_load_n(&c->state,__ATOMIC_ACQUIRE);
 int ret=axBusy145;
 if(state==0||state==4){
  U deadline=mono()+1200000000UL;
  c->epoch=o->epoch;c->index=o->index;c->pid=o->pid;
  c->xid=o->xid;c->generation=o->generation;c->deadline=deadline;c->result=0;
  __atomic_store_n(&c->state,2,__ATOMIC_RELEASE);
  while(mono()<deadline+500000000UL){
   if(__atomic_load_n(&c->state,__ATOMIC_ACQUIRE)==4){
    ret=c->result==1?0:axFail145;break;
   }
   rest23(10000000);
  }
 }
 __atomic_store_n(&pressing147,0,__ATOMIC_RELEASE);
 return ret;
}
