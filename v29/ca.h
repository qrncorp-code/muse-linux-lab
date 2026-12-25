static U (*original_context)(U,U,unsigned,U);
static U local_context(U cls,U cmd,unsigned cid,U opts){
 trace->ca++;trace->ccid=cid;
 U v=original_context(cls,cmd,cid,opts);
 if(v||cid!=xid)return v;
 U s=sel9("localContextWithOptions:");
 if(!((U(*)(U,U))0x7ff802a2e9e4)(cls,s))return 0;
 trace->fallback++;
 v=((U(*)(U,U,U))0x7ff802a28080)(cls,s,opts);
 if(v)trace->local++;
 return v;
}
static void probe_ca(void){
 U cls=((U(*)(const char*))0x7ff802a2ca26)("CAContext");
 U m=((U(*)(U,U))0x7ff802a2e9e4)(cls,sel9("contextWithCGSConnection:options:"));
 if(m)original_context=((void*(*)(U,void*))0x7ff802a35a86)(m,local_context);
}
