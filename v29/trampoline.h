#define TRSIZE 0x11000UL
static unsigned char *trpages;
static unsigned ntr;
static void trprepare(void){
 trpages=mmap(NULL,TRSIZE*8,3,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 assert(trpages!=MAP_FAILED);
 for(int k=0;k<8;k++){
 unsigned char*p=trpages+k*TRSIZE+0x4000;
 memcpy(p,(void*)0x300000000,0xd000);
 assert(!mprotect(p,0xd000,5));
 }
}
static int tralloc(greg_t*r){
 if(r[REG_RAX]!=0x100000a||r[REG_RDI]||r[REG_RDX]!=TRSIZE||r[REG_R10]!=0x29000001)return 0;
 unsigned n=__atomic_fetch_add(&ntr,1,__ATOMIC_SEQ_CST);
 if(n>=8){r[REG_RAX]=3;return 1;}
 *(U*)r[REG_RSI]=(U)trpages+n*TRSIZE;r[REG_RAX]=0;return 1;
}
static int trmap(unsigned*m,U size){
 if(size!=92||m[5]!=0x12cd||m[2]||m[7])return 0;
 U addr,src,len;memcpy(&addr,m+12,8);memcpy(&len,m+14,8);memcpy(&src,m+19,8);
 U off=addr-(U)trpages;
 if(src!=0x300000000UL||len!=0xd000||off%TRSIZE!=0x4000||off/TRSIZE>=8||off/TRSIZE>=ntr)return 0;
 unsigned reply[]={0x1200,52,0,m[3],0,0x1331,0,1,0,addr,addr>>32,5,5};
 memcpy(m,reply,sizeof reply);trace->trmaps++;return 1;
}
