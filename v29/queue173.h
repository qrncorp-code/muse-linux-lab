#include <sys/syscall.h>
static U mono(void);
// Single consumer. A slot remains owned by the caller through reply decoding.
#include <stdatomic.h>
#include <errno.h>
#include <fcntl.h>
#include <linux/futex.h>
enum { FREE173, WRITING173, READY173, SENT173, DONE173, LOST173 };
typedef struct { _Atomic unsigned state; unsigned len; unsigned char bytes[65536]; } Slot173;
typedef struct { Slot173 slots[8]; _Atomic unsigned broken, busy, timeout, completed; } Queue173;
static Slot173 *reserve173(Queue173 *q){
 if(q->broken)return NULL;
 for(int i=0;i<8;i++){
  unsigned expected=FREE173;
  if(atomic_compare_exchange_strong(&q->slots[i].state,&expected,WRITING173))return &q->slots[i];
 }
 q->busy++;return NULL;
}
static int wait173(Queue173 *q,Slot173 *s,unsigned n,U limit){
 s->len=n;s->state=READY173;
 for(;;){
  unsigned state=s->state;
  if(state==DONE173)return s->len>0&&s->len<=65536;
  if(q->broken||mono()>=limit){
   if(!atomic_compare_exchange_strong(&s->state,&state,LOST173))continue;
   q->timeout++;return 0;
  }
  struct timespec pause173={0,4000000};
  syscall(SYS_futex,&s->state,FUTEX_WAIT,state,&pause173,NULL,0);
 }
}
typedef struct {
 Slot173 *current;
 unsigned cursor,phase,pos,size,seq;
 U deadline;
 unsigned char packet[65548];
} Pipe173;
static int nonblock173(int fd){
 int flags=fcntl(fd,F_GETFL);
 return flags>=0&&fcntl(fd,F_SETFL,flags|O_NONBLOCK)==0;
}
static void pump173(Queue173 *q,Pipe173 *p,int tx,int rx){
 if(q->broken)return;
 if(!p->current){
  for(int j=0;j<8;j++){
   Slot173 *s=&q->slots[p->cursor++%8];
   unsigned expected=READY173;
   if(atomic_compare_exchange_strong(&s->state,&expected,SENT173)){p->current=s;break;}
   if(expected==LOST173)s->state=FREE173;
  }
  if(!p->current)return;
  unsigned n=p->current->len;
  if(!n||n>65536||!++p->seq)goto broken;
  memcpy(p->packet,"MT03",4);
  memcpy(p->packet+4,&p->seq,4);
  memcpy(p->packet+8,&n,4);
  memcpy(p->packet+12,p->current->bytes,n);
  p->deadline=mono()+20000000000UL;p->pos=p->phase=0;p->size=12+n;
 }
 if(mono()>=p->deadline)goto broken;
 unsigned char *ptr=p->packet+p->pos;
 long count=p->phase?read(rx,ptr,p->size-p->pos):write(tx,ptr,p->size-p->pos);
 if(count<0&&(errno==EAGAIN||errno==EINTR))return;
 if(count<=0)goto broken;
 p->pos+=count;
 if(p->pos<p->size)return;
 if(!p->phase){p->phase=1;p->pos=0;p->size=12;return;}
 if(p->phase==1){
  unsigned len;
  memcpy(&len,p->packet+8,4);
  if(memcmp(p->packet,"MT03",4)||memcmp(p->packet+4,&p->seq,4)||!len||len>65536)goto broken;
  p->size=12+len;p->phase=2;return;
 }
 Slot173 *s=p->current;
 memcpy(s->bytes,p->packet+12,p->size-12);
 s->len=p->size-12;
 unsigned expected=SENT173;
 if(atomic_compare_exchange_strong(&s->state,&expected,DONE173)){
  q->completed++;syscall(SYS_futex,&s->state,FUTEX_WAKE,1,NULL,NULL,0);
 }else s->state=FREE173;
 p->current=NULL;return;
broken:
 q->broken=1;
}
