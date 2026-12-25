// Per-process LaunchServices adapter, 25G429. Only the local process is registered.
static void session_register(void){
 U *current=(U*)0x7ff8437c9888;
 U asn=((U(*)(void*,int))0x7ff803396554)(NULL,child_pid);
 if(!asn)return;
 unsigned high=0,low=0;
 ((void(*)(U,unsigned*,unsigned*))0x7ff8033936fc)(asn,&high,&low);
 if(high!=1||low!=child_pid)return;
 U empty=0;
 if(__atomic_compare_exchange_n(current,&empty,asn,0,__ATOMIC_RELEASE,__ATOMIC_RELAXED))
 trace->asn=low;
}
static U local_info(unsigned session,U asn,U keys){
 unsigned hi=0,pid=0;
 if(asn)((void(*)(U,unsigned*,unsigned*))0x7ff8033936fc)(asn,&hi,&pid);
 if(!trace->asn||hi!=1||pid!=trace->asn||keys||session!=0xfffffffe)
 return ((U(*)(unsigned,U,U))0x7ff8033952b4)(session,asn,keys);
 U dict=((U(*)(U,U,U,U))0x7ff802ed2682)(0,0,0x7ff840203c20,0x7ff840203c80);
 U number=((U(*)(U,int,void*))0x7ff802ed63e9)(0,3,&pid);
 void (*put)(U,U,U)=(void*)0x7ff802ed34e3;
 put(dict,*(U*)0x7ff8403386a0,asn);
 put(dict,*(U*)0x7ff840338730,number);
 ((void(*)(U))0x7ff802ed726d)(number);
 trace->info_count++;
 return dict;
}
static void bind_local(U slot,U expected,U fn){
 void *page=(void*)(slot&~4095UL);
 assert(*(U*)slot==expected);
 assert(!mprotect(page,4096,3));*(U*)slot=fn;assert(!mprotect(page,4096,1));
}
static U checkin(unsigned session,U info){
 if(session!=0xfffffffe||!trace->asn)return ((U(*)(unsigned,U))0x7ff80338d6f1)(session,info);
 U asn=*(U*)0x7ff8437c9888;
 if(!info||!asn)return 0;
 U dict=((U(*)(U,U,U))0x7ff802f054cb)(0,0,info);
 if(!dict)return 0;
 U number=((U(*)(U,int,void*))0x7ff802ed63e9)(0,3,&child_pid);
 void (*put)(U,U,U)=(void*)0x7ff802ed34e3;
 put(dict,*(U*)0x7ff8403386a0,asn);put(dict,*(U*)0x7ff840338730,number);
 ((void(*)(U))0x7ff802ed726d)(number);trace->info_count++;return dict;
}
static void session_bind(void){bind_local(0x7ff840015150,0x7ff8033952b4,(U)local_info);bind_local(0x7ff8400150b8,0x7ff80338d6f1,(U)checkin);}
