// Only the UI thread registers a heartbeat. Never change an armed deadline.
static _Thread_local U heartbeat108, retry108;
static _Thread_local unsigned recover108;
static int missing108(U now,U limit){
 return is_main && limit==~0UL && heartbeat108 && now>=heartbeat108 &&
        now-heartbeat108>=1500000000UL && now>=retry108;
}
static _Atomic unsigned wake[PORTS20];
static int dispatch_wake(greg_t*r){
 U opts=r[REG_RSI],size=(U)r[REG_RDX]>>32;
 unsigned *m=(void*)r[REG_RDI];
 if((opts&3)==1&&(opts&0x100000000UL)&&size>=1&&size<=2){U*v=(U*)m;size=m[4];m=(unsigned*)v[0];if(!m)return 0;}
 if((opts&3)==1&&size==24&&(m[5]==78||m[5]==0)&&m[0]==19){
 for(unsigned i=0;i<port_count;i++)if(ports[i]==m[2]){
 unsigned empty=0;
 r[REG_RAX]=__atomic_compare_exchange_n((unsigned*)&wake[i],&empty,m[5]+1,0,__ATOMIC_RELEASE,__ATOMIC_RELAXED)?0:0x10000004;return 1;}
 }
 if((opts&3)==2){
 unsigned p=(U)r[REG_R9]>>32;
 for(unsigned i=0;i<port_count;i++)if((ports[i]==p||((p>>8)>0&&(p>>8)<=port_count&&sets[(p>>8)-1]==p&&member[i][(p>>8)-1]))&&p&&wake[i]){
 if(*(unsigned*)((U)r[REG_RSP]+8)<76){r[REG_RAX]=0x10004004;return 1;}
 unsigned value=__atomic_exchange_n((unsigned*)&wake[i],0,__ATOMIC_ACQUIRE);
 if(!value)continue;
 unsigned msg[19]={0,24,0,ports[i],0,value-1,0,52};memcpy(msg+11,local_ids,32);
 memcpy(m,msg,sizeof msg);r[REG_RAX]=0;return 1;}
 }
 return 0;
}
static int runloop_receive(greg_t*r){
 U opts=r[REG_RSI];unsigned p=(U)r[REG_R9]>>32;
 if((!is_main&&in_worker)||(opts&3)!=2||!p||!(p>>8)||(p>>8)>port_count||sets[(p>>8)-1]!=p)return 0;
 unsigned j=(p>>8)-1;
 trace->polls++;
 U limit=(opts&0x100)?mono()+(unsigned)((U*)r[REG_RSP])[2]*1000000UL:~0UL;
 static int sleeper;
 for(;;){
 checkpoint();
 if(dispatch_wake(r)){trace->deliveries++;return 1;}
 U now=mono();
 for(unsigned i=0;i<port_count;i++)if(member[i][j]&&timer[i]){
 U armed=due[i];
 if(!armed){
  if(!missing108(now,limit))continue;
  // Recheck the empty timer atomically. CoreFoundation re-evaluates its timers
  // on the event loop, never in this syscall handler.
  if(*(unsigned*)((U)r[REG_RSP]+8)<76){r[REG_RAX]=0x10004004;return 1;}
  if(!__atomic_compare_exchange_n(&due[i],&armed,0,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED))continue;
  retry108=now+1000000000UL;recover108++;
 }else{
 if(now<armed)continue;
 if(*(unsigned*)((U)r[REG_RSP]+8)<76){r[REG_RAX]=0x10004004;return 1;}
 // Another receive, cancel or rearm may have won after the first read.
 if(!__atomic_compare_exchange_n(&due[i],&armed,0,0,__ATOMIC_ACQ_REL,__ATOMIC_RELAXED))continue;
 }
 unsigned msg[19]={0,24,0,ports[i],0,0,0,52};
 memcpy((void*)r[REG_RDI],msg,76);r[REG_RAX]=0;trace->fires++;return 1;
 }
 if(now>=limit){r[REG_RAX]=0x10004003;return 1;}
 struct timespec t={0,1000000};syscall(SYS_futex,&sleeper,FUTEX_WAIT_PRIVATE,0,&t,NULL,0);
 }
}
