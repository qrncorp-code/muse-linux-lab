static U string11(const char*s){
 return ((Imp)0x7ff802a28080)(cl10("NSString"),sel9("stringWithUTF8String:"),(U)s,0,0,0);
}
static U original10,url10;
#define call13 ((Imp)0x7ff802a28080)
static U accept13(U a,U b,U req){
 U url=send9(send9(req,"URL"),"absoluteString");
 return url10&&(call13(url,sel9("isEqualToString:"),url10,0,0,0)&1);
}
static U canonical13(U a,U b,U req){return req;}
static void stop13(U a,U b){trace->stopped13++;}
static void start13(U self,U cmd){
 trace->started13++;
 U client=send9(self,"client"),data=0,response=0;
 const char*url=(void*)send9(url10,"UTF8String");
 if(url&&strnlen(url,8192)<8192){
 strcpy(trace->url10,url);
 trace->net10=1;
 while(trace->net10==1){checkpoint();struct timespec ts={0,2000000};static int pause10;syscall(SYS_futex,&pause10,FUTEX_WAIT_PRIVATE,0,&ts,NULL,0);}
 if(trace->status10>=100&&trace->status10<=599&&trace->size10<=sizeof trace->body10){
 U (*cls)(const char*)=(void*)0x7ff802a2ca26;
 U body=((U(*)(U,U,void*,U))0x7ff802a28080)(cls("NSData"),sel9("dataWithBytes:length:"),trace->body10,trace->size10);
 char *metadata=trace->metadata11;
 const char *names[]={"Content-Type","Content-Language","Date","Cache-Control"};
 U headers=send9(cls("NSMutableDictionary"),"dictionary");
 for(int i=0;i<4;i++){
 char *v=metadata+8200+256*i;
 if(*v&&strnlen(v,256)<256){
 ((Imp)0x7ff802a28080)(headers,sel9("setObject:forKey:"),string11(v),string11(names[i]),0,0);
 trace->headers11++;
 }
 }
 U final=*metadata&&strnlen(metadata,8192)<8192?string11(metadata):url10;
 U version=string11(metadata[8194]=='1'?"HTTP/1.1":"HTTP/1.0");
 memset(metadata,0,9224);
 U target=((U(*)(U,U,U))0x7ff802a28080)(cls("NSURL"),sel9("URLWithString:"),final);
 U result=((U(*)(U,U,U,U,U,U))0x7ff802a28080)(send9(cls("NSHTTPURLResponse"),"alloc"),sel9("initWithURL:statusCode:HTTPVersion:headerFields:"),target,trace->status10,version,headers);
 if(body&&result){response=send9(result,"autorelease");data=body;}
 memset(trace->body10,0,sizeof trace->body10);
 }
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
static U session13(void){
 U cls=((U(*)(U,const char*,U))0x7ff802a2f6d0)(cl10("NSURLProtocol"),"LinuxInitialGET13",0);
 if(!cls)return 0;
 U meta=*(U*)cls;
 const char*names[]={"canInitWithRequest:","canonicalRequestForRequest:","startLoading","stopLoading"};
 U methods[]={(U)accept13,(U)canonical13,(U)start13,(U)stop13};
 const char*types[]={"c@:@","@@:@","v@:","v@:"};
 for(int j=0;j<4;j++)if(!((char(*)(U,U,U,const char*))0x7ff802a2fa2b)(j<2?meta:cls,sel9(names[j]),methods[j],types[j]))return 0;
 ((void(*)(U))0x7ff802a2bfde)(cls);
 U config=send9(cl10("NSURLSessionConfiguration"),"ephemeralSessionConfiguration");
 U list=call13(cl10("NSArray"),sel9("arrayWithObject:"),cls,0,0,0);
 call13(config,sel9("setProtocolClasses:"),list,0,0,0);
 return call13(cl10("NSURLSession"),sel9("sessionWithConfiguration:"),config,0,0,0);
}
static void completed10(U self,U data,U response,U error){
 trace->callbacks++;
 ((void(*)(U,U,U,U))((U*)original10)[2])(original10,data,response,error);
 trace->completed++;
 ((void(*)(U))0x7ff802b43f2d)(original10);
}
static U descriptor10[]={0,32};
static U completion10[]={0x7ff8437b77f0,1UL<<28,(U)completed10,(U)descriptor10};
