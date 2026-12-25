static U main_pthread;
// Cooperative suspension is only possible at safe points in our own workers.
static _Atomic unsigned stop_slot[29];static _Thread_local int is_main,native_slot;
static void checkpoint(void){
 if(!in_worker&&!is_main&&!native_slot)return;
 _Atomic unsigned*p=stop_slot+(is_main?4:native_slot?native_slot+4:in_worker-1);
 unsigned expected=1;
 if(*p==1&&atomic_compare_exchange_strong(p,&expected,2)){
 while(*p==2)__asm__ volatile("pause");
 }
}
static int suspension(unsigned *m,U size){
 if(size==40&&m[5]==3612&&m[2]==(((unsigned)local_ids[5]<<2)|3)&&m[8]==4&&m[9]>=6){unsigned a[]={0x1200,64,0,m[3],0,3712,0,1,0,6,local_ids[5],0,0,0,main_pthread,main_pthread>>32};memcpy(m,a,sizeof a);return 1;}
 if(size!=24||(m[5]!=3605&&m[5]!=3606))return 0;
 int k=m[2]>=0x8303&&m[2]<=0x8603&&(m[2]&255)==3?(int)(m[2]>>8)-131:m[2]==(((unsigned)local_ids[5]<<2)|3)?4:-1;
 if(m[2]>=0x8803&&m[2]<=0x9f03&&(m[2]&255)==3)k=5+(int)(m[2]>>8)-136;
 if(native_slot&&k==4+native_slot)return 0;
 if(k<0||k+1==in_worker||(k==4&&is_main))return 0;
 _Atomic unsigned*p=stop_slot+k;
 unsigned reply[]={0x1200,36,0,m[3],0,m[5]+100,0,1,46};
 if(m[5]==3605){
 unsigned expected=0;
 if(atomic_compare_exchange_strong(p,&expected,1)){
 U end=mono()+1200000000UL;
 while(*p==1&&mono()<end)__asm__ volatile("pause");
 expected=1;
 if(!atomic_compare_exchange_strong(p,&expected,0)&&expected==2){reply[8]=0;trace->suspends++;}
 }
 }else{
 unsigned expected=2;
 if(atomic_compare_exchange_strong(p,&expected,0)){reply[8]=0;trace->resumes++;}
 }
 memcpy(m,reply,36);return 1;
}
