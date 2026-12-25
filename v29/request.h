#include "fallback.h"
static _Atomic U firstTask;
static _Atomic U pending21[32];
static void task_state(void){
 for(unsigned i=0;i<32;i++){
 U task=pending21[i];if(!task)continue;
 int state=send9(task,"state");
 trace->out21[i].state=state;
 if(state==3){
 U response=send9(task,"response"),err=send9(task,"error");
 if(err)trace->out21[i].error=(int)send9(err,"code");
 if(response&&(((Imp)0x7ff802a28080)(response,sel9("respondsToSelector:"),sel9("statusCode"),0,0,0)&1))trace->out21[i].http=send9(response,"statusCode");
 pending21[i]=0;send9(task,"release");
 }
 }
 U t=firstTask;if(!t)return;trace->state10=send9(t,"state");U err=send9(t,"error");if(err)trace->error10=send9(err,"code");}
static U svc6(U a,U b,U req,U block,U e,U f){
 trace->services[6]++;
 U url=send9(req,"URL");
 const char*host=(void*)send9(send9(url,"host"),"UTF8String");
 if(host){size_t n=strnlen(host,128);if(n<128&&strspn(host,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-")==n)memcpy(trace->domain,host,n+1);}
 const char*method=(void*)send9(send9(req,"HTTPMethod"),"UTF8String");if(method)trace->method=!strcmp(method,"GET")?1:!strcmp(method,"POST")?2:3;trace->hasbody=!!send9(req,"HTTPBody");trace->hasquery=!!send9(url,"query");trace->hasblock=!!block;
 if(!trace->tasks&&block&&trace->method==1&&!trace->hasbody&&!strcmp(trace->domain,"www.facebook.com")){original10=((U(*)(U))0x7ff802b43c9c)(block);url10=send9(send9(url,"absoluteString"),"copy");if(original10&&url10){U session=session13();if(session)a=session;block=(U)completion10;}}
 U task=service[6](a,b,req,block,e,f);
 if(task&&!trace->tasks++)firstTask=send9(task,"retain");
 return task;
}
