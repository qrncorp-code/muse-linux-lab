// Transport tests only. Echo arbitrary counters, never certificate data.
#include <unistd.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <signal.h>
typedef unsigned long U;
#include "queue173.h"
static U mono(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1000000000UL+t.tv_nsec;}
static Queue173 q;
static Pipe173 pump;
static int tx[2],rx[2];
static atomic_uint done;
static void *producer(void *arg){
 for(unsigned i=0;i<50;i++){
  Slot173 *s=reserve173(&q);assert(s);
  unsigned n=(U)arg*100+i;
  memcpy(s->bytes,&n,4);
  assert(wait173(&q,s,4,mono()+3000000000UL));
  assert(s->len==4&&!memcmp(s->bytes,&n,4));
  s->state=FREE173;
 }
 done++;return NULL;
}
static void *echo(void *arg){
 for(int k=0;k<400;k++){
  unsigned char buf[16];assert(read(tx[0],buf,16)==16);
  assert(write(rx[1],buf,7)==7);assert(write(rx[1],buf+7,9)==9);
 }
 return NULL;
}
static void step(void){pump173(&q,&pump,tx[1],rx[0]);}
int main(void){
 alarm(10);signal(SIGPIPE,SIG_IGN);
 assert(!pipe(tx)&&!pipe(rx)&&nonblock173(tx[1])&&nonblock173(rx[0]));
 for(int i=0;i<8;i++)assert(reserve173(&q));
 assert(!reserve173(&q)&&q.busy==1);
 for(int i=0;i<8;i++)q.slots[i].state=FREE173;
 pthread_t threads[9];
 assert(!pthread_create(threads+8,NULL,echo,NULL));
 for(U i=0;i<8;i++)assert(!pthread_create(threads+i,NULL,producer,(void*)i));
 while(done!=8){step();usleep(50);}
 for(int i=0;i<9;i++)pthread_join(threads[i],NULL);
 assert(q.completed==400&&!q.broken);
 Slot173 *s=reserve173(&q);assert(!wait173(&q,s,4,mono()));step();
 assert(s->state==FREE173&&q.timeout==1);
 s=reserve173(&q);s->len=4;s->state=READY173;step();
 unsigned char buf[16];assert(read(tx[0],buf,16)==16);
 // The owner timed out after the frame went out. Discard the late reply.
 assert(s->state==SENT173);s->state=LOST173;
 assert(write(rx[1],buf,16)==16);step();step();
 assert(s->state==FREE173&&q.completed==400&&!q.broken);
 s=reserve173(&q);s->len=4;s->state=READY173;step();
 assert(read(tx[0],buf,16)==16);
 buf[4]^=1;assert(write(rx[1],buf,16)==16);step();
 assert(q.broken&&!reserve173(&q)&&q.completed==400);
 puts("400/400 matched. Saturation, timeout, fragmented frames and wrong sequence passed.");
}
