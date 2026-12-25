// Isolated client. No account, no fixture and no shared user profile.
static _Atomic U agent165;
static U connect165(const char *name,U q,U f){U c=((U(*)(const char*,U,U))0x7ff802b505e4)(name,q,f);if(name&&!strcmp(name,"com.apple.trustd.agent"))agent165=c;return c;}
static void release164(U o){if(o)((void(*)(U))0x7ff802ed726d)(o);}

static U via167(U c,U req){
 if(!c||c!=agent165)return ((U(*)(U,U))0x7ff802b51789)(c,req);
 Slot173 *slot=NULL;
 if(((U(*)(U))0x7ff802b4e292)(req)!=6)goto refused;
 const char *keys[]={"verifyDate","certificates","policies","keychainsAllowed"};
 U op=((U(*)(U,const char*))0x7ff802b4f099)(req,"operation");
 U attr=((U(*)(U,const char*))0x7ff802b4f099)(req,"attribution");
 const char *fields[]={"operation","attribution","verifyDate","certificates","policies","keychainsAllowed"};
 const char *types[]={"uint64","uint64","double","array","array","bool"};
 for(int k=0;k<6;k++){
  U value=((U(*)(U,const char*))0x7ff802b4ae07)(req,fields[k]);
  if(!value)goto refused;
  U type=((U(*)(U))0x7ff802b48bf4)(value);
  const char *label=((const char*(*)(U))0x7ff802b622aa)(type);
  if(!label||strcmp(label,types[k])){trace->rejected164=k+1;goto refused;}
 }
 if(op!=8)goto refused;
 slot=reserve173(&trace->queue173);if(!slot)goto refused;
 unsigned char *buf=slot->bytes;
 memcpy(buf,&op,8);memcpy(buf+8,&attr,8);
 double when=((double(*)(U,const char*))0x7ff802b53aa1)(req,keys[0]);memcpy(buf+16,&when,8);unsigned off=24;
 for(int i=1;i<4;i++){
  U val=((U(*)(U,const char*))0x7ff802b4ae07)(req,keys[i]);
  U cf=val?((U(*)(U))0x7ff802f1a09b)(val):0;
  U data=cf?((U(*)(U,U,U,U,U))0x7ff802f3f9c7)(0,cf,200,0,0):0;
  if(!data){release164(cf);goto refused;}
  U n=((U(*)(U))0x7ff802ee925a)(data);
  if(!n||n>65536||off+4+n>65536){release164(data);release164(cf);goto refused;}
  memcpy(buf+off,&n,4);off+=4;
  memcpy(buf+off,((const void*(*)(U))0x7ff802ee9405)(data),n);off+=n;
  release164(data);release164(cf);
 }
 if(!wait173(&trace->queue173,slot,off,mono()+24000000000UL)){slot=NULL;goto refused;}
 unsigned n=slot->len;
 U data=((U(*)(U,const void*,U))0x7ff802f061c3)(0,buf,n);
 U cf=data?((U(*)(U,U,U,U,U))0x7ff802ee9201)(0,data,0,0,0):0;
 U result=cf?((U(*)(U))0x7ff802f19bd8)(cf):0;
 release164(data);release164(cf);
 slot->state=FREE173;slot=NULL;
 if(result)return result;
refused:
 if(slot)slot->state=FREE173;
 return ((U(*)(U,U))0x7ff802b51789)(c,req);
}
static void setup167(void){
 assert(*(U*)0x7ff840028370==0x7ff8064f8108);
 *(U*)0x7ff840028370=0x7ff80638dcf2;
 assert(*(U*)0x7ff840057c90==0x7ff802b505e4&&*(U*)0x7ff840057d08==0x7ff802b51789);
 *(U*)0x7ff840057c90=(U)connect165;
 *(U*)0x7ff840057d08=(U)via167;
}
static void output155(void){
 Queue173 *q=&trace->queue173;
 printf("Queue173 completed=%u broken=%u busy=%u timeouts=%u\n",q->completed,q->broken,q->busy,q->timeout);
 if(trace->rejected164)printf("Native155 rejected field %u\n",trace->rejected164);
}
