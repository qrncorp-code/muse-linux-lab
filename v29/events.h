typedef struct {U ident;short filter;unsigned short flags;unsigned qos;U udata;unsigned fflags,xflags;long data;U ext[4];} KEvent;
static KEvent notes[256];static U ids[256];static _Thread_local U current_id;static struct{U id;KEvent events[16];} frames[4];
#define frame frames[in_worker?in_worker-1:0]
#define delivery frame.events
static unsigned active[256];
typedef struct {U id;KEvent event;} Ticket;
static Ticket tickets[64];
static _Atomic unsigned queued;
static atomic_flag lock=ATOMIC_FLAG_INIT;
static void take(void){while(atomic_flag_test_and_set(&lock))__asm__ volatile("pause");}
static void release(void){atomic_flag_clear(&lock);}
static void prune(void){while(queued){KEvent*k=&tickets[0].event;if(k->filter!=-17||!k->ext[1]||!((__atomic_load_n((U*)k->ext[1],__ATOMIC_ACQUIRE)^k->ext[3])&k->ext[2]))break;queued--;memmove(tickets,tickets+1,queued*sizeof(Ticket));}}
static void pump_next(void){
 if(!queued)return;
 take();prune();unsigned p=0;
 if(queued && atomic_compare_exchange_strong(&pending,&p,1)){
  delivery[0]=tickets[0].event;frame.id=tickets[0].id;
  queued--;memmove(tickets,tickets+1,queued*sizeof(Ticket));pending=frame.id?0x40010800:0x40000800;
 }
 release();
}
#include "sync.h"
#include "ktimer.h"
static Ticket backlog[64];
static unsigned num_waiting;
static void rearm(unsigned idx){
 for(unsigned j=0;j<num_waiting&&queued<64;){
  if(backlog[j].event.ident!=notes[idx].ident){j++;continue;}
  Ticket t=backlog[j];
  t.id=ids[idx];t.event.udata=notes[idx].udata;
  tickets[queued++]=t;
  --num_waiting;
  memmove(backlog+j,backlog+j+1,(num_waiting-j)*sizeof(Ticket));
  if(notes[idx].flags&128){active[idx]=2;break;}
 }
}
static int post_event(KEvent *k){
 if(k->filter==-7)return set_timer(k);
 if(k->filter==-17&&(k->fflags&12))return synchronize(k);
 if(k->filter==-17 && (k->fflags&15)==1){
  if(k->ext[1]){U value=__atomic_load_n((U*)k->ext[1],__ATOMIC_ACQUIRE);if((value^k->ext[3])&k->ext[2])return k->fflags&256?0:70;}
  take();unsigned i=0;
  while(i<queued && (tickets[i].id!=current_id||tickets[i].event.filter!=-17))i++;
  if(k->flags&2){
   if(i<queued){queued--;memmove(tickets+i,tickets+i+1,(queued-i)*sizeof(Ticket));}
  }else{
   if(i==64){release();return 35;}
   tickets[i]=(Ticket){current_id,*k};tickets[i].event.flags&=~0x20f;
   if(i==queued)queued++;
  }
  release();return 0;
 }
 if(k->filter==-8){unsigned j=0;while(j<port_count&&ports[j]!=k->ident)j++;if(j==port_count&&!(k->flags&2))return 2;}
 else if(k->filter!=-6 && k->filter!=-10 && k->filter!=-14)return 45;
 take();
 unsigned idx=0,empty=256;
 for(;idx<256;idx++){
  if(active[idx] && (k->filter!=-10||ids[idx]==current_id) && notes[idx].ident==k->ident && notes[idx].filter==k->filter)break;
  if(!active[idx])empty=idx;
 }
 if(idx==256){
  if(!(k->flags&1)){release();return 2;}
  if(empty==256){release();return 28;}
  idx=empty;
 }
 if(k->flags&2){
 if(k->filter==-8){unsigned n=0;for(unsigned i=0;i<num_waiting;i++)if(backlog[i].event.ident!=k->ident)backlog[n++]=backlog[i];num_waiting=n;}
 active[idx]=0;release();return 0;}
 if(k->flags&1){ids[idx]=current_id;notes[idx]=*k;active[idx]=1;}
 if(k->flags&4)active[idx]=1;
 if(k->flags&8)active[idx]=2;
 if(k->filter==-8&&active[idx]==1)rearm(idx);
 if(k->filter==-10 && active[idx]==1 && (k->fflags&0x1000000)){
  unsigned emptyq=0;
  int direct=atomic_compare_exchange_strong(&pending,&emptyq,1);
  if(!direct&&queued>=64){release();return 35;}
  KEvent event=notes[idx];
  event.flags&=~0x20f;event.fflags=k->fflags&0xffffff;
  // The registration changes state at enqueue, even if worker 1 is busy.
  if(notes[idx].flags&16)active[idx]=0;
  else if(notes[idx].flags&128)active[idx]=2;
  if(direct){
   frames[0].id=ids[idx];frames[0].events[0]=event;
   pending=ids[idx]?0x40010800:0x40000800;
  }else tickets[queued++]=(Ticket){ids[idx],event};
 }
 release();return 0;
}
static void pressure_poll(void){
 static unsigned prev;
 unsigned state=trace->pressure;
 if(state!=prev && prev){
  take();
  for(unsigned i=0;i<256;i++)if(active[i]==1 && notes[i].filter==-14 && (notes[i].fflags&state)){
   unsigned q=0;if(!atomic_compare_exchange_strong(&pending,&q,1)){release();return;}
   delivery[0]=notes[i];delivery[0].fflags=state;delivery[0].flags&=~0x20f;
   if(notes[i].flags&128)active[i]=2;
   pending=0x40000800;break;
  }
  release();
 }
 prev=state;
}
static unsigned boxes[256][1088];
static _Atomic unsigned usedboxes;
static int deliver_local(unsigned *msg,U size){
 int hello=size==52 && msg[5]==0x77303074 && msg[6]==2;
 if(msg[1]!=size||size>4096||(size&3)||(!hello && msg[5]!=0x40000000))return 0;
 if(!hello){U until=mono()+100000000UL;while(mono()<until){int found=0;for(int j=0;j<256;j++)if(__atomic_load_n(&active[j],__ATOMIC_ACQUIRE)!=0 && notes[j].filter==-8 && notes[j].ident==msg[2])found=1;if(found)break;__asm__ volatile("pause");}}
 take();
 for(int i=0;i<256;i++)if(active[i]&&num_waiting<64&&notes[i].filter==-8&&notes[i].ident==msg[2]&&queued<64&&usedboxes<256){
  if(!hello && msg[3]>=0x103 && (msg[3]>>8)<=PORTS20 && ports[(msg[3]>>8)-1]==msg[3])mailboxes[(msg[3]>>8)-1].len=1;
  unsigned *buf=boxes[usedboxes++];
  memcpy(buf,msg,size);
  if(msg[4] && ((msg[0]>>16)&255)==19)for(unsigned j=0;j<port_count;j++)if(ports[j]==msg[4])refs[j]++;
  buf[0]=(msg[0]&0x80000000)|(msg[4]?0x110000:0)|0x1100|(msg[3]?18:0);
  buf[3]=msg[2];buf[2]=msg[3];
  if(hello)buf[12]=0x110000;
  unsigned *trailer=buf+size/4;trailer[0]=0;trailer[1]=52;
  trailer[3]=local_ids[1];trailer[4]=local_ids[2];memcpy(trailer+5,local_ids,32);
  KEvent k=notes[i];k.flags&=~0x20f;k.fflags=0;k.data=msg[2];
  k.ext[0]=(U)buf;k.ext[1]=size+52;
  if(active[i]==2){backlog[num_waiting++]=(Ticket){ids[i],k};trace->deferred++;release();return 1;}
  if(notes[i].flags&128)active[i]=2;
  tickets[queued++]=(Ticket){ids[i],k};release();return 1;
 }
 release();return 0;
}
