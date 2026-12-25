// Register only with default and ephemeral session configurations.
static U cls22;
static Imp config22[2];
static int endpoint22(U req){
 U url=send9(req,"URL");
 const char *host=(void*)send9(send9(url,"host"),"UTF8String");
 if(!host||(strcmp(host,"hatch-api.meta.ai")&&strcmp(host,"meta.graph.meta.com")&&strcmp(host,"api.meta.ai")&&strcmp(host,"muse.ai")))return 0;
 const char *method=(void*)send9(send9(req,"HTTPMethod"),"UTF8String");
 return method&&((strcmp(host,"muse.ai")&&!strcmp(method,"POST"))||((!strcmp(host,"hatch-api.meta.ai")||!strcmp(host,"muse.ai"))&&!strcmp(method,"GET")&&!send9(req,"HTTPBody")&&!send9(req,"HTTPBodyStream")));
}
#include "post22.h"
static U can22(U a,U b,U req){
 if(!endpoint22(req))return 0;
 trace->seen22++;
 if(send9(req,"HTTPBody"))trace->body22++;
 if(send9(req,"HTTPBodyStream"))trace->stream22++;
 return 1;
}
static U configHook22(U a,U b,U c,U d,U e,U f){
 int idx=b==sel9("ephemeralSessionConfiguration");
 U cfg=config22[idx](a,b,c,d,e,f);
 U orig=send9(cfg,"protocolClasses");
 if(orig&&(call13(orig,sel9("containsObject:"),cls22,0,0,0)&1))return cfg;
 U list=orig?send9(orig,"mutableCopy"):send9(cl10("NSMutableArray"),"new");
 call13(list,sel9("insertObject:atIndex:"),cls22,0,0,0);
 call13(cfg,sel9("setProtocolClasses:"),list,0,0,0);
 send9(list,"release");trace->cfg22++;return cfg;
}
static Imp protocols39;
static U list39(U cfg,U cmd,U c,U d,U e,U f){
 U orig=protocols39(cfg,cmd,0,0,0,0);
 if(orig&&(call13(orig,sel9("containsObject:"),cls22,0,0,0)&1))return orig;
 U list=orig?send9(orig,"mutableCopy"):send9(cl10("NSMutableArray"),"new");
 call13(list,sel9("insertObject:atIndex:"),cls22,0,0,0);
 return send9(list,"autorelease");
}
static void register22(void){
 cls22=((U(*)(U,const char*,U))0x7ff802a2f6d0)(cl10("NSURLProtocol"),"LinuxMusePOST22",0);
 if(!cls22)return;
 const char*names[]={"canInitWithRequest:","canonicalRequestForRequest:","startLoading","stopLoading"};
 U methods[]={(U)can22,(U)canonical13,(U)start22,(U)stop22};
 const char*types[]={"c@:@","@@:@","v@:","v@:"};
 for(int j=0;j<4;j++)if(!((char(*)(U,U,U,const char*))0x7ff802a2fa2b)(j<2?*(U*)cls22:cls22,sel9(names[j]),methods[j],types[j]))return;
 ((void(*)(U))0x7ff802a2bfde)(cls22);
 U getter=((U(*)(U,U))0x7ff802a2ea3b)(cl10("NSURLSessionConfiguration"),sel9("protocolClasses"));
 if(getter)protocols39=((Imp(*)(U,Imp))0x7ff802a35a86)(getter,list39);
 call13(cl10("NSURLProtocol"),sel9("registerClass:"),cls22,0,0,0);
 U meta=*(U*)cl10("NSURLSessionConfiguration");
 for(int i=0;i<2;i++){
 U m=((U(*)(U,U))0x7ff802a2ea3b)(meta,sel9(i?"ephemeralSessionConfiguration":"defaultSessionConfiguration"));
 if(m)config22[i]=((Imp(*)(U,Imp))0x7ff802a35a86)(m,configHook22);
 }
}
