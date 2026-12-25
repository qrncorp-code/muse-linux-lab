static char queueKey,delegateKey,taskKey,serverKey,timerKey;
// Only used in a disposable public CA fixture. Delegate-driven GET, no user data.
extern void *dispatch_get_global_queue(long,unsigned long);
extern void dispatch_async(void *,void (^)(void));
@interface NSObject (API161)
- (id)copy;
- (id)taskId;
- (id)contextForTask:(id)taskId;
- (id)_taskContextMap;
- (id)_serverMap;
- (id)_timerMap;
- (id)URL;
- (id)absoluteString;
- (const char*)UTF8String;
- (id)HTTPMethod;
- (id)delegate;
- (id)delegateQueue;
- (void)addOperationWithBlock:(void (^)(void))block;
+ (id)sendSynchronousRequest:(id)req returningResponse:(id*)resp error:(id*)error;
+ (id)errorWithDomain:(id)domain code:(long)code userInfo:(id)info;
- (signed char)respondsToSelector:(SEL)sel;
- (void)URLSession:(id)s dataTask:(id)t didReceiveData:(id)data;
- (void)URLSession:(id)s task:(id)t didCompleteWithError:(id)e;
@end
extern int strcmp(const char*,const char*);
@interface Transfer161:NSObject {
 id session,request,response,failure,label;
 unsigned long number;
 int state;
}
@end
#include "fetch161.h"
#include "array162.h"
static unsigned long nextID;
@implementation Transfer161
- (id)initWithSession:(id)s request:(id)r {
 if((self=[super init])){
  session=[s retain];request=[r copy];state=1;
  id owner=objc_getAssociatedObject(s,&delegateKey);
  if([owner respondsToSelector:@selector(_taskContextMap)])objc_setAssociatedObject(owner,&taskKey,[owner _taskContextMap],01401);
  if([owner respondsToSelector:@selector(_serverMap)])objc_setAssociatedObject(owner,&serverKey,[owner _serverMap],01401);
  if([owner respondsToSelector:@selector(_timerMap)])objc_setAssociatedObject(owner,&timerKey,[owner _timerMap],01401);
  number=__atomic_add_fetch(&nextID,1,__ATOMIC_RELAXED);
 }
 return self;
}
- (id)currentRequest{return request;}
- (id)originalRequest{write(2,"original\n",9);return request;}
- (id)response{return response;}
- (id)error{return failure;}
- (id)taskDescription{return label;}
- (void)setTaskDescription:(id)x{id old=label;label=[x copy];[old release];}
- (unsigned long)taskIdentifier{return number;}
- (unsigned long)state{return __atomic_load_n(&state,__ATOMIC_ACQUIRE);}
- (void)cancel{int v=0;__atomic_compare_exchange_n(&state,&v,2,0,5,5);}
- (void)resume{
 int v=1;
 if(!__atomic_compare_exchange_n(&state,&v,0,0,5,5))return;
 dispatch_async(dispatch_get_global_queue(0,0),^{
  @autoreleasepool {
   id resp=0,err=0,data=0;
   const char *url=[[[request URL] absoluteString] UTF8String];
   const char *method=[[request HTTPMethod] UTF8String];
   if(method&&!strcmp(method,"GET")&&url&&(!strcmp(url,"http://cacerts.digicert.com/DigiCertGlobalRootG2.crt")||!strcmp(url,"http://cacerts.digicert.com/DigiCertGlobalG2TLSRSASHA2562020CA1-1.crt"))){
    write(2,"issuer GET\n",11);
    data=fetch161(request,url,&resp,&err);
   }
   if(!data&&!err)err=[objc_getClass("NSError") errorWithDomain:@"NSURLErrorDomain" code:-1008 userInfo:0];
   response=[resp retain];failure=[err retain];
   void (^done)(void)=^{
    int old=__atomic_exchange_n(&state,3,5);
    id delegate=objc_getAssociatedObject(session,&delegateKey);
    if([request respondsToSelector:@selector(taskId)]&&[request taskId])write(2,"request id OK\n",14);
    if(old==2){[failure release];failure=[[objc_getClass("NSError") errorWithDomain:@"NSURLErrorDomain" code:-999 userInfo:0] retain];}
    if(data&&!failure&&[delegate respondsToSelector:@selector(URLSession:dataTask:didReceiveData:)])
     [delegate URLSession:session dataTask:self didReceiveData:data];
    if([delegate respondsToSelector:@selector(URLSession:task:didCompleteWithError:)]){
     write(2,failure?"issuer error\n":"issuer reply\n",13);
     id previousOwner=callbackOwner;
     if([delegate respondsToSelector:@selector(contextForTask:)])callbackOwner=[delegate contextForTask:[request taskId]];
     [delegate URLSession:session task:self didCompleteWithError:failure];
     callbackOwner=previousOwner;
    }
   };
   id queue=objc_getAssociatedObject(session,&queueKey);if(queue)[queue addOperationWithBlock:done];else done();
  }
 });
}
- (void)dealloc{[label release];[failure release];[response release];[request release];[session release];[super dealloc];}
@end
static id makeTask(id session,SEL s,id request){
 return [[[Transfer161 alloc] initWithSession:session request:request] autorelease];
}
__attribute__((constructor)) static void transfer161(void){
 Class cls=objc_getClass("__NSCFURLSession");
 void *m=class_getInstanceMethod(cls,sel_registerName("dataTaskWithRequest:"));
 if(m&&!class_getInstanceMethod(objc_getClass("NSURLSessionDataTask"),sel_registerName("initWithRequest:completionHandler:")))method_setImplementation(m,(void*)makeTask);
}

// The installed subclass has different storage than its superclass.
// Preserve the queue and delegate passed by the caller.
static id (*originalInit161)(id,SEL,id,id,id);
static id saveSession161(id obj,SEL sel,id config,id delegate,id queue){
 id s=originalInit161(obj,sel,config,delegate,queue);
 if(s){
  objc_setAssociatedObject(s,&queueKey,queue,01401);
  objc_setAssociatedObject(s,&delegateKey,delegate,01401);
 }
 return s;
}
__attribute__((constructor)) static void session161(void){
 Class cls=objc_getClass("__NSCFURLSession");
 void *m=class_getInstanceMethod(cls,sel_registerName("initWithConfiguration:delegate:delegateQueue:"));
 if(m)originalInit161=method_setImplementation(m,(void*)saveSession161);
}
