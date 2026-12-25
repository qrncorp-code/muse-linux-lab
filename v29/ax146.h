// Access to a single explicitly selected window. Never store a node pointer
// across updates, nor expose its label without checking the current grant.
struct node146 {unsigned role,enabled;int x,y;unsigned w,h;char label[256];};
struct header146 {unsigned seq,count;U stamp;unsigned pid,xid,generation,epoch;};
struct page146 {struct header146 head;struct node146 nodes[128];};
_Static_assert(sizeof(struct node146)==280&&sizeof(struct header146)==32,"AX bridge ABI");
static const struct page146 *page146;
static struct request147*cmd147;
static void setup146(void){
 const char*s=getenv("AX146FD");if(!s)return;
 void*p=mmap(NULL,40960,PROT_READ,MAP_SHARED,atoi(s),0);
 if(p!=MAP_FAILED)page146=p;
 s=getenv("AX147FD");if(!s)return;
 p=mmap(NULL,4096,PROT_READ|PROT_WRITE,MAP_SHARED,atoi(s),0);
 if(p!=MAP_FAILED)cmd147=p;
}
static int current146(const AX145 *o,struct header146*h,struct node146*node){
 if(!page146)return 0;
 for(int i=0;i<4;i++){
  unsigned seq=__atomic_load_n(&page146->head.seq,__ATOMIC_ACQUIRE);
  if(!seq||(seq&1))continue;
  *h=page146->head;
  if(h->count>128||!h->epoch||h->pid!=o->pid||h->xid!=o->xid||
    h->generation!=o->generation||mono()-h->stamp>1500000000UL)return 0;
  if(o->kind==axNode146){
   if(o->epoch!=h->epoch||o->index>=h->count)return 0;
   if(node){
    *node=page146->nodes[o->index];
    if(!node->role||node->role>7||node->label[255])return 0;
   }
  }
  __atomic_thread_fence(__ATOMIC_ACQUIRE);
  if(seq==__atomic_load_n(&page146->head.seq,__ATOMIC_RELAXED))return 1;
 }
 return 0;
}
static int children146(AX145*o,U*out){
 struct header146 h,after;
 if(!current146(o,&h,NULL))return axAttr145;
 U a=array145();if(!a)return axFail145;
 for(unsigned i=0;i<h.count;i++){
  AX145 *child=(AX145*)make145(axNode146,o->pid,o->xid,o->generation);
  if(!child){drop144(a);return axFail145;}
  child->index=i;child->epoch=h.epoch;push145(a,(U)child);
 }
 if(!current146(o,&after,NULL)||after.epoch!=h.epoch){drop144(a);return axBusy145;}
 *out=a;return 0;
}
static int attr146(AX145*o,const char *name,U*out){
 static const char*roles[]={"","AXButton","AXCheckBox","AXRadioButton","AXButton","AXRadioButton","AXTextField","AXComboBox"};
 struct header146 h;struct node146 n;
 if(!current146(o,&h,&n))return axInvalid145;
 if(!strcmp(name,"AXRole"))*out=text145(roles[n.role]);
 else if(!strcmp(name,"AXParent"))*out=make145(axWindow145,o->pid,o->xid,o->generation);
 else if(!strcmp(name,"AXTitle")){
  if(!n.label[0])return axMissing145;
  *out=text145(n.label);
 }else if(!strcmp(name,"AXValue")&&n.role>=2&&n.role<=4){
  *out=((U(*)(U))0x7ff802ed1b88)(*(U*)(n.enabled&4?0x7ff840240008UL:0x7ff840240010UL));
 }else if(!strcmp(name,"AXEnabled")){
  *out=((U(*)(U))0x7ff802ed1b88)(*(U*)(n.enabled&1?0x7ff840240008UL:0x7ff840240010UL));
 }else if(!strcmp(name,"AXSize")||!strcmp(name,"AXPosition")){
  int size=!strcmp(name,"AXSize");
  double pair[2]={size?(double)n.w:(double)n.x,size?(double)n.h:(double)n.y};
  *out=value145(size?2:1,pair);
 }else return axAttr145;
 return *out?0:axFail145;
}
