/* Size-matched free lists in the shared guest arena. Links live in the
   header. Reused memory is cleared to preserve zero-fill for calloc. */
#include <stdatomic.h>
static U *bins14[4096];
static atomic_flag zone_lock14=ATOMIC_FLAG_INIT;
static _Atomic U reused14,failed14;
static void lockzone14(void){while(atomic_flag_test_and_set(&zone_lock14))__asm__ volatile("pause");}
static void unlockzone14(void){atomic_flag_clear(&zone_lock14);}
static unsigned index14(U n){return (n^(n>>12)^(n>>24))&4095;}
static unsigned char heap[256*1024*1024] __attribute__((aligned(4096)));
static _Atomic U used;
static U zsize(void *z,void *p){
 U v=(U)p;
 if(v<(U)heap+16 || v>=(U)heap+used || (v&15))return 0;
 U *h=p;
 return h[-2]==v?h[-1]:0;
}
static void *zalign(void *z,U alignment,U n){
 if(alignment<16)alignment=16;
 if(alignment>sizeof(heap)||n>sizeof(heap)||(alignment&(alignment-1)))return NULL;
 if(!n)n=1;
 unsigned bin=index14(n);
 lockzone14();
 U *prev=NULL,*item=bins14[bin];
 for(int j=0;item&&j<16;j++){
 U *next=(U*)item[-2];
 if(item[-1]==n&&!((U)item&(alignment-1))){
 if(prev)prev[-2]=(U)next;else bins14[bin]=next;
 item[-2]=(U)item;unlockzone14();reused14++;memset(item,0,n);return item;
 }
 prev=item;item=next;
 }
 unlockzone14();
 U v,start=used;do{v=((U)heap+start+16+alignment-1)&~(alignment-1);
 if(!n)n=1;
 if(v+n>(U)heap+sizeof(heap)){failed14++;return NULL;}
 }while(!__atomic_compare_exchange_n(&used,&start,v+n-(U)heap,0,__ATOMIC_SEQ_CST,__ATOMIC_SEQ_CST));
 U *h=(U*)v;h[-2]=v;h[-1]=n;
 return h;
}
static void *zalloc(void *z,U n){return zalign(z,16,n);}
static void *zcalloc(void *z,U c,U n){return c && n>~0UL/c?NULL:zalloc(z,c*n);}
static void *zpage(void *z,U n){return zalign(z,4096,n);}
static void zfree(void *z,void *p){lockzone14();U n=zsize(z,p);
 if(n){unsigned bin=index14(n);((U*)p)[-2]=(U)bins14[bin];bins14[bin]=p;}
 unlockzone14();}
static void *zresize(void *z,void *p,U n){
 void *dest=zalloc(z,n);U old=zsize(z,p);
 if(dest && old){memcpy(dest,p,old<n?old:n);zfree(z,p);}
 return dest;
}
static U goodsize(void*z,U n){return n>~15UL?n:(n+15)&~15UL;}
static void zone_init(void){
 static U intro[32]={[1]=(U)goodsize};
 static U zone[]={[2]=(U)zsize,(U)zalloc,(U)zcalloc,(U)zpage,(U)zfree,(U)zresize,
 [9]=(U)"Linux probe arena",[12]=(U)intro,[13]=5,[14]=(U)zalign,[31]=0};
 static U *zones[128]={zone};
 *(U*)0x7ff8439f2178=(U)zone;
 *(U***)0x7ff8437b9618=zones;
 *(unsigned*)0x7ff8437b98b0=1;
 *(U*)0x7ff8437b98e0=sizeof(heap);
}
