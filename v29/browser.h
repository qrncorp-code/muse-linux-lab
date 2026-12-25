// WebKit and NSURLSession adapters for the first bundled document.
static Imp service[8];
#define SVC(i) static U svc##i(U a,U b,U c,U d,U e,U f){__atomic_fetch_add(trace->services+i,1,__ATOMIC_RELAXED);return service[i](a,b,c,d,e,f);}
SVC(0) SVC(5)
#include "store55.h"
// Single producer on the guest UI thread, consumer in the Linux parent.
static int publish10(U view,U source,U block){
 if(!relayView||view!=relayView||(trace->embed!=1&&trace->embed!=2)||!source)return 0;
 unsigned id=trace->jsend,i=id%32;

 const char *src=(void*)send9(source,"UTF8String");
 if(!src)return 0;
 int init=strstr(src,"window.endoHatch.init(")!=NULL;
 if(init)trace->init149[0]++;
 if(trace->embed==1)trace->init149[6]++;
 if((unsigned)(id-trace->jindex)>=32||slots26[id%256].used){
  if(init)trace->init149[2]++;
  trace->busy26++;return 0;
 }
 size_t max=sizeof trace->jsout[0]-4,n=strnlen(src,max+1);
 if(!n||n>max){if(init)trace->init149[3]++;return 0;}
 U copy=block?((U(*)(U))0x7ff802b43c9c)(block):0;
 if(block&&!copy)return 0;
 config149[id%256]=init;
 slots26[id%256]=(struct callback26){id,1,copy,0};
 if(copy)trace->callback10++;
 unsigned len=n;
 memcpy(trace->jsout[i],&len,4);
 memcpy(trace->jsout[i]+4,src,n);
 trace->jslen[i]=n+4;
 if(init)trace->init149[1]++;
 trace->jsend++;
 return 1;
}
static int async36(U view,U body,U args,U block){
 if(!view||(view!=aux36&&view!=relayView)||!relayView||!body)return 0;
 if(probe54(view,body,block))return 1;
 Imp call=(Imp)0x7ff802a28080;
 U arr=send9(cl10("NSMutableArray"),"array");
 if(!args)args=send9(cl10("NSDictionary"),"dictionary");
 call(arr,sel9("addObject:"),body,0,0,0);
 call(arr,sel9("addObject:"),args,0,0,0);
 U json=cl10("NSJSONSerialization");
 if(!(call(json,sel9("isValidJSONObject:"),arr,0,0,0)&1))return 0;
 U bytes=call(json,sel9("dataWithJSONObject:options:error:"),arr,0,0,0);
 if(!bytes||send9(bytes,"length")>260000)return 0;
 U str=call(send9(cl10("NSString"),"alloc"),sel9("initWithData:encoding:"),bytes,4,0,0);
 if(!str)return 0;
 U prefix=call(cl10("NSString"),sel9("stringWithUTF8String:"),(U)(view==aux36?"\036A":"\036M"),0,0,0);
 U src=call(prefix,sel9("stringByAppendingString:"),str,0,0,0);
 send9(str,"release");
 int ok=publish10(relayView,src,block);
 if(ok)trace->evalcalls[2]++;
 return ok;
}
static U svc4(U a,U b,U c,U d,U e,U f){
 trace->services[4]++;
 if(publish10(a,c,d))return 0;
 return service[4](a,b,c,d,e,f);
}
#include "store.h"
#include "request.h"
#include "requests16.h"
#include "url22.h"
#include "defaults137.h"
static void monitor_services(void){
 install137();
 register22();requests16();install55();
 Imp callbacks[]={svc0,svc1,svc2,svc3,svc4,svc5,svc6,svc7};
 const char *classes[]={"WKHTTPCookieStore","WKHTTPCookieStore","WKWebsiteDataStore","WKWebsiteDataStore","WKWebView","WKWebView","NSURLSession","WKWebsiteDataStore"};
 const char *names[]={"getAllCookies:","setCookie:completionHandler:","fetchDataRecordsOfTypes:completionHandler:","removeDataOfTypes:modifiedSince:completionHandler:","evaluateJavaScript:completionHandler:","_loadRequest:shouldOpenExternalURLs:","dataTaskWithRequest:completionHandler:","httpCookieStore"};
 for(int i=0;i<8;i++){
 U cls=((U(*)(const char*))0x7ff802a2ca26)(classes[i]);
 if(!cls)continue;
 U m=((U(*)(U,U))0x7ff802a2ea3b)(cls,sel9(names[i]));
 if(m)service[i]=((Imp(*)(U,Imp))0x7ff802a35a86)(m,callbacks[i]);
 if(service[i])trace->serviceMask|=1<<i;
 }
}
#include "stress26.h"
