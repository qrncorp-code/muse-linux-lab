#define NATIVE_MAX 24
static unsigned char *stacks[NATIVE_MAX];
// A slot is reusable only after a full detached-stack release on the host stack.
enum { UNUSED200, RESERVED200, RUNNING200, FREE200 };
static _Atomic unsigned state200[NATIVE_MAX];
static _Thread_local sigjmp_buf restart200;
static int reserve200(void){
 for(unsigned pass=0;pass<2;pass++)for(int i=0;i<NATIVE_MAX;i++){
  unsigned expected=pass?FREE200:UNUSED200;
  if(atomic_compare_exchange_strong(&state200[i],&expected,RESERVED200))return i;
 }
 return -1;
}
static struct launch {U fn,arg,sp,flags;_Atomic int go;} launches[NATIVE_MAX];
static void *native_start(void *opaque){
 U k=(U)opaque,base=(U)stacks[k]+0x81000;
 static unsigned char sigstacks[NATIVE_MAX][131072];
 stack_t ss={.ss_sp=sigstacks[k],.ss_size=131072};assert(!sigaltstack(&ss,NULL));
 native_slot=k+1;tid=syscall(SYS_gettid);tls_init();
 assert(!syscall(SYS_arch_prctl,0x1001,base+224));
 assert(!prctl(PR_SET_SECCOMP,SECCOMP_MODE_FILTER,workerfilter));
 struct launch*l=launches+k;
 if(sigsetjmp(restart200,1)){
  memset(stacks[k]+4096,0,0x82000);
  tls_init();
  l->go=0;
  l->fn=l->arg=l->sp=l->flags=0;
  state200[k]=FREE200;
 }
 while(!l->go)syscall(SYS_futex,&l->go,FUTEX_WAIT_PRIVATE,0,NULL,NULL,0);
 U port=0x8803+256*k;
 *(U*)(base+224+24)=port;
 __atomic_fetch_add(&trace->native,1,__ATOMIC_RELAXED);
 register U stack __asm__("r8")=l->sp;
 register U flags __asm__("r9")=l->flags|0x10000000;
 __asm__ volatile("mov %%r8,%%rsp; xor %%ebp,%%ebp; jmp *%%rax"::"D"(base),"S"(port),"d"(l->fn),"c"(l->arg),"r"(stack),"r"(flags),"a"(trace->bsd[0]):"memory");
 __builtin_unreachable();
}
static void native_prepare(void){
 for(U k=0;k<NATIVE_MAX;k++){
 stacks[k]=mmap(NULL,0x83000,3,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 assert(stacks[k]!=MAP_FAILED&&!mprotect(stacks[k],4096,0));
 pthread_t t;assert(!pthread_create(&t,NULL,native_start,(void*)k));
 }
}
static int native_call(greg_t*r){
 U op=r[REG_RAX];
 if(op==0x100000f&&!r[REG_RDI]&&r[REG_RDX]==0x83000&&r[REG_R10]==4095&&r[REG_R8]==0x1e000001&&r[REG_R9]==3){
 int k=reserve200();
 if(k<0){r[REG_RAX]=3;return 1;}
 trace->stack14[k]=r[REG_RDX];*(U*)r[REG_RSI]=(U)stacks[k];r[REG_RAX]=0;return 1;}
 if(op==0x100000e&&!r[REG_RDI]&&r[REG_RDX]==4096&&!r[REG_R10]&&!r[REG_R8]){
 for(int k=0;k<NATIVE_MAX;k++)if(r[REG_RSI]==(U)stacks[k]){r[REG_RAX]=0;return 1;}}
 if(op==0x2000168){
 U base=r[REG_R10];
 for(int k=0;k<NATIVE_MAX;k++)if(base==(U)stacks[k]+0x81000&&base==r[REG_RDX]){
 unsigned expected=RESERVED200;
 if(!atomic_compare_exchange_strong(&state200[k],&expected,RUNNING200))break;
 struct launch*l=launches+k;
 l->fn=r[REG_RDI];l->arg=r[REG_RSI];l->sp=r[REG_RDX];l->flags=r[REG_R8];l->go=1;
 syscall(SYS_futex,&l->go,FUTEX_WAKE_PRIVATE,1,NULL,NULL,0);
 r[REG_RAX]=base;r[REG_EFL]&=~1;return 1;}}
 if(op==0x2000169&&native_slot&&!r[REG_R10]){__atomic_fetch_add(&trace->exited,1,__ATOMIC_RELAXED);
 int k=native_slot-1;
 if((U)r[REG_RDI]==(U)stacks[k] && r[REG_RSI]==0x83000 && state200[k]==RUNNING200)
  siglongjmp(restart200,1);
 for(;;)syscall(SYS_futex,&native_slot,FUTEX_WAIT_PRIVATE,native_slot,NULL,NULL,0);}
 if(op==0x2000174&&native_slot){r[REG_RAX]=tid;r[REG_EFL]&=~1;return 1;}
 return 0;
}
