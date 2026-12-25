// Muse 18.2 x86_64 TLV ABI. A descriptor call must preserve registers except RAX.
_Thread_local unsigned char muse_tls[0x3160] __attribute__((aligned(64)));
__attribute__((naked)) static void *tlv_get(void*descriptor){
 __asm__("mov %fs:0,%rax; lea muse_tls@tpoff(%rax),%rax; add 16(%rdi),%rax; ret");
}
static void tls_init(void){
 memcpy(muse_tls,(void*)0x104d37ca0,0x148);
 memset(muse_tls+0x148,0,0x3018);
}
static void tlv_setup(void){
 tls_init();
 U *desc=(U*)0x104c4f090;
 for(int i=0;i<117;i++,desc+=3){
  assert(desc[0]==0x7ff802a7e3d0 && desc[2]<sizeof muse_tls);
  desc[0]=(U)tlv_get;
  assert(((void*(*)(void*))desc[0])(desc)==muse_tls+desc[2]);
 }
 puts("PASS Muse TLV 117");
}
