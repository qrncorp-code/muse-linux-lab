// Only retain numeric diagnostics and allowlisted identifiers.
static int string153(U value,char *out){
 return value&&((unsigned char(*)(U,char*,long,unsigned))0x7ff802ed4b74)(value,out,128,0x08000100);
}
static unsigned observePolicy153(U server,U hostname){
 char s[128]={0};
 unsigned kind=0;
 if((server&255)&&string153(hostname,s)){
  const char*names[]={"vm.muse.ai","vm.meta.ai","hatch.metaaivm.com","gateway.meta.ai"};
  for(unsigned i=0;i<4;i++)if(!strcmp(s,names[i]))kind=i+1;
 }
 trace->policy153=kind+1;return kind;
}
static void observeError153(U err){
 int code=0,domain=0;
 if(err&&((U(*)(U))0x7ff802eee13f)(err)==((U(*)(void))0x7ff802ed0134)()){
  code=(int)((long(*)(U))0x7ff802f67104)(err);
  U d=((U(*)(U))0x7ff802f670bd)(err);
  char s[128]={0};
  if(string153(d,s))domain=!strcmp(s,"NSOSStatusErrorDomain")?1:!strcmp(s,"NSCocoaErrorDomain")?2:!strcmp(s,"NSPOSIXErrorDomain")?3:4;
 }
 trace->code153=code;trace->domain153=domain;trace->failed153++;
}
static void report153(void){
 static unsigned prev,policy;
 unsigned n=trace->failed153,p=trace->policy153;
 if(p!=policy){
  policy=p;printf("Native153 gatewayClass=%u\n",p-1);fflush(stdout);
 }
 if(n!=prev){
  prev=n;
  const char*domains[]={"none","OSStatus","Cocoa","POSIX","other"};
  unsigned d=trace->domain153;
  printf("Native153 trustError=%d domain=%s failures=%u\n",trace->code153,domains[d<5?d:4],n);fflush(stdout);
 }
}
