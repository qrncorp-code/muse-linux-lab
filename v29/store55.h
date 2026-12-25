// A separate in-memory Foundation cookie store per WKHTTPCookieStore.
// Never borrow the browser profile or a different WebKit store.
#define msg55 ((Imp)0x7ff802a28080)
static struct jar55 {U owner,storage;} jars55[16];
static U storage55(U owner,int create){
 if(!owner)return 0;
 for(int i=0;i<16;i++){
  struct jar55 *j=jars55+i;
  if(j->owner==owner)return j->storage;
  if(!j->owner&&create){
   U cfg=send9(cl10("NSURLSessionConfiguration"),"ephemeralSessionConfiguration");
   U s=send9(cfg,"HTTPCookieStorage");
   if(!s||s==send9(cl10("NSHTTPCookieStorage"),"sharedHTTPCookieStorage"))return 0;
   for(int k=0;k<i;k++)if(jars55[k].storage==s)return 0;
   j->owner=send9(owner,"retain");j->storage=send9(s,"retain");return s;
  }
 }
 return 0;
}
static void reset55(void){
 for(int i=0;i<16;i++){
  send9(jars55[i].storage,"release");send9(jars55[i].owner,"release");
  jars55[i]=(struct jar55){0};
 }
}
static U svc1(U a,U b,U c,U d,U e,U f){
 trace->services[1]++;
 U store=storage55(a,1);
 if(store&&c)msg55(store,sel9("setCookie:"),c,0,0,0);
 return service[1](a,b,c,d,e,f);
}
static Imp remove55;
static U delete55(U a,U b,U c,U d,U e,U f){
 U store=storage55(a,0);
 if(store&&c)msg55(store,sel9("deleteCookie:"),c,0,0,0);
 return remove55(a,b,c,d,e,f);
}
static void install55(void){
 U m=((U(*)(U,U))0x7ff802a2ea3b)(cl10("WKHTTPCookieStore"),sel9("deleteCookie:completionHandler:"));
 if(m)remove55=((Imp(*)(U,Imp))0x7ff802a35a86)(m,delete55);
}
#define CLEAR55(i) static U svc##i(U a,U b,U c,U d,U e,U f){trace->services[i]++;reset55();return service[i](a,b,c,d,e,f);}
CLEAR55(3) SVC(7)
#undef msg55
