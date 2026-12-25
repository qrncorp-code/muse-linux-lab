// Test-only ownership trace. Retain no objects and print no addresses or payloads.
typedef struct {U object,stack[14];const char *cls;} Record157;
static Record157 records157[16384];
static unsigned next157;
extern void *objc_getClass(const char*), *sel_registerName(const char*),*class_getInstanceMethod(void*,void*),*method_setImplementation(void*,void*);
extern const char *object_getClassName(void*);
static void (*dealloc157)(void*,void*);
static void record157(void *obj,void *cmd){
 unsigned pos=__atomic_fetch_add(&next157,1,__ATOMIC_RELAXED)%16384;
 Record157 *r=records157+pos;
 r->object=0;
 r->cls=object_getClassName(obj);
 r->stack[0]=(U)__builtin_return_address(0);
 r->stack[1]=0;
 __atomic_store_n(&r->object,(U)obj,__ATOMIC_RELEASE);
 dealloc157(obj,cmd);
}
static void install157(void){
 void *method=class_getInstanceMethod(objc_getClass("NSObject"),sel_registerName("dealloc"));
 if(method)dealloc157=method_setImplementation(method,(void*)record157);
}
static void match157(U object){
 for(unsigned i=0;i<16384&&i<next157;i++){
  Record157 *r=&records157[(next157-1-i)%16384];
  if(__atomic_load_n(&r->object,__ATOMIC_ACQUIRE)!=object)continue;
  write(fd,"prior dealloc ",14);
  unsigned n=0;
  if(r->cls){while(n<72&&r->cls[n])n++;write(fd,r->cls,n);}
  write(fd,"\n",1);
  for(int j=0;j<14&&r->stack[j];j++)frame(r->stack[j]);
  return;
 }
 if(next157)write(fd,"no dealloc match\n",17);else write(fd,"no samples\n",11);
}
