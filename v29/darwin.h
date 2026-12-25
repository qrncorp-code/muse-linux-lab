#include <poll.h>
#include "broker153.h"
#include <sys/auxv.h>
static int secure_exec;
#include <sys/random.h>
#include <pthread.h>
#include "objc.h"
#include <time.h>
static U mono(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1000000000UL+t.tv_nsec;}
#include "zone.h"
#include <linux/filter.h>
#include <linux/seccomp.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <signal.h>
#include <ucontext.h>
#include <sys/syscall.h>
typedef struct {unsigned version,page,offset,count,extra,extras;U mask,base;} Slide;
static U fixes;
static void slide(Region r,int f){
 Slide *s=malloc(r.bytes);
 assert(s && pread(f,s,r.bytes,r.slide)==r.bytes);
 assert(s->version==2 && !s->extras && s->page==4096 && s->count*4096==r.length);
 unsigned shift=__builtin_ctzl(s->mask)-2;
 uint16_t *starts=(void*)((char*)s+s->offset);
 for(unsigned j=0;j<s->count;j++){
  if(starts[j]==0x4000)continue;
  U off=4*starts[j];
  for(;;){
   assert(off<=4088);
   void *slot=(void*)(r.address+j*4096+off);U value;
   memcpy(&value,slot,8);
   U next=(value&s->mask)>>shift;
   value&=~s->mask;
   if(value)value+=s->base;
   memcpy(slot,&value,8);fixes++;
   if(!next)break;
   off+=next;
  }
 }
 free(s);
}
#include "slot27.h"
static struct {unsigned samples28,nodes28,keys28,shown28,fast28,slow28;unsigned stress26,issued26,passed26,rejected25,msgid25,probe25,enabled24,loaded24,saved24,failed24,len24;_Atomic unsigned commit24;unsigned char buf24[1048576];struct lane27 lanes[LANES27];_Atomic unsigned full27;unsigned present22,cfg22,seen22,body22,stream22;unsigned grouped21,nok21;struct{unsigned tick,domain,verb;int state,error,http;}out21[32]; struct {int op,tick21,status;unsigned flags;} diag21[128];unsigned windows[8],nt10;U timers10[20][7];char scriptdata[4194304];_Atomic unsigned embed;char documentURL[2048],jsout[32][4194308];U clock11,sec11,now11;char metadata11[9224];U wait13[6];char reason13[1500];U due14;U used14,reuse14,fail14;unsigned bufs20,mem20[12][6],skt20,domains20[32][3],welcome20,login20,controls20,locks20,unlocks20,nlock20,oplock20[64][3],nerrors20,errframes20[512],clicked20,after20[600],rlim20[32];char types20[512][120];unsigned draw19,num19,labels19[512][3],truncate18,nattr18,attrfail18,answers17,mibs17[16][256];unsigned clicks16;unsigned move16,freePages16,reusePages16,foreign16,stages16[32][4],nstage16,coop16,request16[8],requestMask16,parallel16,handlers16,paths16,status16,cancel16,delegate15,sent15[4],back15[4],test15,keys15,class15,known15,bits15;int rc15;unsigned item15,got15;unsigned presentation15,empty15,write15,nports14,poll14,random14,uns14[600];U stack14[24];unsigned pipes14,reads14,writes14,early14,native14[2],counts14[19],slots14,n14,q14[4];unsigned flags14[512];unsigned audio13,exceptions13,elapsed13,idleSlots13,miss13;char missing13[32][80];unsigned readyBody13,readyJobs13,readyQueue13,batches13,ended13,attempt13,return13,watch13,notes13[10],main13[3],submitted13,started13,stopped13,attached13,progress13,reads13,kvo13,mainhook13;unsigned dirs12,files12,writes12,headers11,xstate11,win11,sleep11,woke11,dead11,init11,finish11,urlReads,loadingReads,navEvents,navReturned,threadFlavor,jsdone,jslen[32],joffset,callback10,busy26;_Atomic unsigned jindex,jsend;unsigned framecalls[6],evalcalls[3],basescheme;unsigned registrations,handler10,called10,done10,lengths[32];_Atomic unsigned read10,received10;char packets[32][16384];unsigned deferred,unknownTask,scripts,scriptbytes;char domain[128],url10[8192],body10[1048576];unsigned status10,size10,callbacks;_Atomic unsigned net10;int state10,error10,method,hasbody,hasquery,hasblock;unsigned tasks,enumerated,services[8],serviceMask,skipped,htmlsize,baseurl,loaded10,running10,returned10,mainjobs,globaljobs,postmain,postglobal,completed,qos,slots10,scheduled,fired10,drained,timeouts,keys,mouse,events;int batch[32][7];unsigned zero_cid,async,delayed,forced,webmask,web[5],frames,subviews,layers,width,height,rendered,ro,ccid,bound,ca,fallback,local,opaque,bitmaps,winid,device,valid,evport,online;volatile unsigned create,ready9;unsigned blank,shown;unsigned installed,nwin,reopen,after,hooks[8],done[8];U workerop[5],args[5][3];U peak;U mainstack[12],mainop,maincnt;char missing[64][240];unsigned nmiss;unsigned screen,ktimers,fires,deliveries,polls,exited,suspends,resumes,frozen,big,native,jsc,pagequeries,nsem,copies,syncs,trmaps;U vm[12];U anonymous,exc[24];unsigned info_count,asn;char hi_error[768];unsigned ws,nm;U log[128][6];unsigned nv,nread,nmaps,ops[4096],hit[4096];char paths[4096][224];volatile unsigned pressure;_Atomic int cmd,reply;U bsd[3];U eventlog[100];unsigned nev;U ctl[4];unsigned banks,runs,returns,opened,setup,offset,last_op,worker_tid;unsigned messages[128];char errbuf[1500];unsigned nerr;char path[192];U proc[6],ret,stack[16],calls[16],nc,rip,addr,rdi,rsi,rdx,r10,r8,r9,rax,rsp;int phase;int sig;Rect dims[128];double alpha[128];unsigned hide[128];char tree[128][128];unsigned pixels[2048*1536];unsigned long switches84[7];int code85;unsigned role85;U arena85;unsigned on137,pref137,ops137;_Atomic unsigned lifecycle148[3],init149[7],lookup150[10],net151[8],nops151,ops151[64],ops152[16],lookup152[8],tls152[6][2],policy153,domain153,failed153;_Atomic unsigned rejected155,id155,length155,mode155,port155;_Atomic int code153,chainStatus154;_Atomic unsigned xpc154[3];unsigned char chain154[65536];} *trace;
static void missing13(const char*name){if(!trace)return;unsigned idx=__atomic_fetch_add(&trace->miss13,1,__ATOMIC_RELAXED)%32;size_t n=strnlen(name,79);memcpy(trace->missing13[idx],name,n);trace->missing13[idx][n]=0;}
#include "anon.h"
#include "protect120.h"
static void missing_image(const char*s){unsigned i=__atomic_fetch_add(&trace->nmiss,1,__ATOMIC_RELAXED)%64;size_t n=strnlen(s,239);memcpy(trace->missing[i],s,n);trace->missing[i][n]=0;}
#include "vfs.h"
#include "exception.h"
#include "trampoline.h"
static unsigned char pages[256<<20] __attribute__((aligned(4096)));static _Atomic U cursor;
#include "purge20.h"
#include "imageinfo.h"
#include "large.h"
#include "mach.h"
#include "tlv.h"
#include "work.h"
#include "threads.h"
#include "locks.h"
#include "switch84.h"
#include "fault85.h"
#include <limits.h>
#include "psync.h"
static int child_pid;
#include "session.h"
#include "screen.h"
#include "observe143.h"
#include "tlsobserve152.h"
#include "windows144.h"
#include "ax145.h"
#include "delays.h"
#include "jobs.h"
#include "idle13.h"
#include "console14.h"
#include "pipes14.h"
#include "tcp151.h"
#include "poll14.h"
#include "devices14.h"
#include "state15.h"
static void profiletest15(void);
#include "app.h"
#include "swift14.h"
#include "profiletest15.h"
#include "ca.h"
#include "web.h"
#include "browser.h"
#include "present.h"
#include "transport.h"
#include "channel24.h"
static U ident[7];
#include "sys17.h"
#include "limits20.h"
static void fault(int sig,siginfo_t *info,void *context){
 greg_t *r=((ucontext_t*)context)->uc_mcontext.gregs;
 if(sig==SIGSYS&&is_main){trace->mainop=r[REG_RAX];if(!(trace->maincnt++%64)||r[REG_RAX]==0x200012d){U fp=r[REG_RBP];for(int i=0;i<12&&fp>=r[REG_RSP]&&fp-r[REG_RSP]<16384;i++){trace->mainstack[i]=((U*)fp)[1];fp=*(U*)fp;}}}
 if(sig==SIGSYS&&in_worker){trace->workerop[in_worker]=r[REG_RAX];}
 if(sig==SIGSYS)checkpoint();
 if(sig==SIGSYS)trace->calls[trace->nc++%16]=r[REG_RAX];
 if(sig==SIGSYS && r[REG_RAX]==0x200016e){trace->bsd[0]=r[REG_RDI];trace->bsd[1]=r[REG_RSI];trace->bsd[2]=r[REG_RDX];}
 if(sig==SIGSYS && r[REG_RAX]==0x2000165 && r[REG_RSI]==48){unsigned info[12]={local_ids[0],[9]=local_ids[6]};memcpy((void*)r[REG_RDI],info,48);r[REG_RAX]=0;r[REG_EFL]&=~1;return;}
 if(sig==SIGSYS && (r[REG_RAX]==0x2000019||r[REG_RAX]==0x2000018||r[REG_RAX]==0x200002b||r[REG_RAX]==0x200002f)){r[REG_RAX]=local_ids[r[REG_RAX]==0x2000019?1:r[REG_RAX]==0x2000018?3:r[REG_RAX]==0x200002b?2:4];r[REG_EFL]&=~1;return;}
 if(sig==SIGSYS && r[REG_RAX]==0x2000074){struct timespec now;clock_gettime(CLOCK_REALTIME,&now);if(r[REG_RDI]){U tv[]={now.tv_sec,now.tv_nsec/1000};memcpy((void*)r[REG_RDI],tv,16);}if(r[REG_RSI])memset((void*)r[REG_RSI],0,8);if(r[REG_RDX])*(U*)r[REG_RDX]=mono();r[REG_RAX]=0;r[REG_EFL]&=~1;return;}
 if(sig==SIGSYS && r[REG_RAX]==0x2000147){r[REG_RAX]=secure_exec;r[REG_EFL]&=~1;return;}
 if(sig==SIGSYS && tralloc(r))return;
 if(sig==SIGSYS && anon_map(r))return;
 if(sig==SIGSYS&&r[REG_RAX]==0x2000209&&r[REG_R8])memcpy(trace->errbuf,(void*)r[REG_R8],strnlen((void*)r[REG_R8],1499));
 if(sig==SIGSYS && (r[REG_RAX]>>24)==2){
  unsigned op=r[REG_RAX]&0xffffff;
  switch(op){
   case 362:trace->ops152[0]++;break;
   case 363:trace->ops152[1]++;break;
   case 369:trace->ops152[2]++;break;
   case 135:trace->ops152[3]++;break;
   case 90:trace->ops152[4]++;break;
   case 93:case 407:trace->ops152[5]++;break;
   case 230:case 417:trace->ops152[6]++;break;
   case 98:case 409:trace->ops152[7]++;break;
   case 447:trace->ops152[8]++;break;
   case 133:trace->ops152[9]++;break;
   case 104:trace->ops152[10]++;break;
  }
 }
 if(sig==SIGSYS && device14(r))return;
 if(sig==SIGSYS && socket151(r))return;
 if(sig==SIGSYS && pollfd14(r))return;
 if(sig==SIGSYS && pipe14(r))return;
 if(sig==SIGSYS && vfs(r))return;
 if(sig==SIGSYS&&r[REG_RAX]==0x20000ca&&r[REG_RSI]>=2&&r[REG_RDI]){unsigned *m=(void*)r[REG_RDI];if(m[0]<16&&m[1]<256)__atomic_fetch_add(&trace->mibs17[m[0]][m[1]],1,__ATOMIC_RELAXED);}
 if(sig==SIGSYS&&readlimit20(r)){__atomic_fetch_add(trace->rlim20+(r[REG_RDI]&31),1,__ATOMIC_RELAXED);return;}
 if(sig==SIGSYS&&mib17(r)){trace->answers17++;return;}
 if(sig==SIGSYS&&r[REG_RAX]==0x20000ca&&r[REG_RSI]==2&&r[REG_RDI]&&r[REG_R10]&&!r[REG_R8]&&!r[REG_R9]){unsigned *m=(void*)r[REG_RDI];if(m[0]==6&&m[1]==7){U *len=(void*)r[REG_R10];int err=r[REG_RDX]&&*len<4?12:0;if(!err&&r[REG_RDX])*(unsigned*)r[REG_RDX]=4096;*len=4;r[REG_RAX]=err;r[REG_EFL]=(r[REG_EFL]&~1UL)|!!err;trace->pagequeries++;return;}}
 if(sig==SIGSYS && (psync(r)||cvsync(r)))return;
 if(sig==SIGSYS && locks(r))return;
 if(sig==SIGSYS&&r[REG_RAX]==0x100000e&&!r[REG_RDI]&&(r[REG_RSI]==0x7ff843a07000||r[REG_RSI]==0x7ff943359000)&&r[REG_RDX]==16384&&r[REG_R8]==1){r[REG_RAX]=mprotect((void*)r[REG_RSI],16384,PROT_READ)?2:0;if(!r[REG_RAX])trace->frozen++;return;}
 if(sig==SIGSYS&&r[REG_RAX]==0x100000a&&(r[REG_R10]&0xffffff)==3){r[REG_RAX]=46;return;}
 if(sig==SIGSYS && console14(r))return;
 if(sig==SIGSYS && native_call(r))return;
 if(sig==SIGSYS && protect120(r))return;
 if(sig==SIGSYS && work(r))return;
 if(sig==SIGSYS && (r[REG_RAX]==0x2000004||r[REG_RAX]==0x200018d) && (r[REG_RDI]==2||r[REG_RDI]==1)){U n=r[REG_RDX];if(n>1499-trace->nerr)n=1499-trace->nerr;memcpy(trace->errbuf+trace->nerr,(void*)r[REG_RSI],n);trace->nerr+=n;r[REG_RAX]=r[REG_RDX];r[REG_EFL]&=~1;return;}
 if(sig==SIGSYS && r[REG_RAX]==0x2000150){U info[]={r[REG_RDI],r[REG_RSI],r[REG_RDX],r[REG_R10],r[REG_R8],r[REG_R9]};memcpy(trace->proc,info,sizeof info);}
 if(sig==SIGSYS && r[REG_RAX]==0x2000150 && r[REG_RDI]==2 && r[REG_RSI]==child_pid && r[REG_RDX]==17 && r[REG_R9]==56){memcpy((void*)r[REG_R8],ident,56);r[REG_RAX]=56;r[REG_EFL]&=~1;return;}
 if(sig==SIGSYS && r[REG_RAX]==0x2000005){const char *path=(char*)r[REG_RDI];for(int j=0;j<191;j++)if(!(trace->path[j]=path[j]))break;r[REG_RAX]=2;r[REG_EFL]|=1;return;}
 if(sig==SIGSYS&&switch84(r))return;
 if(sig==SIGSYS&&control20(r))return;
 if(sig==SIGSYS && mach(r))return;
 // Unsupported guest IPC: report unavailable destination, never synthesize success.
 if(sig==SIGSYS&&r[REG_RAX]==0x100002f&&(r[REG_RSI]&3)){
 __atomic_fetch_add(&trace->rejected25,1,__ATOMIC_RELAXED);
 trace->msgid25=(U)r[REG_R8]>>32;
 if((r[REG_RSI]&1)&&(unsigned)r[REG_R10]==0x8103){
  trace->id155=trace->msgid25;trace->length155=(U)r[REG_RDX]>>32;trace->mode155=r[REG_RSI];trace->rejected155++;
 }
 r[REG_RAX]=(r[REG_RSI]&1)?0x10000003:0x10004002;
 return;
 }
 if(sig==SIGSYS && r[REG_RAX]==0x100000c && !r[REG_RDI]){
  U offset=(U)r[REG_RSI]-(U)pages,len=r[REG_RDX];
  if(offset<cursor && len<=cursor-offset){
   if(!(offset&4095))volatile20[offset/4096]=0;
   memset(pages+offset,0,len);U end=offset+len;__atomic_compare_exchange_n((U*)&cursor,&end,offset,0,__ATOMIC_RELEASE,__ATOMIC_RELAXED);
   r[REG_RAX]=0;return;
  }
  trace->foreign16++;r[REG_RAX]=1;return;
 }
 if(sig==SIGSYS && !r[REG_RDI] && ((r[REG_RAX]==0x100000a && (r[REG_R10]&0xffffff)==1) ||
   (r[REG_RAX]==0x100000f && (U)r[REG_R10]<=(1UL<<23) && ((r[REG_R8]&0xffffff)==1||r[REG_R8]==0x3000003) && r[REG_R9]==3))){
  if(r[REG_RAX]==0x100000f){trace->vm[0]=r[REG_RDX];trace->vm[1]=r[REG_R10];trace->vm[2]=r[REG_R8];}
  U mask=r[REG_RAX]==0x100000f?r[REG_R10]:0;
  U len=r[REG_RDX],old=cursor;
  if(len&&len<=sizeof pages&&!(mask&(mask+1))){
   for(;;){
    U base=(((U)pages+old+mask)&~mask)-(U)pages;
    U end=base+((len+4095)&~4095UL);
    if(end>sizeof pages){r[REG_RAX]=3;return;}
    if(__atomic_compare_exchange_n((U*)&cursor,&old,end,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)){
     U peak=__atomic_load_n(&trace->peak,__ATOMIC_RELAXED);
     while(peak<end&&!__atomic_compare_exchange_n(&trace->peak,&peak,end,0,__ATOMIC_RELAXED,__ATOMIC_RELAXED)){}
     volatile20[base/4096]=(r[REG_RAX]==0x100000f&&r[REG_R8]==0x3000003)?((end-base)<<2):0;
     *(U*)r[REG_RSI]=(U)(pages+base);r[REG_RAX]=0;return;
    }
   }
  }
 }
 if(sig==SIGSYS && r[REG_RAX]==0x20001f4){if((U)r[REG_RSI]<=256 && getentropy((void*)r[REG_RDI],r[REG_RSI])==0){r[REG_RAX]=0;r[REG_EFL]&=~1;}else{r[REG_RAX]=5;r[REG_EFL]|=1;}return;}
 if(sig==SIGSYS && r[REG_RAX]==0x2000014){r[REG_RAX]=child_pid;r[REG_EFL]&=~1;return;}
 if(sig==SIGSYS && r[REG_RAX]==0x200017d){r[REG_RAX]=1;r[REG_EFL]|=1;return;}
 if(sig==SIGSYS&&r[REG_RAX]==0x2000061){unsigned j=__atomic_fetch_add(&trace->skt20,1,__ATOMIC_RELAXED);if(j<32){unsigned *s=trace->domains20[j];s[0]=r[REG_RDI];s[1]=r[REG_RSI];s[2]=r[REG_RDX];}}
 if(sig==SIGSYS&&r[REG_RAX]==0x20000c5){unsigned j=__atomic_fetch_add(&trace->bufs20,1,__ATOMIC_RELAXED);if(j<12){unsigned*s=trace->mem20[j];s[0]=!!r[REG_RDI];s[1]=r[REG_RSI];s[2]=r[REG_RDX];s[3]=r[REG_R10];s[4]=r[REG_R8];s[5]=r[REG_R9];}}
 if(sig==SIGSYS && r[REG_RAX]!=0x2000001 && (r[REG_RAX]>>24)==2){unsigned nr=r[REG_RAX]&0xffffff;if(trace->clicked20&&nr<600)__atomic_fetch_add(trace->after20+nr,1,__ATOMIC_RELAXED);if(nr<600)__atomic_fetch_add(trace->uns14+nr,1,__ATOMIC_RELAXED);r[REG_RAX]=78;r[REG_EFL]|=1;return;}
 if(sig==SIGILL && r[REG_RIP]==0x7ff802d9e813){U msg=*(U*)0x7ff843c1eca8;if(msg>r[REG_RSP] && msg-r[REG_RSP]<65536)memcpy(trace->hi_error,(void*)msg,strnlen((void*)msg,767));}
 trace->code85=info->si_code;trace->role85=is_main?1:in_worker?2:native_slot?3:0;trace->arena85=(U)anon_base;
 trace->rip=r[REG_RIP];trace->addr=(U)info->si_addr;trace->sig=sig;
 if(r[REG_RSP]>0x7ff000000000)trace->ret=*(U*)r[REG_RSP];
 trace->rax=r[REG_RAX];trace->rdi=r[REG_RDI];trace->rsi=r[REG_RSI];trace->rsp=r[REG_RSP];
 trace->rdx=r[REG_RDX];trace->r10=r[REG_R10];trace->r8=r[REG_R8];trace->r9=r[REG_R9];
 U fp=r[REG_RBP];for(int i=0;i<16 && fp>=trace->rsp && fp-trace->rsp<16384;i++){trace->stack[i]=((U*)fp)[1];fp=*(U*)fp;}
 _exit(128+sig);
}
static unsigned pressure(void){FILE*f=fopen("/proc/meminfo","r");if(!f)return 0;unsigned long total=0,avail=0;char line[128];while(fgets(line,sizeof line,f)){if(sscanf(line,"MemTotal: %lu",&total))continue;if(sscanf(line,"MemAvailable: %lu",&avail))break;}fclose(f);return !total?0:avail*100<total*3?4:avail*100<total*8?2:1;}
static int trial(int direct){
 trace=mmap(NULL,sizeof *trace,3,MAP_SHARED|MAP_ANONYMOUS,-1,0);
 assert(trace!=MAP_FAILED);
 if(getenv("MUSE_DESK")){observed143=mmap(NULL,sizeof *observed143,3,MAP_SHARED|MAP_ANONYMOUS,-1,0);if(observed143==MAP_FAILED)observed143=NULL;}
 fflush(NULL);
 setup144();setup146();setup150();setup151();init17();
 initlimits20();trace->stress26=getenv("STRESS26")&&!getenv("MUSE_DESK")&&!getenv("MUSE_PROFILE");trace->probe25=!!getenv("MUSE_OFFLINE");
 if(!init24())return 1;
 int fd137=-1;
 unsigned last137=0,ops137=0;
 if(getenv("MUSE_DESK")&&getenv("DEFAULTS137")){
  fd137=atoi(getenv("DEFAULTS137"));
  unsigned char v=0;
  if(pread(fd137,&v,1,0)==1&&v<=2)last137=v;
  trace->on137=1;trace->pref137=last137;
  printf("Defaults137 initial=%u\n",last137);fflush(stdout);
 }
 trace->pressure=pressure();int tick=0;int pid=fork();assert(pid>=0);
 if(!pid){assert(!prctl(PR_SET_PDEATHSIG,SIGKILL));if(getppid()==1)_exit(1);}
 if(!pid){
  close(atoi(getenv("MUSE_TX")));close(atoi(getenv("MUSE_RX")));
  close(atoi(getenv("XREAD")));close(atoi(getenv("XWRITE")));
  close(atoi(getenv("MUSE_CAPTURE")));
  if(getenv("COMPARE154"))close(atoi(getenv("COMPARE154")));
  close(atoi(getenv("NETFD")));
  if(fd24>=0)close(fd24);
  if(fd137>=0)close(fd137);
  for(int i=0;i<LANES27;i++)close(postfd27(i));
  close(atoi(getenv("ENGINEFD")));
  close(atoi(getenv("MUSE_PREVIEW")));
  static char alt[131072];stack_t ss={.ss_sp=alt,.ss_size=sizeof alt};assert(!sigaltstack(&ss,NULL));
  struct sigaction a={.sa_sigaction=fault,.sa_flags=SA_SIGINFO|SA_ONSTACK};
  int signals[]={SIGSEGV,SIGBUS,SIGILL,SIGTRAP,SIGABRT,SIGFPE,SIGSYS,SIGALRM};
  for(int j=0;j<8;j++)assert(!sigaction(signals[j],&a,NULL));
  if(!getenv("MUSE_DESK"))alarm(getenv("MUSE_LONG_TEST")?65:42);
  child_pid=getpid();is_main=1;
  physical_memory=(U)sysconf(_SC_PHYS_PAGES)*sysconf(_SC_PAGESIZE);cores=sysconf(_SC_NPROCESSORS_ONLN);
  secure_exec=getauxval(AT_SECURE)||getuid()!=geteuid()||getgid()!=getegid();
  load_stack();
  uuid_of(NULL,(void*)0x100000000,ident);ident[2]=mono();ident[3]=getppid();ident[4]=(unsigned)ident[2];
  unsigned ids[]={getuid(),geteuid(),getegid(),getuid(),getgid(),getpid(),getsid(0),ident[4]};memcpy(local_ids,ids,sizeof ids);
  unsigned char *comm=place(0x7fffffe00000,4096,3,-1,0);
  memcpy(comm,"commpage 64-bit",15);comm[0x1e]=9;comm[0x22]=1;comm[0x23]=1;comm[0x24]=1;
  comm[0x34]=comm[0x35]=comm[0x36]=comm[0x37]=1;comm[0x4d]=comm[0x4e]=12;
  U t0=mono(),c0=__builtin_ia32_rdtsc();usleep(16000);U t1=mono(),c1=__builtin_ia32_rdtsc();
  *(U*)(comm+0x50)=c1;*(unsigned*)(comm+0x58)=((t1-t0)<<32)/(c1-c0);
  *(U*)(comm+0x60)=t1;*(unsigned*)(comm+0x68)=1;
  assert(!mprotect(comm,4096,1));
  trprepare();large_prepare();images_init();anon_prepare();session_bind();display_setup();attach143();attach152();install144();install_delays();tlv_setup();fflush(stdout);
  static U thread[2048];U *tsd=thread+28;main_pthread=(U)thread;U cookie;assert(getentropy(&cookie,sizeof cookie)==0);*(U*)0x7ff8437c2610=cookie;thread[0]=cookie^(U)thread;
  static int err;tsd[1]=(U)&err;tsd[0]=(U)thread;tsd[3]=((U)getpid()<<2)|3;
  char stackvar[128],cookievar[64],portvar[64];char *apple[]={stackvar,cookievar,portvar,NULL};
  snprintf(stackvar,128,"main_stack=0x%lx,0x%lx,0x0,0x0",(U)hi,(U)hi-(U)lo);snprintf(cookievar,64,"ptr_munge=0x%lx",cookie);snprintf(portvar,64,"th_port=0x%lx",tsd[3]);
  char *numbers=getenv("MUSE_HOST");for(int k=0;k<8;k++)priority_info[k]=atoi(strsep(&numbers,","));
  assert(!syscall(SYS_arch_prctl,0x1001,tsd));
  struct sock_filter rules[]={
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,0),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,SYS_mprotect,0,13),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,32),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,PROT_READ,0,10),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,28),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,0,0,8),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,24),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,0x1b000,0,6),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,20),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,(U)anon_base>>32,0,3),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,16),
   BPF_JUMP(BPF_JMP|BPF_JGE|BPF_K,(unsigned)(U)anon_base,0,1),
   BPF_JUMP(BPF_JMP|BPF_JGT|BPF_K,(unsigned)((U)anon_base+ANON_CAP-0x1b000),0,1),
   BPF_STMT(BPF_RET|BPF_K,SECCOMP_RET_TRAP),
   BPF_STMT(BPF_RET|BPF_K,SECCOMP_RET_ALLOW),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,0),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,SYS_mprotect,0,17),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,32),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,PROT_READ,0,13),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,28),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,0,0,11),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,24),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,16384,0,9),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,20),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,0x7ff8,0,3),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,16),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,0x43a07000,6,5),
   BPF_STMT(BPF_RET|BPF_K,SECCOMP_RET_TRAP),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,0x7ff9,0,3),
   BPF_STMT(BPF_LD|BPF_W|BPF_ABS,16),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,0x43359000,2,1),
   BPF_STMT(BPF_RET|BPF_K,SECCOMP_RET_TRAP),
   BPF_STMT(BPF_RET|BPF_K,SECCOMP_RET_TRAP),
   BPF_STMT(BPF_RET|BPF_K,SECCOMP_RET_ALLOW),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,SYS_futex,5,0),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,SYS_rt_sigprocmask,4,0),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,SYS_getrandom,3,0),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,SYS_rt_sigreturn,2,0),
   BPF_JUMP(BPF_JMP|BPF_JEQ|BPF_K,SYS_exit_group,1,0),
   BPF_STMT(BPF_RET|BPF_K,SECCOMP_RET_TRAP),
   BPF_STMT(BPF_RET|BPF_K,SECCOMP_RET_ALLOW)};
  struct sock_fprog filter={sizeof rules/sizeof rules[0],rules};
  setup_pool(&filter);native_prepare();
  assert(!prctl(PR_SET_SECCOMP,SECCOMP_MODE_FILTER,&filter));
  char *args[]={"/Applications/Muse.app/Contents/MacOS/Muse","-AppleLanguages","(ru, en-GB)","-AppleLocale","ru_RU",NULL},*env[]={"LANG=ru_RU.UTF-8",NULL};
  zone_init();
  static U kern[32]={[5]=(U)pthread_testcancel};*(U**)0x7ff8437c1ee8=kern;
  static char *progname="Muse";*(char**)0x7ff8437b3ed0=progname;*(U*)0x7ff8437c0118=0x7ff8437b3ed0;*(U*)0x7ff8437c0100=0x100000000;
  *(U*)0x7ff8437c1f08=*(U*)0x7ff8437c1f20=4096;
  *(U*)0x7ff8437c1f18=*(U*)0x7ff8437c1f38=4095;
  *(unsigned*)0x7ff8437c1f14=*(unsigned*)0x7ff8437c1f30=12;
  int count=5;char **argv=args,**environp=env;
  *(char***)0x7ff8437b3ec0=env;
  *(int**)0x7ff8437c0120=&count;
  *(char****)0x7ff8437c0150=&argv;
  *(char****)0x7ff8437c00f8=&environp;
  int (*entry)(int,char**,char**,char**)=(void*)0x100b07846;
  dyld_init();
  {trace->phase=6;((void(*)(void*,char**,char**,void*))0x7ff802e898f6)(NULL,env,apple,NULL);}
  if(getenv("SWITCH_TEST84"))_exit(switch_test84());
  if(getenv("POOL_TEST"))_exit(selftest());
  if(*(U*)0x7ff8437bda68==~0UL)((int(*)(U*,void*))0x7ff802e8a0e4)((U*)0x7ff8437bda68,NULL);
  trace->phase=5;((void(*)(void))0x7ff802d40d61)();((void(*)(void))0x7ff802e44d5c)();((void(*)(void))0x7ff802ddc41d)();
  if(direct!=1){trace->phase=1;((void(*)(void))0x7ff802a23000)();if(direct==2){trace->phase=4;((void(*)(void))0x7ff802d0508b)();((void(*)(void**))0x7ff802b48310)(NULL);}trace->phase=3;((void(*)(void))0x7ff802ecf556)();load_image("CoreFoundation");load_image("Foundation");load_image("AppKit");session_register();}trace->phase=2;
  original=((Pre(*)(Pre))0x7ff802a2b684)(inspect_exception);
  swift14();idle13();probe_app();probe_ca();probe_web();monitor_services();jobs10();
  if(source144)install145();
  if(getenv("TEST145"))_exit(test145());
  if(getenv("TEST144"))_exit(test144());
  int rc=entry(count,args,env,args);
  _exit(rc);
 }
 int status;
 start27();
 int closed23=0;signal(SIGPIPE,SIG_IGN);struct pollfd displayfd={atoi(getenv("XREAD")),POLLIN,0};
 while(waitpid(pid,&status,WNOHANG)==0){
 if(!(tick%100)){report143();report152();report153();report154();report144();
 static unsigned old155,port155;
 if(old155!=trace->rejected155||port155!=trace->port155){
  old155=trace->rejected155;port155=trace->port155;
  printf("Native155 unsupported=%u id=%x size=%u agentReply=%u\n",old155,trace->id155,trace->length155,port155);fflush(stdout);
 }report145();
 static unsigned old152[19];
 for(int k=0;k<19;k++){
  unsigned v=k<11?trace->ops152[k]:trace->lookup152[k-11];
  if(v!=old152[k]){
   old152[k]=v;
   printf("Native152 %s=%u count=%u\n",k<11?"operation":"lookup",k<11?(unsigned[]){362,363,369,135,90,93,230,98,447,133,104}[k]:k-11,v);fflush(stdout);
  }
 }
 static unsigned pos151;
 while(pos151<64&&trace->ops151[pos151]){
  unsigned rec=trace->ops151[pos151++];
  printf("Native151 syscall=%u option=%u errno=%u\n",rec&1023,rec>>18,(rec>>10)&255);fflush(stdout);
 }
 static unsigned old151[8];unsigned cur151[8];
 for(int k=0;k<8;k++)cur151[k]=trace->net151[k];
 if(memcmp(old151,cur151,sizeof cur151)){
  memcpy(old151,cur151,sizeof cur151);
  printf("Native151 opened=%u connecting=%u connected=%u closed=%u\n",cur151[0],cur151[1],cur151[2],cur151[5]);
  printf("Native151 sent=%u received=%u failedOp=%u error=%u\n",cur151[3],cur151[4],cur151[6],cur151[7]);fflush(stdout);
 }
 static unsigned lastLookup150[10],printed150;
 for(unsigned k=0;k<10;k++){
  unsigned v=trace->lookup150[k];
  if(v!=lastLookup150[k]){
   printf("Native150 lookupClass=%u count=%u\n",k,v);lastLookup150[k]=v;fflush(stdout);
  }
 }
 while(printed150<32&&printed150<trace->skt20){
  unsigned *args=trace->domains20[printed150];
  if(!args[0])break;
  printf("Native150 family=%u type=%u protocol=%u\n",args[0],args[1],args[2]);fflush(stdout);
  printed150++;
 }
 static unsigned last150[10];
 unsigned now150[]={trace->counts14[9],trace->counts14[13],trace->counts14[14],trace->counts14[15],trace->skt20,trace->uns14[98],trace->status16,trace->paths16,trace->slots14,trace->uns14[92]};
 if(memcmp(last150,now150,sizeof now150)){
  memcpy(last150,now150,sizeof now150);
  printf("Native150 resolve=%u interfaces=%u connect=%u socket=%u\n",now150[0],now150[1],now150[2],now150[3]);
  printf("Native150 socketCalls=%u connectCalls=%u path=%u queries=%u\n",now150[4],now150[5],now150[6],now150[7]);
  printf("Native150 imports=%x fdFlags=%u\n",now150[8],now150[9]);fflush(stdout);
 }
 static unsigned old149[7];
 unsigned cur149[7];
 for(int k=0;k<7;k++)cur149[k]=trace->init149[k];
 if(memcmp(old149,cur149,sizeof cur149)){
  memcpy(old149,cur149,sizeof cur149);
  printf("Native149 init=%u queued=%u busy=%u oversize=%u\n",cur149[0],cur149[1],cur149[2],cur149[3]);
  printf("Native149 returned=%u errors=%u early=%u\n",cur149[4],cur149[5],cur149[6]);fflush(stdout);
 }
 static unsigned old148[5];
 unsigned cur148[]={trace->lifecycle148[0],trace->lifecycle148[1],trace->lifecycle148[2],
 __atomic_load_n(&trace->request16[3],__ATOMIC_RELAXED)+__atomic_load_n(&trace->request16[4],__ATOMIC_RELAXED),trace->requestMask16&24};
 if(memcmp(cur148,old148,sizeof cur148)){
  memcpy(old148,cur148,sizeof cur148);
  printf("Native148 surface=%u pendingEvents=%u ended=%u wsTasks=%u/%u\n",cur148[0],cur148[1],cur148[2],cur148[3],cur148[4]);fflush(stdout);
 }}
 if(poll(&displayfd,1,0)>0&&(displayfd.revents&(POLLHUP|POLLERR))){trace->online=0;if(getenv("MUSE_DESK")){closed23=1;kill(pid,SIGKILL);while(waitpid(pid,&status,0)<0&&errno==EINTR){}break;}}
 if(trace->embed==2&&trace->jindex!=trace->jsend){
 unsigned j=trace->jindex%32,n=trace->jslen[j],offset=trace->joffset;
 if(n<=sizeof trace->jsout[j]&&offset<n){
 int count=send(atoi(getenv("ENGINEFD")),trace->jsout[j]+offset,n-offset,MSG_NOSIGNAL|MSG_DONTWAIT);
 if(count>0){trace->joffset+=count;if(trace->joffset==n){memset(trace->jsout[j],0,n);trace->jindex++;trace->joffset=0;}}
 }
 }
 if(trace->embed==2&&(unsigned)(trace->received10-trace->read10)<32){
 unsigned n=0,k=trace->received10%32;int fd=atoi(getenv("ENGINEFD"));
 if(recv(fd,&n,4,MSG_PEEK|MSG_DONTWAIT)==4&&n&&n<=16384){
 unsigned char tmp[16388];
 if(recv(fd,tmp,n+4,MSG_DONTWAIT|MSG_PEEK)==n+4&&recv(fd,tmp,n+4,MSG_DONTWAIT)==n+4){
 memcpy(trace->packets[k],tmp+4,n);trace->lengths[k]=n;trace->received10++;
 }
 }
 }
 if(trace->embed==1){unsigned len=trace->scriptbytes;int fd=atoi(getenv("ENGINEFD"));if(len<=sizeof trace->scriptdata&&send(fd,trace->documentURL,2048,MSG_NOSIGNAL)==2048&&send(fd,&len,4,MSG_NOSIGNAL)==4&&(!len||send(fd,trace->scriptdata,len,MSG_NOSIGNAL)==len))trace->embed=2;else trace->embed=3;memset(trace->scriptdata,0,sizeof trace->scriptdata);}

 if(trace->commit24==1)commit24();
 if(fd137>=0){
  unsigned op=__atomic_load_n(&trace->ops137,__ATOMIC_RELAXED),v=__atomic_load_n(&trace->pref137,__ATOMIC_ACQUIRE);
  if(op!=ops137){printf("Defaults137 events=%u\n",op);fflush(stdout);ops137=op;}
  if(v!=last137&&v<=2){
   unsigned char byte=v;
   int ok=pwrite(fd137,&byte,1,0)==1&&fsync(fd137)==0;
   printf("Defaults137 saved=%d value=%u\n",ok,v);fflush(stdout);last137=v;
  }
 }

 if(trace->ready9)present9(displayfd.fd,atoi(getenv("XWRITE")));
 if(trace->create){unsigned id=0;if(trace->online&&write(atoi(getenv("XWRITE")),"W\n",2)==2&&poll(&displayfd,1,500)>0&&read(displayfd.fd,&id,4)==4)trace->winid=id;else trace->winid=0;trace->create=0;}
 if(++tick%100==0){trace->pressure=pressure();}if(trace->cmd){char c=trace->cmd,ans=0;if(c=='B'|| (c>=48&&c<=55)){ans=exchange153(atoi(getenv("MUSE_TX")),atoi(getenv("MUSE_RX")),c,3500);}if(c=='7')trace->port155=ans=='N'?1:ans=='Y'?2:3;trace->reply=ans;trace->cmd=0;printf("broker %d -> %d\n",c,ans);}usleep(1000);}
 report145();
 stop27();
 printf("POST capacity errors=%u\n",trace->full27);
 for(unsigned i=0;i<trace->nm&&i<128;i++){U*l=trace->log[i];printf("ipc %lx %lx %lx %lx %lx %lx\n",l[0],l[1],l[2],l[3],l[4],l[5]);}
 for(int z=0;z<12;z++){printf("%lx ",trace->vm[z]);}puts("");
 for(int j=0;j<64;j++)if(*trace->missing[j])printf("missing %.239s\n",trace->missing[j]);
 printf("ktimers=%u\n",trace->ktimers);
 printf("display calls=%u\n",trace->screen);
 printf("polls=%u deliveries=%u timers=%u\n",trace->polls,trace->deliveries,trace->fires);
 printf("suspend=%u resume=%u\n",trace->suspends,trace->resumes);
 printf("X11 backing bitmaps=%u\n",trace->bitmaps);
 printf("CAContext bound=%u cid=%x calls=%u fallback=%u local=%u\n",trace->bound,trace->ccid,trace->ca,trace->fallback,trace->local);
 for(int i=0;i<128;i++)if(trace->tree[i][0])printf("View %d %.0fx%.0f %.2f %u %.127s\n",i,trace->dims[i].w,trace->dims[i].h,trace->alpha[i],trace->hide[i],trace->tree[i]);
 printf("Views=%u layers=%u passes=%u\n",trace->subviews,trace->layers,trace->frames);
 printf("X11 blank=%u shown=%u\n",trace->blank,trace->shown);
 for(unsigned i=0;i<trace->nt10&&i<20;i++){U*v=trace->timers10[i];printf("Deadline %lx %lx %lx %lx %lx %lu %lu\n",v[0],v[1],v[2],v[3],v[4],v[5],v[6]);}
 printf("Session state=%d error=%d method=%d body=%d query=%d completion=%d\n",trace->state10,trace->error10,trace->method,trace->hasbody,trace->hasquery,trace->hasblock);
 printf("HTTPS callbacks=%u state=%u status=%u bytes=%u\n",trace->callbacks,trace->net10,trace->status10,trace->size10);
 printf("Task count=%u domain=%.127s\n",trace->tasks,trace->domain);
 printf("Initial enumeration=%u\n",trace->enumerated);
 printf("Services mask=%x telemetrySkipped=%u ",trace->serviceMask,trace->skipped);for(int j=0;j<8;j++)printf("%u ",trace->services[j]);puts("");
 printf("IPC deferred=%u\n",trace->deferred);
 printf("Task unsupported=%u\n",trace->unknownTask);
 printf("Response headers=%u\n",trace->headers11);
 printf("Index batches=%u ended=%u\n",trace->batches13,trace->ended13);
 for(unsigned i=0;i<trace->miss13&&i<32;i++)printf("Unresolved %.79s\n",trace->missing13[i]);
 printf("First message bodyReads=%u jobs=%u queue=%u\n",trace->readyBody13,trace->readyJobs13,trace->readyQueue13);
 printf("Unimplemented");for(int i=0;i<600;i++)if(trace->uns14[i])printf(" %d=%u",i,trace->uns14[i]);puts("");
 printf("Stacks");for(int i=0;i<24;i++)if(trace->stack14[i])printf(" %lx",trace->stack14[i]);puts("");
 printf("Random device reads=%u\n",trace->random14);
 printf("Heap bytes=%lu reused=%lu failed=%lu\n",trace->used14,trace->reuse14,trace->fail14);
 for(unsigned i=0;i<trace->nok21&&i<128;i++)printf("Store op=%d frame=%d status=%d flags=%x\n",trace->diag21[i].op,trace->diag21[i].tick21,trace->diag21[i].status,trace->diag21[i].flags);
 printf("Flags POST %x\n",trace->present22);
 printf("Post config=%u seen=%u body=%u stream=%u\n",trace->cfg22,trace->seen22,trace->body22,trace->stream22);
 printf("Unavailable IPC count=%u last=%u\n",trace->rejected25,trace->msgid25);
 for(unsigned i=0;i<7;i++)if(trace->switches84[i])printf("Mach switch mode=%u count=%lu\n",i,trace->switches84[i]);
 describe85(trace->sig,trace->rip,trace->addr,trace->rdi,trace->code85,trace->role85,trace->arena85);
 printf("Vault active=%u restored=%u commits=%u failed=%u\n",trace->enabled24,trace->loaded24,trace->saved24,trace->failed24);
 printf("Group checks=%x\n",trace->grouped21);
 printf("Lookup %u %u %d manager=%u mask=%x bits=%x\n",trace->item15,trace->got15,trace->rc15,trace->class15,trace->known15,trace->bits15);
 printf("Keys flags=%x\n",trace->keys15);
 for(unsigned k=0;k<trace->nstage16;k++){unsigned *s=trace->stages16[k];printf("Startup frame=%u flags=%x tasks=%u queries=%u\n",s[0],s[1],s[2],s[3]);}
 for(int i=0;i<16;i++)for(int j=0;j<256;j++)if(trace->mibs17[i][j])printf("MIB %d.%d %u\n",i,j,trace->mibs17[i][j]);
 printf("Sysctl replies=%u\n",trace->answers17);
 for(unsigned j=0;j<trace->num19;j++)printf("Locale %u %u %u\n",trace->labels19[j][0],trace->labels19[j][1],trace->labels19[j][2]);
 printf("Transport calls resolve=%u dns=%u dnsfd=%u dnsprocess=%u ifaddrs=%u connect=%u socket=%u interfaces=%u uses=%u hostid=%u\n",trace->counts14[9],trace->counts14[10],trace->counts14[11],trace->counts14[12],trace->counts14[13],trace->counts14[14],trace->counts14[15],trace->counts14[16],trace->counts14[17],trace->counts14[18]);
 printf("Labels rendered=%u\n",trace->draw19);
 printf("Metadata replies=%u unsupported=%u resize=%u\n",trace->nattr18,trace->attrfail18,trace->truncate18);
 for(unsigned j=0;j<trace->skt20&&j<32;j++){unsigned*s=trace->domains20[j];printf("SocketRequest %u %u %u\n",s[0],s[1],s[2]);}
 for(unsigned j=0;j<trace->bufs20&&j<12;j++){unsigned*s=trace->mem20[j];printf("Mapping %u %u %u %x %x %u\n",s[0],s[1],s[2],s[3],s[4],s[5]);}
 printf("Screens welcome=%u login=%u\n",trace->welcome20,trace->login20);
 printf("Volatile operations=%u\n",trace->controls20);
 printf("File locks=%u unlocks=%u\n",trace->locks20,trace->unlocks20);
 for(unsigned j=0;j<trace->nlock20;j++)printf("LockOp %u %x %u\n",trace->oplock20[j][0],trace->oplock20[j][1],trace->oplock20[j][2]);
 printf("Retry frame=%u errors=%u\n",trace->clicked20,trace->nerrors20);
 for(unsigned j=0;j<trace->nerrors20&&j<512;j++)printf("SwiftError %u %.119s\n",trace->errframes20[j],trace->types20[j]);
 for(int j=0;j<600;j++)if(trace->after20[j])printf("AfterClick %d %u\n",j,trace->after20[j]);
 for(int j=0;j<32;j++)if(trace->rlim20[j])printf("RLimit %d %u\n",j,trace->rlim20[j]);
 for(unsigned j=0;j<128;j++)if(trace->tree[j][0])printf("Position %u %.1f %.1f\n",j,trace->dims[j].x,trace->dims[j].y);
 printf("Button clicks=%u\n",trace->clicks16);
 printf("Profile mutations=%u\n",trace->move16);
 printf("VM release pages=%u reuse=%u outside=%u\n",trace->freePages16,trace->reusePages16,trace->foreign16);
 printf("Cooperative deliveries=%u\n",trace->coop16);
 for(int i=0;i<32&&i<trace->request16[7];i++)printf("Outbound tick=%u domain=%u verb=%u state=%d error=%d http=%d\n",trace->out21[i].tick,trace->out21[i].domain,trace->out21[i].verb,trace->out21[i].state,trace->out21[i].error,trace->out21[i].http);
 printf("Session methods=%x",trace->requestMask16);for(int i=0;i<8;i++)printf(" %u",trace->request16[i]);puts("");
 printf("Network handlers=%u queries=%u status=%u cancel=%u parallel=%u switches=%u %u %u %u\n",trace->handlers16,trace->paths16,trace->status16,trace->cancel16,trace->parallel16,trace->counts14[5+0],trace->counts14[5+1],trace->counts14[5+2],trace->counts14[5+3]);
 printf("Delegate methods=%x",trace->delegate15);for(int i=0;i<4;i++)printf(" %u/%u",trace->sent15[i],trace->back15[i]);puts("");
 printf("Profile checks=%x\n",trace->test15);
 printf("Visibility %u %u %u updates=%u %u\n",trace->notes13[5],trace->notes13[6],trace->notes13[7],trace->notes13[8],trace->notes13[9]);
 printf("Presentation %u empty=%u writes=%u\n",trace->presentation15,trace->empty15,trace->write15);
 printf("Ports allocated=%u\n",trace->nports14);
 printf("Guest poll=%u\n",trace->poll14);
 printf("Pipes created=%u reads=%u writes=%u\n",trace->pipes14,trace->reads14,trace->writes14);
 printf("Delayed main=%u global=%u early=%u\n",trace->native14[0],trace->native14[1],trace->early14);
 printf("Tasks imports=%x create=%u switch=%u future=%u monitor=%u path=%u\n",trace->slots14,trace->counts14[0],trace->counts14[1],trace->counts14[2],trace->counts14[3],trace->counts14[4]);
 printf("Scheduler %u %u %u %u states=%u\n",trace->q14[0],trace->q14[1],trace->q14[2],trace->q14[3],trace->n14);for(unsigned t=0;t<trace->n14&&t<512;t++)printf("Browser flags=%x\n",trace->flags14[t]);
 printf("Idle slots=%u queries=%u\n",trace->idleSlots13,trace->elapsed13);
 printf("Will finish=%u\n",trace->notes13[4]);
 printf("Events attempt=%x returned=%x\n",trace->attempt13,trace->return13);
 printf("Lifecycle observer=%u launch=%u active=%u key=%u main=%u queue=%u,%u,%u swift=%u\n",trace->watch13,trace->notes13[0],trace->notes13[1],trace->notes13[2],trace->notes13[3],trace->main13[0],trace->main13[1],trace->main13[2],trace->submitted13);
 printf("Protocol started=%u stopped=%u\n",trace->started13,trace->stopped13);
 printf("Attached mask=%u\n",trace->attached13);
 printf("Progress value=%u reads=%u kvo=%u mainHook=%u\n",trace->progress13,trace->reads13,trace->kvo13,trace->mainhook13);
 printf("Profile dirs=%u files=%u written=%u\n",trace->dirs12,trace->files12,trace->writes12);
 printf("Activation=%x x11=%x\n",trace->win11,trace->xstate11);
 printf("Timing sleep=%u woke=%u deadlines=%u clock=%lu sec=%lu now=%lu views=%u/%u\n",trace->sleep11,trace->woke11,trace->dead11,trace->clock11,trace->sec11,trace->now11,trace->init11,trace->finish11);
 printf("Page URL reads=%u loading=%u\n",trace->urlReads,trace->loadingReads);
 printf("Navigation events=%x returned=%x\n",trace->navEvents,trace->navReturned);
 printf("Thread flavor=%u jsdone=%u\n",trace->threadFlavor,trace->jsdone);
 printf("Motion28 samples=%u maxLayers=%u maxKeys=%u visible=%u fast=%u idle=%u\n",trace->samples28,trace->nodes28,trace->keys28,trace->shown28,trace->fast28,trace->slow28);
 printf("Stress26 issued=%u passed=%u\n",trace->issued26,trace->passed26);
 printf("Bridge full=%u\n",trace->busy26);
 printf("JS pending=%u sent=%u blocks=%u\n",trace->jsend,trace->jindex,trace->callback10);
 printf("FrameInfo main=%u view=%u request=%u origin=%u frame=%u body=%u scheme=%u eval=%u,%u,%u\n",trace->framecalls[0],trace->framecalls[1],trace->framecalls[2],trace->framecalls[3],trace->framecalls[4],trace->framecalls[5],trace->basescheme,trace->evalcalls[0],trace->evalcalls[1],trace->evalcalls[2]);
 printf("Relay registrations=%u handler=%u received=%u read=%u called=%u done=%u\n",trace->registrations,trace->handler10,trace->received10,trace->read10,trace->called10,trace->done10);
 printf("Engine state=%u scripts=%u bytes=%u\n",trace->embed,trace->scripts,trace->scriptbytes);
 printf("HTML length=%u base=%u navigation=%u\n",trace->htmlsize,trace->baseurl,trace->loaded10);
 printf("Swift main=%u global=%u afterNetwork=%u,%u completionReturned=%u qos=%x\n",trace->mainjobs,trace->globaljobs,trace->postmain,trace->postglobal,trace->completed,trace->qos);
 printf("Input timeouts=%u mouse=%u keys=%u\n",trace->timeouts,trace->mouse,trace->keys);
 printf("Queues drained=%u async=%u delayed=%u forced=%u\n",trace->drained,trace->async,trace->delayed,trace->forced);
 printf("WebKit mask=%x requests=%u html=%u file=%u reload=%u delegates=%u\n",trace->webmask,trace->web[0],trace->web[1],trace->web[2],trace->web[3],trace->web[4]);
 printf("Frame %ux%u stage=%u\n",trace->width,trace->height,trace->rendered);
 if(trace->rendered>=2&&trace->width<=2048&&trace->height<=1536){FILE*fp=fdopen(atoi(getenv("MUSE_CAPTURE")),"wb");if(fp){fwrite(trace->pixels,4,trace->width*trace->height,fp);fclose(fp);}}
 printf("CoreUI ro=%u\n",trace->ro);
 printf("X11 opaque=%u window=%x device=%u\n",trace->opaque,trace->winid,trace->device);
 printf("X11 port valid=%u events=%u\n",trace->valid,trace->evport);
 printf("AppKit windows=%u reopen=%u after=%u\n",trace->nwin,trace->reopen,trace->after);
 printf("AppKit hooks=%x ",trace->installed);for(int i=0;i<8;i++)printf("%u/%u ",trace->hooks[i],trace->done[i]);puts("");
 printf("SLS null IDs=%u\n",trace->zero_cid);
 printf("SLS imports=%u main=%u thread=%u connect=%u new=%u order=%u add=%u bind=%u\n",trace->windows[7],trace->windows[0],trace->windows[1],trace->windows[2],trace->windows[3],trace->windows[4],trace->windows[5],trace->windows[6]);
 for(int i=1;i<5;i++)printf("worker %d op=%lx lock=%lx ticket=%lx state=%lx\n",i,trace->workerop[i],trace->args[i][0],trace->args[i][1],trace->args[i][2]);
 printf("arena peak=%lu\n",trace->peak);
 printf("Wait mode=%lx ticket=%lx unlock=%lx old=%lx owner=%lx loops=%lu\n",trace->wait13[0],trace->wait13[1],trace->wait13[2],trace->wait13[3],trace->wait13[4],trace->wait13[5]);
 printf("main %lx %lu ",trace->mainop,trace->maincnt);for(int i=0;i<12;i++){printf("%lx ",trace->mainstack[i]);}puts("");
 printf("frozen=%u\n",trace->frozen);
 printf("large=%u\n",trace->big);
 printf("finished=%u\n",trace->exited);
 printf("native=%u\n",trace->native);
 printf("jsc=%u\n",trace->jsc);
 printf("pagequeries=%u\n",trace->pagequeries);
 printf("semaphores=%u\n",trace->nsem);
 printf("syncs=%u\n",trace->syncs);
 printf("trampolines=%u\n",trace->trmaps);
 printf("copies=%u\n",trace->copies);printf("anonymous=%lu\n",trace->anonymous);
 printf("PID ASN=%u queries=%u\n",trace->asn,trace->info_count);
 printf("SkyLight null destination count=%u\n",trace->ws);
 printf("VFS calls=%u read=%u maps=%u\n",trace->nv,trace->nread,trace->nmaps);for(unsigned i=0;i<trace->nv && i<4096;i++)printf("file %d %d %.223s\n",trace->ops[i],trace->hit[i],trace->paths[i]);
 for(unsigned k=0;k<24&&trace->exc[k];k++)printf("exc %lx\n",trace->exc[k]);
 if(trace->hi_error[0])printf("HIServices: %.767s\n",trace->hi_error);
 printf("Audio queries=%u stderrBytes=%u\n",trace->audio13,(unsigned)trace->nerr);for(unsigned t=0;t<trace->nerr&&t<1499;t++)if(!trace->errbuf[t])trace->errbuf[t]=10;
 printf("Exceptions=%u\n",trace->exceptions13);
 printf("guest stderr: %.1499s\n",trace->errbuf);
 for(unsigned z=0;z<trace->nev && z<10;z++){printf("event ");for(int j=0;j<10;j++)printf("%lx ",trace->eventlog[z*10+j]);puts("");}
 printf("ctl %lx %lx %lx %lx\n",trace->ctl[0],trace->ctl[1],trace->ctl[2],trace->ctl[3]);
 printf("banks=%u ",trace->banks);printf("tid=%u tsd=%u open=%u setup=%u op=%x runs=%u returned=%u\n",trace->worker_tid,trace->offset,trace->opened,trace->setup,trace->last_op,trace->runs,trace->returns);
 printf("bsdthread_register thread=%lx worker=%lx size=%lu\n",trace->bsd[0],trace->bsd[1],trace->bsd[2]);
 printf("open=%.191s\n",trace->path);printf("stage=%s\n",((const char*[]){"start","objc","Muse LC_MAIN","CoreFoundation","XPC","C++","pthread"})[trace->phase]);
 for(int i=0;i<16;i++)printf("%lx ",trace->stack[i]);
 puts("");for(int i=0;i<16;i++)printf("%lx ",trace->calls[i]);puts("");
 printf("proc %lu %lu %lu %lu %lx %lu\n",trace->proc[0],trace->proc[1],trace->proc[2],trace->proc[3],trace->proc[4],trace->proc[5]);
 printf("return=%lx\n",trace->ret);
 printf("rdx=%lx r10=%lx r8=%lx r9=%lx\n",trace->rdx,trace->r10,trace->r8,trace->r9);
 printf("%s status=%x signal=%d rip=%lx address=%lx rax=%lx rdi=%lx rsi=%lx rsp=%lx\n",getenv("POOL_TEST")?"pool selftest":direct==2?"Muse trial":direct?"LC_MAIN":"objc bootstrap",status,trace->sig,trace->rip,trace->addr,trace->rax,trace->rdi,trace->rsi,trace->rsp);
 if(closed23){printf("Window closed frames=%u\n",trace->frames);return 0;}return status?1:0;
}
