// Backport synchronous reply ownership from darling-libxpc fc44a29.
// Only loaded in the version-pinned disposable test prefix.
extern Class objc_getClass(const char *);
extern SEL sel_registerName(const char *);
extern void *class_getInstanceMethod(Class,SEL);
extern void *method_setImplementation(void *,void *);
extern id objc_retain(id);
static int (*sendOriginal)(id,SEL,id,id*,unsigned long long);
static int ownedReply(id obj,SEL sel,id msg,id *reply,unsigned long long flags){
 int status=sendOriginal(obj,sel,msg,reply,flags);
 if(status==0 && reply && *reply)objc_retain(*reply);
 return status;
}
__attribute__((constructor)) static void setup(void){
 Class cls=objc_getClass("OS_xpc_pipe");
 void *m=class_getInstanceMethod(cls,sel_registerName("sendMessage:withSynchronousReply:flags:"));
 if(m)sendOriginal=method_setImplementation(m,(void*)ownedReply);
}

// Metadata only. Track the blocked service, never message contents.
extern const char *xpc_connection_get_name(id);
extern int strncmp(const char*,const char*,unsigned long);
extern long write(int,const void*,unsigned long);
static id (*syncOriginal)(id,SEL,id);
static id traceSync(id conn,SEL sel,id msg){
 const char *name=xpc_connection_get_name(conn);
 if(name&&!strncmp(name,"com.apple.",10)){
  unsigned i=0;while(name[i] && i<80)i++;
  write(2,name,i);write(2,"\n",1);
 }
 id result=syncOriginal(conn,sel,msg);
 write(2,"returned\n",9);
 return result;
}
__attribute__((constructor)) static void monitorService(void){
 void *m=class_getInstanceMethod(objc_getClass("OS_xpc_connection"),sel_registerName("sendMessageWithSynchronousReply:"));
 if(m)syncOriginal=method_setImplementation(m,(void*)traceSync);
}

// Private disposable session configuration, no shared persistent stores.
extern Class object_getClass(id);
extern signed char class_addMethod(Class,SEL,void*,const char*);
@interface Config
+ (id)defaultSessionConfiguration;
- (void)setURLCache:(id)x;
- (void)setURLCredentialStorage:(id)x;
- (void)setHTTPCookieStorage:(id)x;
- (void)setHTTPShouldSetCookies:(signed char)b;
- (void)setRequestCachePolicy:(unsigned long)p;
@end
static id temporaryConfig(id cls,SEL sel){
 Config *cfg=[cls defaultSessionConfiguration];
 [cfg setURLCache:0];
 [cfg setURLCredentialStorage:0];
 [cfg setHTTPCookieStorage:0];
 [cfg setHTTPShouldSetCookies:0];
 [cfg setRequestCachePolicy:1];
 return cfg;
}
__attribute__((constructor)) static void configAPI(void){
 Class meta=object_getClass((id)objc_getClass("NSURLSessionConfiguration"));
 SEL s=sel_registerName("ephemeralSessionConfiguration");
 if(meta&&!class_getInstanceMethod(meta,s))class_addMethod(meta,s,(void*)temporaryConfig,"@@:");
}

// Hold peer until dispatch's autorelease pool drains after the cancellation callback.
extern id objc_autorelease(id);
static void (*removeOriginal)(id,SEL,id);
static void removePeer(id server,SEL sel,id peer){
 objc_autorelease(objc_retain(peer));
 removeOriginal(server,sel,peer);
 write(2,"peer removed\n",13);
}
__attribute__((constructor)) static void lifetime161(void){
 void *m=class_getInstanceMethod(objc_getClass("OS_xpc_connection"),sel_registerName("removeServerPeer:"));
 if(m)removeOriginal=method_setImplementation(m,(void*)removePeer);
}
#include "config161.h"
#include "url161.h"
#include "task162.h"
