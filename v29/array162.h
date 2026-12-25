// Track single CoreFoundation elements constructed during the issuer callback.
static _Thread_local id callbackOwner;
static char parentKey162;
extern const char *object_getClassName(id);
extern long CFGetRetainCount(id);
static id (*createArray)(id,SEL,const id*,unsigned long);
static id observe162(id cls,SEL sel,const id *items,unsigned long count){
 id array=createArray(cls,sel,items,count);
 if(callbackOwner&&count==1&&items[0]&&!strcmp(object_getClassName(items[0]),"__NSCFType")){
  objc_setAssociatedObject(callbackOwner,&parentKey162,array,01401);
  write(2,"callback array owned\n",21);
 }
 return array;
}
__attribute__((constructor)) static void arrays162(void){
 Class meta=object_getClass((id)objc_getClass("NSArray"));
 void *m=class_getInstanceMethod(meta,sel_registerName("arrayWithObjects:count:"));
 if(m)createArray=method_setImplementation(m,(void*)observe162);
}
// Preserve the two ordinary collections while their owner lives.
@interface NSObject (Cache162)
- (id)_clientSessionMap;
- (id)_clientLRUList;
@end
static char mapKey162,listKey162;
static id (*initCache)(id,SEL,id);
static id cache162(id obj,SEL sel,id delegate){
 id cache=initCache(obj,sel,delegate);
 if([cache respondsToSelector:@selector(_clientSessionMap)]&&[cache respondsToSelector:@selector(_clientLRUList)]){
  objc_setAssociatedObject(cache,&mapKey162,[cache _clientSessionMap],01401);
  objc_setAssociatedObject(cache,&listKey162,[cache _clientLRUList],01401);
  write(2,"cache owned\n",12);
 }
 return cache;
}
__attribute__((constructor)) static void cacheLifetime162(void){
 Class cls=objc_getClass("TrustURLSessionCache");
 void *m=class_getInstanceMethod(cls,sel_registerName("initWithDelegate:"));
 if(m)initCache=method_setImplementation(m,(void*)cache162);
}
