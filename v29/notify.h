typedef struct {void *mh;const char *path;void *metadata;U flags;} ImageInfo;
static ImageInfo list[]={
#include "images.inc"
};
static void mutable(void *block,unsigned idx){
 if(idx>=sizeof(list)/sizeof(*list))__builtin_trap();
}
static U callbacks[5];
static void notify(void *dyld,U *cb){
 memcpy(callbacks,cb,sizeof callbacks);
 static U block[]={0,0,(U)mutable,0};
 if(cb[0]!=4)__builtin_trap();
 ((void(*)(unsigned,ImageInfo*,U*))callbacks[1])(sizeof(list)/sizeof(*list),list,block);
}
static U cache_range(void *d,U *len){if(len)*len=0x696978000;return 0x7ff800000000;}
static U opt_ro(void *d){return 0x7ff822af6fe8;}
static U opt_rw(void *d){return 0x7ff843524000;}
static int large_cache(void *d){return cache_range(d,NULL)!=0;}
static int loaded(void *d,unsigned short i){
 if(i>=*(unsigned*)opt_ro(d))return 0;
 U *p=(U*)(opt_ro(d)+8+24*i);
 for(U j=0;j<sizeof(list)/sizeof(*list);j++)if((U)list[j].mh==(U)p+*p)return 1;
 return 0;
}
typedef struct{U addr,len;} Sec;
static Sec section(void *d,void *mh,void *meta,unsigned kind){
 static const char *names[]={"__swift5_protos","__swift5_proto","__swift5_types","__swift5_replace","__swift5_replac2","__swift5_acfuncs","__objc_imageinfo","__objc_selrefs","__objc_msgrefs","__objc_classrefs","__objc_superrefs","__objc_protorefs","__objc_classlist","__objc_nlclslist","__objc_stublist","__objc_catlist","__objc_catlist2","__objc_nlcatlist","__objc_protolist","__objc_fork_ok","__objc_rawisa"};
 if(kind>=sizeof(names)/sizeof(*names))return (Sec){0,-1};
 unsigned *cmd=(unsigned*)mh+8;U slide=0;
 for(unsigned j=0;j<((unsigned*)mh)[4];j++,cmd+=cmd[1]/4)if(*cmd==25){
  if(!strcmp((char*)(cmd+2),"__TEXT"))slide=(U)mh-*(U*)(cmd+6);
  for(unsigned i=0;i<cmd[16];i++){
   U *p=(U*)(cmd+18+20*i);
   if(!strncmp((char*)p,names[kind],16))return (Sec){p[4]+slide,p[5]};
  }
 }
 return (Sec){0,0};
}
static U main_header(void *d){return 0x100000000;}
static int platform(void*d){return 1;}
static int overridden(void*d){for(U i=0;i<sizeof(list)/sizeof(*list);i++)if((U)list[i].mh<0x7ff800000000 && !strncmp(list[i].path,"/System/",8))return 1;return 0;}
typedef struct Obj {const char *name;U ptr;struct Obj *next;} Obj;
static Obj *buckets[2][131072],registry[400000];
static unsigned total,classes;
static unsigned hashname(const char *s){unsigned h=0;while(*s)h=h*31+(unsigned char)*s++;return h%131072;}
static int immutable(void*,U,U);
static void build_registry(void){
 for(U j=0;j<sizeof(list)/sizeof(*list);j++){
  if((U)list[j].mh<0x7ff800000000)continue;
  list[j].flags=1;
  for(int k=0;k<2;k++){
   Sec sec=section(NULL,list[j].mh,NULL,k?18:12);
   for(U i=0;i<sec.len/8;i++){
    U *obj=((U**)sec.addr)[i];if(!obj)continue;
    if(k&&!obj[0]&&!immutable(NULL,(U)obj,8))obj[0]=0x7ff8437ad948;
    U *ro=k?obj:(U*)(obj[4]&0x7ffffffffff8UL);
    if(!ro)continue;
    const char *name=(const char*)ro[k?1:3];if(!name)continue;
    Obj **bucket=&buckets[k][hashname(name)];
    assert(total<400000);
    Obj *new=&registry[total++];
    *new=(Obj){name,(U)obj,*bucket};*bucket=new;classes+=!k;
   }
  }
 }
 printf("registry: %u classes, %u protocols\n",classes,total-classes);
}
static void each_obj(int k,const char *s,U *block){
 _Bool stop=0;
 for(Obj *o=buckets[k][hashname(s)];o && !stop;o=o->next)
 if(!strcmp(o->name,s))((void(*)(U*,U,_Bool,_Bool*))block[2])(block,o->ptr,1,&stop);
}
static void each_class(void*d,const char*s,U*b){each_obj(0,s,b);}
static void each_protocol(void*d,const char*s,U*b){each_obj(1,s,b);}
static unsigned class_count(void*d){return classes;}
static const char *image_path(void*d,U a){
 for(U i=0;i<sizeof(list)/sizeof(*list);i++)if((U)list[i].mh==a)return list[i].path;
 for(U i=0;i<sizeof(list)/sizeof(*list);i++){
  unsigned *mh=list[i].mh,*cmd=mh+8;U slide=0;
  for(unsigned j=0;j<mh[4];j++,cmd+=cmd[1]/4)if(*cmd==25){
   if(!strcmp((char*)(cmd+2),"__TEXT"))slide=(U)mh-*(U*)(cmd+6);
   if(strcmp((char*)(cmd+2),"__PAGEZERO") && (a-slide-*(U*)(cmd+6))<*(U*)(cmd+8))return list[i].path;
  }
 }
 return NULL;
}
static U image_slide(void*d,U addr){return addr==0x300000000||addr==0x200000000?addr:0;}
static U no_preoptimized_swift(void*d){return 0;}
static int restricted(void*d){return 1; /* all trials run in seccomp with no_new_privs */}
static int executable(void*d,char*buf,unsigned *len){
 const char *s=list[sizeof(list)/sizeof(*list)-1].path;
 unsigned n=strlen(s)+1;
 if(!buf||*len<n){*len=n;return -1;}
 memcpy(buf,s,n);return 0;
}
static int interposes(void*d){return *(U*)0x7ff843520000!=0;}
static unsigned count_images(void*d){return sizeof(list)/sizeof(*list);}
static ImageInfo *by_id(unsigned i){return i>=count_images(NULL)?NULL:&list[i?i-1:count_images(NULL)-1];}
static U get_header(void*d,unsigned i){return by_id(i)?(U)by_id(i)->mh:0;}
static const char *get_name(void*d,unsigned i){return by_id(i)?by_id(i)->path:NULL;}
static U get_slide(void*d,unsigned i){return image_slide(d,get_header(d,i));}
static const char *cache_path(void*d,const char*s){
 if(!s)return NULL;
 for(unsigned i=1;i<count_images(d);i++)if(get_header(d,i)>=0x7ff800000000 && !strcmp(s,get_name(d,i)))return get_name(d,i);
 return NULL;
}
static int uuid_of(void*d,unsigned *mh,void *dst){
 if(!mh || *mh!=0xfeedfacf)return 0;
 unsigned *cmd=mh+8;
 for(unsigned i=0;i<mh[4];i++,cmd+=cmd[1]/4)if(*cmd==27){memcpy(dst,cmd+2,16);return 1;}
 return 0;
}
static int cache_uuid(void*d,void *dst){memcpy(dst,(void*)0x7ff800000058,16);return 1;}
typedef void (*ImageCB)(U,U);
static ImageCB add[128],remove_cb[128];
static unsigned nadd,nremove;
static void register_image(void*d,ImageCB fn){
 if(nadd>=128)__builtin_trap();
 add[nadd++]=fn;
 for(unsigned i=0;i<count_images(d);i++)fn(get_header(d,i),get_slide(d,i));
}
static void remove_image(void*d,ImageCB fn){
 if(nremove>=128)__builtin_trap();
 remove_cb[nremove++]=fn;
}
static unsigned base_platform(void*d,unsigned p){return p;}
static void bulk(void*d,void(*fn)(unsigned,U*,const char**)){
 unsigned n=count_images(d);U hdr[n];const char *paths[n];
 for(unsigned i=0;i<n;i++){hdr[i]=get_header(d,i);paths[i]=get_name(d,i);}
 fn(n,hdr,paths);
}
static int dl_info(void*d,U addr,U out[4]){
 if(addr-0x300000000UL<86016){out[0]=(U)"/usr/lib/libobjc-trampolines.dylib";out[1]=0x300000000;out[2]=out[3]=0;return 1;}
 const char*p=image_path(d,addr);if(!p)return 0;
 for(unsigned i=0;i<count_images(d);i++)if(p==get_name(d,i)){
  out[0]=(U)p;out[1]=get_header(d,i);out[2]=out[3]=0;return 1;
 }
 return 0;
}
static U containing(void*d,U addr){U out[4];return dl_info(d,addr,out)?out[1]:0;}
static struct {U start,len;} ro[40];
static unsigned nro;
static int immutable(void*d,U ptr,U size){
 for(unsigned i=0;i<nro;i++)if(size<=ro[i].len && ptr-ro[i].start<=ro[i].len-size)return 1;
 return 0;
}
static void *lo,*hi;
static void stack_bounds(void*d,void**a,void**b){*a=lo;*b=hi;}
static void load_stack(void){
 pthread_attr_t a;size_t size;
 assert(!pthread_getattr_np(pthread_self(),&a));assert(!pthread_attr_getstack(&a,&lo,&size));hi=(char*)lo+size;
 pthread_attr_destroy(&a);
}
typedef struct {unsigned char uuid[16];U offset,image;} Offset;
static void offsets(void*d,unsigned n,U *addresses,Offset *out){
 for(unsigned i=0;i<n;i++){
  U base=containing(d,addresses[i]);out[i]=(Offset){0};
  if(base){uuid_of(d,(void*)base,out[i].uuid);out[i].offset=addresses[i]-base;out[i].image=base;}
 }
}
static void load_image(const char *name){
 for(unsigned i=0;i<count_images(NULL);i++){
  const char *path=list[i].path;
  if(!strcmp(strrchr(path,'/')+1,name)){
   ((void(*)(ImageInfo*))callbacks[2])(&list[i]);return;
  }
 }
}
