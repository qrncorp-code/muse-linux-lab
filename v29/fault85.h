// Emit only categorical crash data, never guest strings or register contents.
static const char *where85(U address,U arena){
 if(address<65536)return "low";
 if(address>=0x800000000000UL)return "upper";
 if(arena && address>=arena && address-arena<ANON_CAP)return "arena";
 if(address>=0x7ff800000000UL && address<0x7ff826c30000UL)return "cache";
 if(address>=0x100000000UL && address<0x104000000UL)return "app";
 return "other";
}
static void describe85(int sig,U rip,U addr,U arg,int code,unsigned role,U arena){
 if(sig!=SIGSEGV)return;
 const char *op=rip==0x7ff802b531e4UL && addr==arg+144?"xpc-field":"other";
 printf("Fault85 op=%s area=%s access=%s role=%s\n",op,where85(addr,arena),
  code==SEGV_MAPERR?"unmapped":code==SEGV_ACCERR?"protected":"other",
  role==1?"main":role==2?"worker":role==3?"native":"other");
}
