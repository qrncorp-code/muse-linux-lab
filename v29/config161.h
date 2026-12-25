// Match Darling CFNetwork configuration metadata semantics (e447aba).
// Only carry the caller-provided immutable metadata for this object's lifetime.
extern id objc_getAssociatedObject(id,const void*);
extern void objc_setAssociatedObject(id,const void*,id,unsigned long);
static char metadataKey;
@interface Metadata161
- (unsigned long)length;
@end
static id sourceData(id cfg,SEL s){
 return objc_getAssociatedObject(cfg,&metadataKey);
}
static void setSourceData(id cfg,SEL s,id data){
 objc_setAssociatedObject(cfg,&metadataKey,[data length]==32?data:0,0x303);
}
__attribute__((constructor)) static void sourceProperties(void){
 Class cls=objc_getClass("NSURLSessionConfiguration");
 SEL get=sel_registerName("_sourceApplicationAuditTokenData");
 SEL set=sel_registerName("set_sourceApplicationAuditTokenData:");
 if(cls&&!class_getInstanceMethod(cls,get)&&!class_getInstanceMethod(cls,set)){
  class_addMethod(cls,get,(void*)sourceData,"@@:");
  class_addMethod(cls,set,(void*)setSourceData,"v@:@");
 }
}
