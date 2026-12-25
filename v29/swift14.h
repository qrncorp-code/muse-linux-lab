#include "errors20.h"
#include "watch16.h"
#include "async15.h"
// Pass through the Swift calling convention unchanged. Only count entries.
static unsigned *counts14 __attribute__((used));
#define COUNT14(name,index,addr) __attribute__((naked)) static void name(void){__asm__("mov counts14(%rip),%r11; lock incl " #index "(%r11); movabs $" #addr ",%r11; jmp *%r11");}
COUNT14(create14,0,0x7ffe0c03ed70)
__attribute__((naked)) static void switch14(void){
 __asm__("mov counts14(%rip),%r11; lock incl 4(%r11); test %rsi,%rsi; jnz 1f; lock incl 20(%r11); jmp 4f;"
 "1: push %rax; movabs $0x7ff8437ba780,%rax; cmp %rax,%rsi; pop %rax; jne 2f; lock incl 24(%r11); jmp 4f;"
 "2: test %rdx,%rdx; jnz 3f; lock incl 28(%r11); jmp 4f; 3: lock incl 32(%r11);"
 "4: movabs $0x7ffe0c03af20,%r11; jmp *%r11");
}
COUNT14(wait14,8,0x7ffe0c03fa80)
COUNT14(monitor14,12,0x7ff80b1388a0)
COUNT14(path14,16,0x7ff80c0d2b50)
#include "resolver150.h"
static int resolve19(const char *host,const char *service,const void *hints,void **out){
 __atomic_fetch_add(counts14+9,1,__ATOMIC_RELAXED);
 unsigned kind=0;int idx=index150(host);
 if(host){
  if(idx>=0)kind=1;
  else if(!strcmp(host,"api.muse.ai")||!strcmp(host,"hatch-api.meta.ai")||!strcmp(host,"muse.ai"))kind=2;
  else if(strspn(host,"0123456789.:abcdefABCDEF")!=strlen(host))kind=3;
 }
 int (*resolve)(const char*,const char*,const void*,void**)=(void*)0x7ff802ea438c;
 char address[48]={0};
 if(out&&address150(idx,hints,address)){
  int result=resolve(address,service,hints,out);
  trace->lookup150[8+(result!=0)]++;
  if(!result)return 0;
 }
 if(idx>=0){
  int h[2]={0};if(hints)memcpy(h,hints,sizeof h);
  trace->lookup152[(h[0]&4)?0:(h[0]&2)?1:h[1]==30?2:h[1]==2?3:4]++;
 }
 int rc=resolve(host,service,hints,out);
 trace->lookup150[2*kind+(rc!=0)]++;
 return rc;
}
COUNT14(dns19,40,0x7ff812e9e6a8)
COUNT14(dnsfd19,44,0x7ff812e9e7eb)
COUNT14(dnsprocess19,48,0x7ff812e9e874)
COUNT14(ifaddrs19,52,0x7ff802ea5dce)
COUNT14(connect19,56,0x7ff802e4e238)
COUNT14(socket19,60,0x7ff802e4de74)
COUNT14(interfaces19,64,0x7ff80c1b9bd0)
COUNT14(uses19,68,0x7ff80c1ab0b0)
COUNT14(hostid19,72,0x7ff802e4f131)
static void swift14(void){
 ru19=find12("/Applications/Muse.app/Contents/Resources/ru.lproj/fbt_language_pack.bin");
 managerClass15=((U(*)(const char*))0x7ff802a2ca26)("Endo.AuthManager");
 counts14=trace->counts14;
 U pairs[][2]={{0x7ffe0c03ed70,(U)create14},{0x7ffe0c03af20,(U)switch14},{0x7ffe0c03fa80,(U)wait14},{0x7ff80b1388a0,(U)monitor14},{0x7ff80c0d2b50,(U)path14},{0x7ff8064cf711,(U)add15},{0x7ff8064d005b,(U)update15},{0x7ff8064d17fd,(U)delete15},{0x7ff8064cd38a,(U)item15},{0x7ff816ab4820,(U)alloc15},{0x7ff80c18d460,(U)pathstatus16},{0x7ff80c0d1cf0,(U)handler16},{0x7ff80c0d2ef0,(U)cancel16},{0x7ff8049c5170,(U)from19},{0x7ff8049c5530,(U)to19},{0x7ff802ea438c,(U)resolve19},{0x7ff812e9e6a8,(U)dns19},{0x7ff812e9e7eb,(U)dnsfd19},{0x7ff812e9e874,(U)dnsprocess19},{0x7ff802ea5dce,(U)ifaddrs19},{0x7ff802e4e238,(U)connect19},{0x7ff802e4de74,(U)socket19},{0x7ff80c1b9bd0,(U)interfaces19},{0x7ff80c1ab0b0,(U)uses19},{0x7ff802e4f131,(U)hostid19},{0x7ff816ad0fd0,(U)error20}};
 for(U p=0x10494d000;p<0x104baa000;p+=8)
 for(unsigned i=0;i<sizeof pairs/sizeof pairs[0];i++)if(*(U*)p==pairs[i][0]){*(U*)p=pairs[i][1];trace->slots14|=1<<i;}
}
