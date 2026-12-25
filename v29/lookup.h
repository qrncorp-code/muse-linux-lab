#include "negative155.h"
static int request155(int cmd){
 static atomic_flag busy=ATOMIC_FLAG_INIT;
 if(atomic_flag_test_and_set(&busy))return 'E';
 trace->cmd=cmd;
 while(trace->cmd)__asm__ volatile("pause");
 int reply=trace->reply;
 atomic_flag_clear(&busy);
 return reply;
}
static int lookup(greg_t *r){
 unsigned *m=(unsigned*)r[REG_RDI];U n=(U)r[REG_RDX]>>32;
 if(r[REG_RSI]&0x100000000UL){
  U *vec=(U*)m;
  if(!vec||!n||n>2)return 0;
  n=m[4];m=(unsigned*)vec[0];
 }
 if(!m||n<44||n>4096||n%4||m[1]!=n||m[2]!=0x8103)return 0;
 if((m[5]>>24)!=0x40)return 0;
 if(n==44&&m[5]==0x40000320)return negative155(r,m,n,45);
 unsigned offset=6;
 if(m[0]&0x80000000U){
  if(m[6]>4)return 0;
  offset=7+3*m[6];
  if(offset+5>n/4)return 0;
  for(unsigned k=0;k<m[6];k++)if(m[9+3*k]>>24)return 0;
 }
 if(m[offset]!=0x40585043||m[offset+1]!=5||m[offset+2]!=0xf000||m[offset+3]!=n-(offset+4)*4)return 0;
 const char *names[]={"org.darlinghq.iokitd","com.apple.system.notification_center","com.apple.cfprefsd.daemon","com.apple.cfprefsd.agent","com.apple.windowserver.active","com.apple.windowserver","com.apple.coreservices.launchservicesd","com.apple.trustd.agent"};
 if(m[5]==0x400000cf||m[5]==0x40000324)for(U i=offset+5;i+4<n/4;i++){
  if(m[i]!=0x656d616e||m[i+1]||m[i+2]!=0x9000||m[i+3]>n-(i+4)*4)continue;
  for(int j=0;j<8;j++)if(strlen(names[j])+1==m[i+3]&&!memcmp(m+i+4,names[j],m[i+3])){
   int reply=request155('0'+j);
   // No advertised send right until a functioning service transport exists.
   return negative155(r,m,n,reply=='N'?124:reply=='Y'?45:5);
  }
 }
 return negative155(r,m,n,45);
}
