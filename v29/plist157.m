// Missing Foundation API on Darling. Do not replace an existing implementation.
typedef signed char BOOL;
extern Class objc_getClass(const char *);
extern SEL sel_registerName(const char *);
extern void *class_getInstanceMethod(Class,SEL);
extern BOOL class_addMethod(Class,SEL,id(*)(id,SEL,...),const char *);
extern id CFPropertyListCreateData(void*,id,long,unsigned long,id*);
extern void CFRelease(id);
extern id objc_autorelease(id);
@interface NSData
- (BOOL)writeToURL:(id)url options:(unsigned long)flags error:(id*)error;
@end
static BOOL save(id object,SEL sel,id url,id *error){
 id failure=0;
 NSData *data=CFPropertyListCreateData(0,object,100,0,&failure);
 if(!data){
  if(failure){
   if(error)*error=objc_autorelease(failure);
   else CFRelease(failure);
  }
  return 0;
 }
 BOOL ok=[data writeToURL:url options:1 error:error];
 CFRelease(data);
 return ok;
}
__attribute__((constructor)) static void install155(void){
 SEL s=sel_registerName("writeToURL:error:");
 const char *names[]={"NSDictionary","NSArray"};
 for(int i=0;i<2;i++){
  Class cls=objc_getClass(names[i]);
  if(cls&&!class_getInstanceMethod(cls,s))
   class_addMethod(cls,s,(id(*)(id,SEL,...))save,"c@:@^@");
 }
}
