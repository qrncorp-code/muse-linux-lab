// Preserve the config notification text, never dereference dynamic string arguments.
extern int strcmp(const char*,const char*),dprintf(int,const char*,...);
extern void _os_log_impl(void*,void*,unsigned char,const char*,void*,unsigned);
static void configLog(void*d,void*l,unsigned char t,const char*f,void*b,unsigned n){
 if(f&&(!strcmp(f,"failed to establish notification for %{public}s: %u")||!strcmp(f,"skipping further reads. no %{public}s found: %@")||!strcmp(f,"have %{public}s. will need to read."))){
  dprintf(2,"config level=%u template=%s\n",t,f);
  return;
 }
 _os_log_impl(d,l,t,f,b,n);
}
__attribute__((used,section("__DATA,__interpose"))) static const struct {void *shim,*original;} entry={(void*)configLog,(void*)_os_log_impl};
