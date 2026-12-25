#include "relay.h"
#include "blank35.h"
// Relay the bundled document and the WKUserScripts provided by Muse at load time.
// No access to external files from the isolated renderer.
static U web1(U a,U b,U c,U d,U e,U f){
 trace->web[1]++;trace->htmlsize=send9(c,"length");trace->baseurl=!!d;
 if(trace->htmlsize==28&&a!=relayView){const char *s=(void*)send9(c,"UTF8String");if(s&&!strcmp(s,"<!doctype html><html></html>"))return blank35(a);}
 if(trace->htmlsize!=47044411||trace->embed)return wk[1](a,b,c,d,e,f);
 U scripts=send9(send9(send9(a,"configuration"),"userContentController"),"userScripts");
 U n=send9(scripts,"count");
 if(n>64)return 0;
 unsigned pos=0;
 for(U i=0;i<n;i++){
 U script=((U(*)(U,U,U))0x7ff802a28080)(scripts,sel9("objectAtIndex:"),i);
 const char*source=(void*)send9(send9(script,"source"),"UTF8String");
 if(!source)continue;
 size_t len=strnlen(source,sizeof trace->scriptdata);
 if(len+pos+8>sizeof trace->scriptdata)return 0;
 unsigned header[]={send9(script,"injectionTime"),len};
 memcpy(trace->scriptdata+pos,header,8);
 memcpy(trace->scriptdata+pos+8,source,len);
 pos+=len+8;trace->scripts++;
 }
 const char *scheme=(void*)send9(send9(d,"scheme"),"UTF8String");
 if(scheme)trace->basescheme=!strcmp(scheme,"https")?1:!strcmp(scheme,"file")?2:3;
 if(trace->basescheme!=1||send9(d,"user")||send9(d,"password")||send9(d,"query")||send9(d,"fragment"))return 0;
 const char *url=(void*)send9(send9(d,"absoluteString"),"UTF8String");
 if(!url||strnlen(url,2048)>=2048)return 0;
 strcpy(trace->documentURL,url);
 relayURL=send9(d,"copy");
 relayView=a;
 trace->scriptbytes=pos;
 nav10=((U(*)(U,U))0x7ff802a27dc3)(cl10("WKNavigation"),0);
 trace->embed=1;
 return nav10;
}
