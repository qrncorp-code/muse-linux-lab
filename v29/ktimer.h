static struct deadline {U id,at,period;KEvent e;} deadlines[64];
static int set_timer(KEvent*k){
 take();unsigned i=0,freeidx=64;
 if(trace->nt10<20){U*t=trace->timers10[trace->nt10++];t[0]=current_id;t[1]=k->ident;t[2]=k->flags;t[3]=k->fflags;t[4]=k->udata;t[5]=k->data;t[6]=mono();}
 for(;i<64;i++){
 if(!deadlines[i].at)freeidx=i;
 else if(deadlines[i].id==current_id&&deadlines[i].e.ident==k->ident)break;
 }
 if(i==64)i=freeidx;
 if(i==64 && !(k->flags&2)){release();return 28;}
 // A fired timer may have left the deadline table but still be waiting
 // for a worker. Discard only its undelivered tickets under the queue lock.
 unsigned keep=0;
 for(unsigned j=0;j<queued;j++){
  Ticket *t=tickets+j;
  if(t->id==current_id && t->event.filter==-7 && t->event.ident==k->ident)continue;
  if(keep!=j)tickets[keep]=*t;
  keep++;
 }
 queued=keep;
 if(k->flags&2){if(i<64)deadlines[i].at=0;release();return 0;}
 U scale=k->fflags&0x104?1:k->fflags&2?1000:k->fflags&1?1000000000:1000000;
 U n=k->data>0?(U)k->data*scale:1;
 deadlines[i]=(struct deadline){current_id,(k->fflags&8)?n:mono()+n,(k->flags&16||k->fflags&8)?0:n,*k};
 release();return 0;
}
static void timer_poll(void){
 static U next;U now=mono();if(now<next)return;next=now+500000;
 take();
 for(unsigned i=0;i<64&&queued<64;i++){
 struct deadline *d=deadlines+i;
 if(!d->at||d->at>now)continue;
 KEvent e=d->e;e.data=1;e.flags&=~0x20f;
 tickets[queued++]=(Ticket){d->id,e};d->at=d->period?now+d->period:0;trace->ktimers++;
 }
 release();
}
