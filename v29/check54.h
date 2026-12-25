static U storage55(U,int);
// One application-owned WebKit fetch, no caller-supplied URL or headers.
static U completion54;
static struct lane27 *lane54;
static const char checkurl54[]="https://muse.ai/api/auth/check";
#define m54 ((Imp)0x7ff802a28080)
static U str54(const char*s){return m54(cl10("NSString"),sel9("stringWithUTF8String:"),(U)s,0,0,0);}
static void finish54(U value){
 U block=completion54; completion54=0;
 if(!block)return;
 ((void(*)(U,U,U))((U*)block)[2])(block,value,0);
 ((void(*)(U))0x7ff802b43f2d)(block);
}
static void cookies54(U b,U array){
 if(!completion54||lane54)return;
 U url=m54(cl10("NSURL"),sel9("URLWithString:"),str54(checkurl54),0,0,0);
 U list=send9(cl10("NSMutableArray"),"array");
 for(U i=0;i<send9(array,"count")&&i<512;i++){
  U c=m54(array,sel9("objectAtIndex:"),i,0,0,0);
  const char *domain=(void*)send9(send9(c,"domain"),"UTF8String");
  const char *path=(void*)send9(send9(c,"path"),"UTF8String");
  if(!domain||!path||(strcmp(domain,"muse.ai")&&strcmp(domain,".muse.ai"))||!(send9(c,"isSecure")&1))continue;
  if(strcmp(path,"/")&&strcmp(path,"/api")&&strcmp(path,"/api/")&&strcmp(path,"/api/auth")&&strcmp(path,"/api/auth/")&&strcmp(path,"/api/auth/check"))continue;
  U expiry=send9(c,"expiresDate");
  if(expiry&&((double(*)(U,U))0x7ff802a28080)(expiry,sel9("timeIntervalSinceNow"))<=0)continue;
  m54(list,sel9("addObject:"),c,0,0,0);
 }
 U fields=m54(cl10("NSHTTPCookie"),sel9("requestHeaderFieldsWithCookies:"),list,0,0,0);
 U h=m54(fields,sel9("objectForKey:"),str54("Cookie"),0,0,0);
 const char *s=(void*)send9(h,"UTF8String");
 if(!url||!s||!*s||strnlen(s,4096)>=4096||!(lane54=acquire27(trace->lanes))){finish54(0);return;}
 lane54->plen22=sizeof(checkurl54)-1;
 memcpy(lane54->purl22,checkurl54,sizeof(checkurl54));
 memset(lane54->fields22,0,sizeof lane54->fields22);
 strcpy(lane54->fields22+20480,s);
 strcpy(lane54->fields22,"https://muse.ai/");
 lane54->psize22=0;
 lane54->post22=1;
}
static void poll54(void){
 struct lane27 *p=lane54;
 if(!p||p->post22!=2)return;
 U value=0;
 if(p->code22>=100&&p->code22<600&&p->got22<=sizeof p->reply22){
  U data=m54(cl10("NSData"),sel9("dataWithBytes:length:"),(U)p->reply22,p->got22,0,0);
  U json=m54(cl10("NSJSONSerialization"),sel9("JSONObjectWithData:options:error:"),data,4,0,0);
  U null=send9(cl10("NSNull"),"null");
  value=send9(cl10("NSMutableDictionary"),"dictionary");
  U status=m54(cl10("NSNumber"),sel9("numberWithInt:"),p->code22,0,0,0);
  m54(value,sel9("setObject:forKey:"),status,str54("status"),0,0);
  m54(value,sel9("setObject:forKey:"),json?json:null,str54("body"),0,0);
  m54(value,sel9("setObject:forKey:"),null,str54("retryAfter"),0,0);
 }
 memset(p->reply22,0,sizeof p->reply22);lane54=0;p->post22=0;
 finish54(value);
}
static int probe54(U view,U body,U block){
 if(!block||completion54||!relayURL)return 0;
 const char *origin=(void*)send9(send9(relayURL,"absoluteString"),"UTF8String");
 if(!origin||strcmp(origin,"https://muse.ai/"))return 0;
 const char *src=(void*)send9(body,"UTF8String");
 if(!src||!strstr(src,"fetch('/api/auth/check'")||!strstr(src,"credentials: 'include'")||!strstr(src,"method: 'POST'"))return 0;
 U store=send9(send9(send9(view,"configuration"),"websiteDataStore"),"httpCookieStore");
 if(!store)return 0;
 U jar=storage55(store,0);
 if(jar){completion54=((U(*)(U))0x7ff802b43c9c)(block);if(!completion54)return 0;cookies54(0,send9(jar,"cookies"));return 1;}
 static U desc[]={0,32};
 static U global[4];global[0]=cl10("__NSGlobalBlock__");global[1]=1UL<<28;global[2]=(U)cookies54;global[3]=(U)desc;
 if(!global[0]||!(completion54=((U(*)(U))0x7ff802b43c9c)(block)))return 0;
 m54(store,sel9("getAllCookies:"),(U)global,0,0,0);
 return 1;
}
#undef m54
