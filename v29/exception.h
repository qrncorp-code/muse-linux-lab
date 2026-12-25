typedef void *(*Pre)(void*);
static Pre original;
static void *inspect_exception(void *object){
 static _Thread_local int active;
 if(!active){
  active=1;
  U *fp=__builtin_frame_address(0);for(int j=0;j<24;j++){trace->exc[j]=fp[1];if(fp[0]<=(U)fp||fp[0]-(U)fp>16384)break;fp=(U*)fp[0];}
  void* (*send)(void*,void*)=(void*)0x7ff802a28080;
  void* (*sel)(const char*)=(void*)0x7ff802a2e889;
  void *reason=send(object,sel("reason"));
  const char *utf=send(reason,sel("UTF8String"));
  if(utf){size_t n=strnlen(utf,1499);memcpy(trace->reason13,utf,n);trace->reason13[n]=0;trace->exceptions13++;}
  active=0;
 }
 return original?original(object):object;
}
