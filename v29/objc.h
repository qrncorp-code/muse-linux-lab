#include "notify.h"
#include "dynamic.h"
static struct {const char **refs;U count;} ranges[8192];
static U nr;
static const char *sel[1<<22];
static const char *intern(const char *s,int insert){
 unsigned h=5381;
 for(const unsigned char *p=(const unsigned char*)s;*p;p++)h=h*33+*p;
 for(unsigned i=h&4194303; ;i=(i+1)&4194303){
  if(!sel[i]){if(insert)sel[i]=s;return sel[i];}
  if(!strcmp(sel[i],s))return sel[i];
 }
}
static const char *selector(void *dyld,const char *s){return intern(s,0);}
static void index_names(void){
 for(U i=0;i<nr;i++)for(U j=0;j<ranges[i].count;j++){
  const char *p=ranges[i].refs[j];if(p)intern(p,1);
 }
}
static int minimum_version(void*d){return 0xf0000;}
static int min_at_least(void*d,U q){return (unsigned)q==1?(q>>32)<=(unsigned)minimum_version(d):((unsigned)q==0xffffffff && (q>>32)<=0x7e80900);}
static int sdk(void *dyld){return 0x1b0000;}
static int sdk_at_least(void*,U);
static void dyld_init(void){
 static U table[512]={[0x240/8]=(U)min_at_least,[0x190/8]=(U)minimum_version,[8]=(U)link_version,[0x2e0/8]=(U)dynopen,[0x248/8]=(U)image_versions,[0x228/8]=(U)image_sdk_check,[0x2d8/8]=(U)cache_contains,[0x1f8/8]=(U)cache_range,[0x3b0/8]=(U)opt_ro,[0x3a8/8]=(U)opt_rw,[0x310/8]=(U)large_cache,[0x3a0/8]=(U)loaded,[0x378/8]=(U)section,[0x2f0/8]=(U)main_header,[0x238/8]=(U)sdk_at_least,[0x210/8]=(U)platform,[0x1a0/8]=(U)overridden,[0x2a8/8]=(U)each_class,[0x2b0/8]=(U)each_protocol,[0x308/8]=(U)class_count,[0x168/8]=(U)image_path,[0x160/8]=(U)image_slide,[0x3c8/8]=(U)no_preoptimized_swift,[0x328/8]=(U)no_preoptimized_swift,[0x360/8]=(U)no_preoptimized_swift,[0x198/8]=(U)restricted,[0x50/8]=(U)executable,[0x278/8]=(U)interposes,[2]=(U)count_images,[3]=(U)get_header,[4]=(U)get_slide,[5]=(U)get_name,[0x2d0/8]=(U)cache_path,[0x1d8/8]=(U)uuid_of,[0x1e0/8]=(U)cache_uuid,[6]=(U)register_image,[7]=(U)remove_image,[0x218/8]=(U)base_platform,[0x290/8]=(U)bulk,[0x60/8]=(U)dl_info,[0x1b0/8]=(U)containing,[0x1e8/8]=(U)immutable,[0x420/8]=(U)stack_bounds,[0x250/8]=(U)offsets,[13]=(U)dynopen,[14]=(U)dynclose,[15]=(U)dynerr,[16]=(U)dynsym,[0x170/8]=(U)unwind_info,[0x358/8]=(U)notify,[0x2a0/8]=(U)selector,[0x188/8]=(U)sdk};
 static U *dispatch=table;
 *(U***)0x7ff843520000=&dispatch;
}
static int sdk_at_least(void*d,U query){return (unsigned)query==1 && (query>>32)<=(U)sdk(d);}
