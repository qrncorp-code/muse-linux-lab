#define GB4 (1UL<<32)
static U large_base;
static void large_prepare(void){
 void *p=mmap(NULL,2*GB4,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_NORESERVE,-1,0);
 assert(p!=MAP_FAILED);
 large_base=((U)p+GB4-1)&~(GB4-1);
 if(large_base>(U)p)assert(!munmap(p,large_base-(U)p));
 assert(!munmap((void*)(large_base+GB4),(U)p+GB4-large_base));
}
static int large_map(unsigned*m,U size){
 if(size!=100||m[5]!=0x12cb||m[2]||m[7]||m[12]||m[13]||m[14]||m[15]!=1||m[16]!=0xffffffff||m[17]||m[18]!=0x3f000001||m[22]!=3||m[23]!=3||trace->big)return 0;
 unsigned reply[]={0x1200,44,0,m[3],0,0x132f,0,1,0,large_base,large_base>>32};
 memcpy(m,reply,sizeof reply);trace->big++;return 1;
}
