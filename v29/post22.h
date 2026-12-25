// Each request owns its buffers up to the end of its response.

static int bodyRead22(U req,struct lane27 *lane){
 U data=send9(req,"HTTPBody");
 if(data){
 U n=send9(data,"length");
 if(!n||n>sizeof lane->payload22)return 0;
 memcpy(lane->payload22,(void*)send9(data,"bytes"),n);return n;
 }
 U stream=send9(req,"HTTPBodyStream");
 if(!stream)return 0;
 send9(stream,"open");int n=0;
 while(n<sizeof lane->payload22){
 long got=call13(stream,sel9("read:maxLength:"),(U)(lane->payload22+n),sizeof lane->payload22-n,0,0);
 if(got<0){n=0;break;}
 if(!got)break;
 n+=got;
 }
 send9(stream,"close");return n<sizeof lane->payload22?n:0;
}
static void start22(U self,U cmd){
 U req=send9(self,"request"),client=send9(self,"client"),response=0,data=0;
 U url=send9(req,"URL");
 const char*raw=(void*)send9(send9(url,"absoluteString"),"UTF8String");
 struct lane27 *lane=NULL;
 if(endpoint22(req)&&raw&&strnlen(raw,8192)<8192){
  lane=acquire27(trace->lanes);
  if(!lane)trace->full27++;
 }
 if(lane){
 const char *method35=(void*)send9(send9(req,"HTTPMethod"),"UTF8String");
 int get35=method35&&!strcmp(method35,"GET");
 unsigned n=get35?0:bodyRead22(req,lane);
 const char*names22[]={"Authorization","X-FB-Friendly-Name","X-FB-Connection-Type","X-FB-HTTP-Engine","X-IG-App-ID","X-FB-Client-IP","X-FB-Server-Cluster","X-FB-Request-Analytics-Tags","X-Meta-App-ID","X-GraphQL-Client-Library","Content-Type","Content-Encoding","User-Agent"};
 for(unsigned i=0;i<sizeof names22/sizeof names22[0];i++)if(call13(req,sel9("valueForHTTPHeaderField:"),string11(names22[i]),0,0,0))__atomic_fetch_or(&trace->present22,1u<<i,__ATOMIC_RELAXED);
 if(n||get35){
 lane->plen22=strlen(raw);memcpy(lane->purl22,raw,lane->plen22);
 const char*keys[]={"Content-Type","Content-Encoding","Accept","User-Agent","Authorization","X-FB-Friendly-Name"};
 if(get35&& !strncmp(raw,"https://muse.ai/oidc/callback?",strlen("https://muse.ai/oidc/callback?")))keys[5]="Cookie";
 for(int i=0;i<6;i++){
 U v=call13(req,sel9("valueForHTTPHeaderField:"),string11(keys[i]),0,0,0);
 const char*s=(void*)send9(v,"UTF8String");
 if(s&&strnlen(s,4096)<4096)strcpy(lane->fields22+4096*i,s);
 }
 lane->psize22=n;lane->post22=1;
 while(lane->post22==1){checkpoint();struct timespec ts={0,2000000};static int wait22;syscall(SYS_futex,&wait22,FUTEX_WAIT_PRIVATE,0,&ts,NULL,0);}
 if(lane->code22>=100&&lane->code22<600&&lane->got22<=sizeof lane->reply22){
 U headers=send9(cl10("NSMutableDictionary"),"dictionary");
 unsigned payload52=lane->got22;
 if(lane->code22>=300&&lane->code22<400){
  char *loc=lane->reply22;
  size_t n=strnlen(loc,payload52);
  if(n+2<=payload52&&payload52<=32768&&!loc[payload52-1]&&(!strncmp(loc,"https://auth.meta.com/",22)||!strncmp(loc,"https://muse.ai/",16))){
   call13(headers,sel9("setObject:forKey:"),string11(loc),string11("Location"),0,0);
   if(loc[n+1])call13(headers,sel9("setObject:forKey:"),string11(loc+n+1),string11("Set-Cookie"),0,0);
  }
  payload52=0;
 }
 data=call13(cl10("NSData"),sel9("dataWithBytes:length:"),(U)lane->reply22,payload52,0,0);
 lane->mime22[255]=0;
 if(*lane->mime22)call13(headers,sel9("setObject:forKey:"),string11(lane->mime22),string11("Content-Type"),0,0);
 U r=call13(send9(cl10("NSHTTPURLResponse"),"alloc"),sel9("initWithURL:statusCode:HTTPVersion:headerFields:"),url,lane->code22,string11("HTTP/1.1"),headers);
 if(r)response=send9(r,"autorelease");
 }
 memset(lane->reply22,0,sizeof lane->reply22);

 }
 memset(lane->payload22,0,sizeof lane->payload22);
 lane->post22=0;
 }
 if(response&&data){
 call13(client,sel9("URLProtocol:didReceiveResponse:cacheStoragePolicy:"),self,response,2,0);
 call13(client,sel9("URLProtocol:didLoadData:"),self,data,0,0);
 call13(client,sel9("URLProtocolDidFinishLoading:"),self,0,0,0);
 }else{
 U err=call13(cl10("NSError"),sel9("errorWithDomain:code:userInfo:"),string11("NSURLErrorDomain"),-1004,0,0);
 call13(client,sel9("URLProtocol:didFailWithError:"),self,err,0,0);
 }
}
static void stop22(U a,U b){}
