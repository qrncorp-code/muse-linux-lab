#include <stdatomic.h>
static unsigned char *anon_base;
#define ANON_CAP (1UL<<30)
#define NP16 (ANON_CAP/4096)
// 0 unused, 1 live, 2 reusable, 3 permanently read-only. Only the guest arena.
static unsigned char pages16[NP16];
static unsigned hint16,top16;
static atomic_flag lock16=ATOMIC_FLAG_INIT;
static void enter16(void){while(atomic_flag_test_and_set(&lock16))__asm__ volatile("pause");}
static void leave16(void){atomic_flag_clear(&lock16);}
static void anon_prepare(void){
 anon_base=mmap(NULL,ANON_CAP,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0);
 assert(anon_base!=MAP_FAILED);
}
static int owned16(unsigned off,unsigned count){
 if(off>=top16||count>top16-off)return 0;
 for(unsigned i=0;i<count;i++)if(pages16[off+i]!=1)return 0;
 return 1;
}
static int anon_map(greg_t*r){
 U op=r[REG_RAX],size=r[REG_RSI],a=r[REG_RDI],flags=r[REG_R10];
 if(op==0x20000c5&&!a&&r[REG_RDX]==3&&((flags&0xffff)==0x1002||(flags==0x41001&&r[REG_R8]==0x4b000002))&&!r[REG_R9]){
 if(!size||size>ANON_CAP)return 0;
 unsigned n=(size+4095)/4096,run=0;
 enter16();
 for(unsigned j=hint16;j<NP16;j++){
 run=(pages16[j]==1||pages16[j]>=3)?0:run+1;
 if(run<n)continue;
 unsigned start=j+1-n;
 for(unsigned i=start;i<=j;i++){
 if(pages16[i]==2){memset(anon_base+4096UL*i,0,4096);trace->reusePages16++;}
 pages16[i]=1;
 }
 if(start==hint16)hint16=j+1;
 if(j>=top16)top16=j+1;
 trace->anonymous=4096UL*top16;leave16();
 r[REG_RAX]=(U)anon_base+4096UL*start;r[REG_EFL]&=~1;return 1;
 }
 leave16();r[REG_RAX]=12;r[REG_EFL]|=1;return 1;
 }
 int mach=op==0x100000c&&!a;
 if(mach||op==0x2000049){
 U off=(mach?size:a)-(U)anon_base,len=mach?r[REG_RDX]:size;
 if(off>=ANON_CAP)return 0;
 int ok=0;
 if(!(off&4095)&&len&&len<=ANON_CAP-off){
 unsigned base=off/4096,n=(len+4095)/4096;
 enter16();
 int live120=1;
 for(unsigned j=base;j<base+n;j++)if(pages16[j]!=1&&pages16[j]!=4&&pages16[j]!=5){live120=0;break;}
 if(live120&&(owned16(base,n)||!mprotect(anon_base+off,4096UL*n,PROT_READ|PROT_WRITE))){
 memset(pages16+base,2,n);if(base<hint16)hint16=base;
 trace->freePages16+=n;ok=1;
 }
 leave16();
 }
 r[REG_RAX]=ok?0:(mach?1:22);
 if(!mach){if(ok)r[REG_EFL]&=~1;else r[REG_EFL]|=1;}
 return 1;
 }
 return 0;
}
