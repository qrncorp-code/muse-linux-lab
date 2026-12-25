// Never log URL strings, bodies, request headers or cookie values.
static Imp original16[8];
#define OBSERVE16(i) static U request##i(U a,U b,U c,U d,U e,U f){__atomic_fetch_add(trace->request16+i,1,__ATOMIC_RELAXED);return original16[i](a,b,c,d,e,f);}
OBSERVE16(0) OBSERVE16(1) OBSERVE16(2) OBSERVE16(3)
OBSERVE16(4) OBSERVE16(5) OBSERVE16(6)  
static U request7(U a,U b,U c,U d,U e,U f){
 unsigned index=__atomic_fetch_add(trace->request16+7,1,__ATOMIC_RELAXED);
 if(index<32){
 U req=send9(a,"originalRequest"),url=send9(req,"URL");
 const char*host=(void*)send9(send9(url,"host"),"UTF8String");
 const char*verb=(void*)send9(send9(req,"HTTPMethod"),"UTF8String");
 const char*known[]={"www.facebook.com","graph.facebook.com","graph.meta.com","www.meta.com","api.meta.com","graph.instagram.com","api.muse.ai","www.instagram.com","accountscenter.meta.com","graph.workplace.com","graph.oculus.com","graph.facebook.net","gateway.facebook.com","www.muse.ai","graph.meta.ai","www.meta.ai","api.meta.ai","auth.meta.com","auth.muse.ai","hatch-api.meta.ai","meta.graph.meta.com","od.graph.meta.com","vm.muse.ai","muse.ai","agent.meta.ai","rupload.meta.ai"};
 unsigned k=0;
 if(host)for(unsigned j=0;j<sizeof known/sizeof known[0];j++)if(!strcmp(host,known[j]))k=j+1;
 trace->out21[index]=(typeof(trace->out21[0])){trace->frames,k,verb&&!strcmp(verb,"GET")?1:verb&&!strcmp(verb,"POST")?2:0,-1,0,0};
 pending21[index]=send9(a,"retain");
 }
 return original16[7](a,b,c,d,e,f);
}
static void requests16(void){
 const char*methods[]={"dataTaskWithRequest:","dataTaskWithURL:","dataTaskWithURL:completionHandler:","webSocketTaskWithRequest:","webSocketTaskWithURL:","uploadTaskWithRequest:fromData:","uploadTaskWithRequest:fromData:completionHandler:","resume"};
 Imp targets[]={request0,request1,request2,request3,request4,request5,request6,request7};
 for(int i=0;i<8;i++){
 U m=((U(*)(U,U))0x7ff802a2ea3b)(cl10(i==7?"NSURLSessionTask":"NSURLSession"),sel9(methods[i]));
 if(m)original16[i]=((Imp(*)(U,Imp))0x7ff802a35a86)(m,targets[i]);
 if(original16[i])trace->requestMask16|=1<<i;
 }
}
