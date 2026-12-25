// Forward only messages from the bundled first document. The diagnostic process
// retains the WKScriptMessage, like the other one-shot launch objects.
static struct callback26 {unsigned id,used;U block;unsigned probe;} slots26[256];
static unsigned char config149[256];
static U nav10,relayURL,relayTarget,relayController,relayName,relayView,relayClass;
static Imp reg10[2];
static U remember10(int i,U a,U b,U c,U d,U e,U f){
 U name=i?e:d;
 const char *s=(void*)send9(name,"UTF8String");
 trace->registrations++;
 if(s&&!strcmp(s,"endoHatch")){
  relayTarget=c;relayController=a;relayName=send9(name,"copy");trace->handler10=i+1;
 }
 return reg10[i](a,b,c,d,e,f);
}
static U regSimple(U a,U b,U c,U d,U e,U f){return remember10(0,a,b,c,d,e,f);}
static U regWorld(U a,U b,U c,U d,U e,U f){return remember10(1,a,b,c,d,e,f);}
static U cl10(const char*s){return ((U(*)(const char*))0x7ff802a2ca26)(s);}
static U aux36;
static int async36(U,U,U,U);
static Imp evalold[2];
static U probeEval0(U a,U b,U c,U d,U e,U f){trace->evalcalls[0]++;return evalold[0](a,b,c,d,e,f);}
static U probeEval1(U a,U b,U c,U d,U e,U f,U g){trace->evalcalls[1]++;if(!e&&async36(a,c,d,g))return 0;return ((U(*)(U,U,U,U,U,U,U))(void*)evalold[1])(a,b,c,d,e,f,g);}
static Imp previousURL10,previousLoading10;
static U urlView10(U a,U b,U c,U d,U e,U f){
 if(a==relayView&&(trace->navEvents&4)){trace->urlReads++;return relayURL;}
 return previousURL10(a,b,c,d,e,f);
}
static U loadingView10(U a,U b,U c,U d,U e,U f){
 if(a==relayView&&trace->navEvents){trace->loadingReads++;return !(trace->navEvents&8);}
 return previousLoading10(a,b,c,d,e,f);
}
static double (*previous13)(U,U);
static double progress13(U a,U b){
 if(a==relayView&&trace->navEvents){trace->reads13++;return trace->progress13/1000.0;}
 return previous13(a,b);
}
static void notify13(const char*key,int begin){
 U name=((Imp)0x7ff802a28080)(cl10("NSString"),sel9("stringWithUTF8String:"),(U)key,0,0,0);
 ((Imp)0x7ff802a28080)(relayView,sel9(begin?"willChangeValueForKey:":"didChangeValueForKey:"),name,0,0,0);
 if(!begin)trace->kvo13++;
}
static void watch10(void){
 U estimate=((U(*)(U,U))0x7ff802a2ea3b)(cl10("WKWebView"),sel9("estimatedProgress"));
 if(estimate)previous13=((void*(*)(U,void*))0x7ff802a35a86)(estimate,progress13);
 U url=((U(*)(U,U))0x7ff802a2ea3b)(cl10("WKWebView"),sel9("URL"));
 U loading=((U(*)(U,U))0x7ff802a2ea3b)(cl10("WKWebView"),sel9("isLoading"));
 if(url)previousURL10=((Imp(*)(U,Imp))0x7ff802a35a86)(url,urlView10);
 if(loading)previousLoading10=((Imp(*)(U,Imp))0x7ff802a35a86)(loading,loadingView10);
 const char *evaluators[]={"evaluateJavaScript:inFrame:inContentWorld:completionHandler:","callAsyncJavaScript:arguments:inFrame:inContentWorld:completionHandler:"};
 for(int i=0;i<2;i++){
 U m=((U(*)(U,U))0x7ff802a2ea3b)(cl10("WKWebView"),sel9(evaluators[i]));
 if(m)evalold[i]=((Imp(*)(U,Imp))0x7ff802a35a86)(m,i?(Imp)(void*)probeEval1:probeEval0);
 }
 const char *names[]={"addScriptMessageHandler:name:","addScriptMessageHandler:contentWorld:name:"};
 for(int i=0;i<2;i++){
 U m=((U(*)(U,U))0x7ff802a2ea3b)(cl10("WKUserContentController"),sel9(names[i]));
 if(m)reg10[i]=((Imp(*)(U,Imp))0x7ff802a35a86)(m,i?regWorld:regSimple);
 }
}
static U field10(U a,U b){
 if(b==sel9("securityOrigin"))trace->framecalls[3]++;
 if(b==sel9("frameInfo"))trace->framecalls[4]++;
 if(b==sel9("body"))trace->framecalls[5]++;
 return ((U(*)(U,U))0x7ff802a3156f)(a,b);
}
static U mainFrame10(U a,U b){trace->framecalls[0]++;return 1;}
static U frameView10(U a,U b){trace->framecalls[1]++;return relayView;}
static U frameRequest10(U a,U b){
 trace->framecalls[2]++;
 return ((Imp)0x7ff802a28080)(cl10("NSURLRequest"),sel9("requestWithURL:"),relayURL,0,0,0);
}
static U origin10;
static U scheme10(U a,U b){return send9(relayURL,"scheme");}
static U host10(U a,U b){return send9(relayURL,"host");}
static U port10(U a,U b){return send9(send9(relayURL,"port"),"integerValue");}
static U security10(U a,U b){trace->framecalls[3]++;return origin10;}
static U frame10;
#include "check54.h"
static void relay10(void){
 poll54();
 if(relayView){
  trace->attached13=(!!send9(relayView,"superview"))|(!!send9(relayView,"window")<<1);
 }
 if(!relayView||!relayTarget||trace->received10==trace->read10)return;
 unsigned i=trace->read10%32;
 unsigned len=trace->lengths[i];
 unsigned char bytes[16384];
 if(len>sizeof bytes){trace->read10++;return;}
 memcpy(bytes,trace->packets[i],len);
 trace->read10++;
 if(len==3&&bytes[0]==254){
  unsigned n=bytes[1]+256*bytes[2];
  if(n<=1000&&n!=trace->progress13){
   notify13("estimatedProgress",1);trace->progress13=n;notify13("estimatedProgress",0);
  }
  return;
 }
 if(len==2&&bytes[0]==255&&bytes[1]<4){
  const char *events[]={"webView:didStartProvisionalNavigation:","webView:didReceiveServerRedirectForProvisionalNavigation:","webView:didCommitNavigation:","webView:didFinishNavigation:"};
  U delegate=send9(relayView,"navigationDelegate"),method=sel9(events[bytes[1]]);
  const char*key=bytes[1]==2?"URL":"loading";
  notify13(key,1);
  trace->navEvents|=1<<bytes[1];
  notify13(key,0);
  if(delegate&&((Imp)0x7ff802a28080)(delegate,sel9("respondsToSelector:"),method,0,0,0)){
   ((Imp)0x7ff802a28080)(delegate,method,relayView,nav10,0,0);
   trace->navReturned|=1<<bytes[1];
  }
  return;
 }
 if(len>=6&&bytes[0]==0){
  unsigned id;memcpy(&id,bytes+1,4);
  struct callback26 *slot=slots26+id%256;
  if(!slot->used||slot->id!=id)return;
  if(slot->probe&&len==8&&bytes[5]==1&&!memcmp(bytes+6,"42",2))trace->passed26++;
  if(config149[id%256]){
   config149[id%256]=0;
   trace->init149[bytes[5]==2?5:4]++;
  }
  U block=slot->block,value=0,error=0;
  *slot=(struct callback26){0};
  if(!block)return;
  if(bytes[5]==1){
   U payload=((U(*)(U,U,void*,U))0x7ff802a28080)(cl10("NSData"),sel9("dataWithBytes:length:"),bytes+6,len-6);
   value=((Imp)0x7ff802a28080)(cl10("NSJSONSerialization"),sel9("JSONObjectWithData:options:error:"),payload,4,0,0);
  }
  if(bytes[5]==2||(bytes[5]==1&&!value)){
   U domain=((Imp)0x7ff802a28080)(cl10("NSString"),sel9("stringWithUTF8String:"),(U)"LinuxWebKitGTK",0,0,0);
   error=((Imp)0x7ff802a28080)(cl10("NSError"),sel9("errorWithDomain:code:userInfo:"),domain,1,0,0);
  }
  ((void(*)(U,U,U))((U*)block)[2])(block,value,error);
  ((void(*)(U))0x7ff802b43f2d)(block);
  trace->jsdone++;return;
 }
 U msg=0;
 const char *names[]={"body","name","webView","frameInfo"};
 if(!relayClass){
 U cls=((U(*)(U,const char*,U))0x7ff802a2f6d0)(cl10("WKScriptMessage"),"LinuxScriptEvent10",0);
 if(!cls)return;
 for(int j=0;j<4;j++)if(!((char(*)(U,U,U,const char*))0x7ff802a2fa2b)(cls,sel9(names[j]),(U)field10,"@@:"))return;
 ((void(*)(U))0x7ff802a2bfde)(cls);
 relayClass=cls;
 U fc=((U(*)(U,const char*,U))0x7ff802a2f6d0)(cl10("WKFrameInfo"),"LinuxFrame10",0);
 if(!fc)return;
 const char *attrs[]={"isMainFrame","webView","request","securityOrigin"};
 U getters[]={(U)mainFrame10,(U)frameView10,(U)frameRequest10,(U)security10};
 for(int j=0;j<4;j++)if(!((char(*)(U,U,U,const char*))0x7ff802a2fa2b)(fc,sel9(attrs[j]),getters[j],j?"@@:":"c@:"))return;
 ((void(*)(U))0x7ff802a2bfde)(fc);
 frame10=((U(*)(U,U))0x7ff802a27dc3)(fc,0);
 U sc=((U(*)(U,const char*,U))0x7ff802a2f6d0)(cl10("WKSecurityOrigin"),"LinuxOrigin10",0);
 if(!sc)return;
 const char *props[]={"protocol","host","port"};
 U readers[]={(U)scheme10,(U)host10,(U)port10};
 for(int j=0;j<3;j++)if(!((char(*)(U,U,U,const char*))0x7ff802a2fa2b)(sc,sel9(props[j]),readers[j],j==2?"q@:":"@@:"))return;
 ((void(*)(U))0x7ff802a2bfde)(sc);
 origin10=((U(*)(U,U))0x7ff802a27dc3)(sc,0);
 }
 U data=((U(*)(U,U,void*,U))0x7ff802a28080)(cl10("NSData"),sel9("dataWithBytes:length:"),bytes,len);
 U body=((Imp)0x7ff802a28080)(cl10("NSJSONSerialization"),sel9("JSONObjectWithData:options:error:"),data,4,0,0);
 if(!body)return;
 msg=((U(*)(U,U))0x7ff802a27dc3)(relayClass,0);
 if(!msg)return;
 U values[]={body,relayName,relayView,frame10};
 for(int j=0;j<4;j++)((void(*)(U,U,U,U))0x7ff802a32840)(msg,sel9(names[j]),values[j],1);
 U method=sel9("userContentController:didReceiveScriptMessage:");
 if(!((Imp)0x7ff802a28080)(relayTarget,sel9("respondsToSelector:"),method,0,0,0))return;
 int first=trace->called10==0;
 unsigned before=trace->globaljobs,reads=trace->framecalls[5];
 unsigned q=trace->main13[0]+trace->main13[1]+trace->main13[2];
 int event148=-1;
 if((((Imp)0x7ff802a28080)(body,sel9("isKindOfClass:"),cl10("NSDictionary"),0,0,0)&1)){
  Imp invoke=(Imp)0x7ff802a28080;
  U key=invoke(cl10("NSString"),sel9("stringWithUTF8String:"),(U)"action",0,0,0);
  U action=invoke(body,sel9("objectForKey:"),key,0,0,0);
  if(action&&(invoke(action,sel9("isKindOfClass:"),cl10("NSString"),0,0,0)&1)){
   const char*name=(void*)send9(action,"UTF8String");
   const char*names148[]={"approvalSurfaceReady","approvalStatus","computerUseActivityEnded"};
   if(name)for(int j=0;j<3;j++)if(!strcmp(name,names148[j]))event148=j;
  }
 }
 trace->called10++;
 ((Imp)0x7ff802a28080)(relayTarget,method,relayController,msg,0,0);
 if(first){
 trace->readyBody13=trace->framecalls[5]-reads;
 trace->readyJobs13=trace->globaljobs-before;
 trace->readyQueue13=trace->main13[0]+trace->main13[1]+trace->main13[2]-q;
 }
 trace->done10++;
 if(event148>=0)trace->lifecycle148[event148]++;
}
