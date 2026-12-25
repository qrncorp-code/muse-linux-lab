static unsigned xid;
#include "bridge.h"
// Count selected imported SkyLight calls and forward all arguments intact.
static unsigned sls0(void){
 unsigned cid=((unsigned(*)(void))0x7ff8095525a5)();
 __atomic_fetch_add(&trace->windows[0],1,__ATOMIC_RELAXED);
 if(!cid)__atomic_fetch_add(&trace->zero_cid,1,__ATOMIC_RELAXED);
 return cid?cid:xid;
}
__attribute__((naked)) static void sls1(void){__asm__("mov trace(%rip),%r11; lock incl 4(%r11); movabs $0x7ff8095525f2,%r11; jmp *%r11");}
__attribute__((naked)) static void sls2(void){__asm__("mov trace(%rip),%r11; lock incl 8(%r11); movabs $0x7ff80954fb8f,%r11; jmp *%r11");}
__attribute__((naked)) static void sls3(void){__asm__("mov trace(%rip),%r11; lock incl 12(%r11); movabs $0x7ff809531e79,%r11; jmp *%r11");}
__attribute__((naked)) static void sls4(void){__asm__("mov trace(%rip),%r11; lock incl 16(%r11); movabs $0x7ff809533b12,%r11; jmp *%r11");}
__attribute__((naked)) static void sls5(void){__asm__("mov trace(%rip),%r11; lock incl 20(%r11); movabs $0x7ff80953bd09,%r11; jmp *%r11");}
__attribute__((naked)) static void sls6(void){__asm__("mov trace(%rip),%r11; lock incl 24(%r11); movabs $0x7ff80953c662,%r11; jmp *%r11");}
// One X11 screen, passed read-only by the desktop helper before sandboxing.
static unsigned display_id,pixel_w,pixel_h,mm_w,mm_h;
static unsigned display_main(void){trace->screen++;return display_id;}
static int display_valid(unsigned id){trace->screen++;return id==display_id;}
static Rect display_bounds(unsigned id){return display_valid(id)?(Rect){0,0,pixel_w,pixel_h}:(Rect){0};}
static U display_w(unsigned id){return display_valid(id)?pixel_w:0;}
static U display_h(unsigned id){return display_valid(id)?pixel_h:0;}
typedef struct {double w,h;} Millimeters;
static Millimeters physical_size(unsigned id){return display_valid(id)?(Millimeters){mm_w,mm_h}:(Millimeters){0};}
static int display_list(unsigned cap,unsigned*out,unsigned*n){
 trace->screen++;
 if(!n)return 1001;
 *n=out&&!cap?0:1;
 if(out&&cap)*out=display_id;
 return 0;
}
static U no_metrics(void){__atomic_fetch_add(&trace->skipped,1,__ATOMIC_RELAXED);return 0;}
static void display_setup(void){
 if(getenv("MUSE_XID"))xid=strtoul(getenv("MUSE_XID"),NULL,10);
 if(xid){ports[126]=0x7f03;refs[126]=1;trace->online=1;}
 char *s=getenv("MUSE_SCREEN");
 if(!s||sscanf(s,"%u %u %u %u %u",&display_id,&pixel_w,&pixel_h,&mm_w,&mm_h)!=5||!pixel_w||!pixel_h||!display_id)return;
 struct {U addr,replacement;} methods[]={
 {0x7ff8095525a5,(U)sls0},
 {0x7ff8095525f2,(U)sls1},
 {0x7ff80954fb8f,(U)sls2},
 {0x7ff809531e79,(U)sls3},
 {0x7ff809533b12,(U)sls4},
 {0x7ff80953bd09,(U)sls5},
 {0x7ff80953c662,(U)sls6},
 {0x7ff80955607e,(U)valid_port},{0x7ff809554f69,(U)event_port},
 {0x7ff809532a76,(U)opaque},{0x7ff8096376ad,(U)newdevice},
 {0x7ff809532a92,(U)set_layer},
 {0x7ff80c8a20e4,(U)no_metrics},{0x7ff80c8a2012,(U)no_metrics},{0x7ff80c8a2f4a,(U)no_metrics},{0x7ff80c8a83c4,(U)no_metrics},{0x7ff80c8a83b3,(U)no_metrics},{0x7ff80c8a8285,(U)no_metrics},{0x7ff80c8a83d8,(U)no_metrics},
 {0x7ff8096377c0,(U)destroy_device},{0x7ff80963789c,(U)rgb},{0x7ff8096378aa,(U)resolution},{0x7ff8096378e5,(U)geometry},{0x7ff809538ac8,(U)bounds9},
 {0x7ff8093f5b24,(U)display_main},{0x7ff8093f5d2c,(U)display_bounds},
 {0x7ff8093f5d5e,(U)display_w},{0x7ff8093f5dd6,(U)display_h},
 {0x7ff8093f5c30,(U)display_list},{0x7ff8093f5c81,(U)display_list},
 {0x7ff80938e487,(U)display_valid},{0x7ff80938e45d,(U)display_valid},
 {0x7ff80938e478,(U)display_valid},{0x7ff80938e5c0,(U)physical_size},
 {0x7ff8093c90cb,(U)display_main},{0x7ff8093c95e9,(U)display_list},{0x7ff8093c9a15,(U)display_list}};
 for(U p=0x7ff840000000;p<0x7ff840080000;p+=8)
 for(unsigned j=0;j<sizeof methods/sizeof *methods;j++)if(*(U*)p==methods[j].addr){if(j<7)trace->windows[7]++;bind_local(p,methods[j].addr,methods[j].replacement);}
}
