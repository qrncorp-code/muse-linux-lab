static struct waiter {U id,thread;_Atomic unsigned wake;} waiters[16];
static int synchronize(KEvent*k){
 if((k->fflags&8)&&k->ident==(in_worker?0x8203+256UL*in_worker:((U)local_ids[5]<<2)|3)){take();for(int j=0;j<16;j++)if(waiters[j].id==current_id&&waiters[j].thread==k->ident){waiters[j].id=0;waiters[j].wake=0;}release();return 0;}
 take();unsigned i,empty=16;
 for(i=0;i<16;i++){
 if(waiters[i].id==current_id&&waiters[i].thread==k->ident)break;
 if(!waiters[i].id)empty=i;
 }
 if(i==16){
 if(empty==16||!current_id){release();return 28;}
 i=empty;waiters[i].id=current_id;waiters[i].thread=k->ident;waiters[i].wake=0;
 }
 struct waiter*w=waiters+i;
 if(k->flags&2){w->id=w->thread=0;release();return 0;}
 if(k->fflags&8){int e=w->wake?37:0;w->wake=1;release();return e;}
 release();
 U end=mono()+4000000000UL;
 if(in_worker||is_main)help|=1u<<in_worker;
 while(!w->wake&&mono()<end){checkpoint();__asm__ volatile("pause");}
 if(in_worker||is_main)help&=~(1u<<in_worker);
 if(!w->wake)return 60;
 take();w->id=w->thread=0;w->wake=0;release();trace->syncs++;return 0;
}
