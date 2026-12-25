// Standalone Darwin API comparison. Only public server certificates on stdin.
typedef const void *Ref;
extern const char kCFTypeArrayCallBacks[];
extern int SecTrustEvaluate(Ref,unsigned*);
extern Ref CFDataCreate(Ref,const unsigned char*,long),SecCertificateCreateWithData(Ref,Ref);
extern Ref CFStringCreateWithCString(Ref,const char*,unsigned),CFArrayCreate(Ref,Ref*,long,Ref);
extern Ref SecPolicyCreateSSL(unsigned char,Ref);
extern int SecTrustCreateWithCertificates(Ref,Ref,Ref*);
extern unsigned char SecTrustEvaluateWithError(Ref,Ref*);
extern long CFErrorGetCode(Ref),read(int,void*,unsigned long);
extern long write(int,const void*,unsigned long);
extern int fflush(void*);
extern int printf(const char*,...);
static int exact(unsigned char *p,unsigned n){
 while(n){long got=read(0,p,n);if(got<=0)return 0;p+=got;n-=got;}
 return 1;
}
extern int SecTrustSetNetworkFetchAllowed(Ref,unsigned char);
extern void CFRelease(Ref);
extern unsigned sleep(unsigned);
// Generated offline fixtures only. Never return a decision to the running client.
extern Ref SecTrustDeserialize(Ref,Ref*);
extern double SecTrustGetVerifyTime(Ref);
extern Ref SecTrustSerialize(Ref,Ref*);
extern long CFDataGetLength(Ref);
extern const void *CFDataGetBytePtr(Ref);
static int sendAll(const unsigned char *p,unsigned n){
 while(n){long k=write(1,p,n);if(k<=0)return 0;n-=k;p+=k;}return 1;
}
// Isolated public certificate fixtures only. Only transport the evaluate operation.
typedef unsigned long long U;
extern Ref xpc_connection_create_mach_service(const char*,Ref,U);
extern void xpc_connection_set_event_handler(Ref,void(^)(Ref)),xpc_connection_resume(Ref);
extern Ref xpc_connection_send_message_with_reply_sync(Ref,Ref),xpc_get_type(Ref);
extern Ref CFPropertyListCreateWithData(Ref,Ref,int,void*,Ref*),CFPropertyListCreateData(Ref,Ref,long,unsigned long,Ref*);
extern Ref _CFXPCCreateXPCObjectFromCFObject(Ref),_CFXPCCreateCFObjectFromXPCObject(Ref);
extern void xpc_release(Ref),xpc_dictionary_set_uint64(Ref,const char*,U);
extern Ref xpc_dictionary_create(const char**,Ref*,unsigned long),xpc_dictionary_get_value(Ref,const char*);
extern void xpc_dictionary_set_value(Ref,const char*,Ref);
extern int dprintf(int,const char*,...);
extern const char _xpc_type_dictionary[];
extern void xpc_dictionary_set_double(Ref,const char*,double);
extern double xpc_dictionary_get_double(Ref,const char*);
extern void xpc_connection_cancel(Ref);
int main(void){
 const char *keys[]={"verifyDate","certificates","policies","keychainsAllowed"};
 Ref conn=xpc_connection_create_mach_service("com.apple.trustd.agent",0,0);
 if(!conn)return 1;
 xpc_connection_set_event_handler(conn,^(Ref obj){(void)obj;});
 xpc_connection_resume(conn);
 for(unsigned seq=1;seq;seq++){
  unsigned char h[12],data[65536];
  long got=read(0,h,1);
  if(!got)break;
  unsigned id,n;
  if(got!=1||!exact(h+1,11)||__builtin_memcmp(h,"MT03",4))return 2;
  __builtin_memcpy(&id,h+4,4);__builtin_memcpy(&n,h+8,4);
  if(id!=seq)return 2;
  if(n<24||n>sizeof data||!exact(data,n))return 3;
  U op,attr;__builtin_memcpy(&op,data,8);__builtin_memcpy(&attr,data+8,8);
  if(op!=8)return 4;
  Ref req=xpc_dictionary_create(0,0,0);
  xpc_dictionary_set_uint64(req,"operation",op);
  xpc_dictionary_set_uint64(req,"attribution",attr);
  double when;__builtin_memcpy(&when,data+16,8);xpc_dictionary_set_double(req,keys[0],when);if(xpc_dictionary_get_double(req,keys[0])!=when)return 21;unsigned pos=24;
  for(int i=1;i<4;i++){
   if(n-pos<4)return 5;
   unsigned size;__builtin_memcpy(&size,data+pos,4);pos+=4;
   if(!size||size>n-pos)return 6;
   Ref bytes=CFDataCreate(0,data+pos,size);pos+=size;
   Ref cf=CFPropertyListCreateWithData(0,bytes,0,0,0);
   Ref val=cf?_CFXPCCreateXPCObjectFromCFObject(cf):0;
   if(!val)return 10+i;
   xpc_dictionary_set_value(req,keys[i],val);
   xpc_release(val);CFRelease(cf);CFRelease(bytes);
  }
  if(pos!=n)return 14;
  Ref reply=xpc_connection_send_message_with_reply_sync(conn,req);
  xpc_release(req);
  if(!reply||xpc_get_type(reply)!=_xpc_type_dictionary)return 15;
  if(!xpc_dictionary_get_value(reply,"result"))return 16;
  Ref dict=_CFXPCCreateCFObjectFromXPCObject(reply);
  if(!dict)return 17;
  Ref out=CFPropertyListCreateData(0,dict,200,0,0);
  if(!out)return 18;
  long len=CFDataGetLength(out);
  if(len<=0||len>65536)return 19;
  unsigned size173=len;__builtin_memcpy(h+8,&size173,4);
  if(!sendAll(h,12)||!sendAll(CFDataGetBytePtr(out),len))return 20;
  CFRelease(out);CFRelease(dict);xpc_release(reply);
 }
 xpc_connection_cancel(conn);xpc_release(conn);
 return 0;
}
