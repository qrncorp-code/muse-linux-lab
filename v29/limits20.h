// Snapshot inherited limits before installing the guest syscall filter.
// Darwin indexes differ from the Linux constants. Only getrlimit is supported.
static U limits20[9][2];
static unsigned valid20;
static U convert20(rlim_t n){return n>0x7fffffffffffffffUL?0x7fffffffffffffffUL:n;}
static void initlimits20(void){
 const int native[]={RLIMIT_CPU,RLIMIT_FSIZE,RLIMIT_DATA,RLIMIT_STACK,RLIMIT_CORE,
 RLIMIT_AS,RLIMIT_MEMLOCK,RLIMIT_NPROC,RLIMIT_NOFILE};
 for(int i=0;i<9;i++){
  struct rlimit l;
  if(getrlimit(native[i],&l))continue;
  limits20[i][0]=convert20(l.rlim_cur);
  limits20[i][1]=convert20(l.rlim_max);
  valid20|=1u<<i;
 }
}
static int readlimit20(greg_t*r){
 if(r[REG_RAX]!=0x20000c2)return 0;
 unsigned i=(unsigned)r[REG_RDI]&~0x1000U;
 unsigned err=i>=9||!(valid20&(1u<<i))?22:!r[REG_RSI]?14:0;
 if(!err)memcpy((void*)r[REG_RSI],limits20[i],16);
 r[REG_RAX]=err;r[REG_EFL]=(r[REG_EFL]&~1UL)|!!err;return 1;
}
