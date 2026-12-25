static Imp wk[5];
#define WEB(i) static U web##i(U a,U b,U c,U d,U e,U f){trace->web[i]++;return wk[i](a,b,c,d,e,f);}
WEB(0) WEB(2) WEB(3) WEB(4)
#include "embed.h"
static U (*init11)(U,U,Rect,U);
static U new_view11(U a,U b,Rect rect,U cfg){
 trace->init11++;
 U view=init11(a,b,rect,cfg);
 if(view)trace->finish11++;
 return view;
}
static void probe_web(void){
 watch10();
 Imp methods[]={web0,web1,web2,web3,web4};
 const char *names[]={"loadRequest:","loadHTMLString:baseURL:","loadFileURL:allowingReadAccessToURL:","reload","setNavigationDelegate:"};
 U cls=((U(*)(const char*))0x7ff802a2ca26)("WKWebView");
 if(!cls)return;
 U ctor=((U(*)(U,U))0x7ff802a2ea3b)(cls,sel9("initWithFrame:configuration:"));
 if(ctor)init11=((void*(*)(U,void*))0x7ff802a35a86)(ctor,new_view11);
 for(int i=0;i<5;i++){
 U m=((U(*)(U,U))0x7ff802a2ea3b)(cls,sel9(names[i]));
 if(m)wk[i]=((Imp(*)(U,Imp))0x7ff802a35a86)(m,methods[i]);
 if(wk[i])trace->webmask|=1<<i;
 }
}
