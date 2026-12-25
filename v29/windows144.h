// Snapshot is a read-only sealed-size memfd, updated by the X11 desktop user.
struct win144 {unsigned xid,pid;int x,y;unsigned w,h,visible,desktop,generation;};
struct list144 {unsigned seq,count;U stamp;struct win144 rows[500];};
_Static_assert(sizeof(struct list144)==18016,"bad window ABI");
static const struct list144 *source144;
struct audit144 {unsigned delivered,unavailable,items,flags,ax145;};
static struct audit144 *audit144;
static void setup144(void){
 const char *s=getenv("WINDOWS144");
 if(!s)return;
 void *p=mmap(NULL,20480,PROT_READ,MAP_SHARED,atoi(s),0);
 if(p==MAP_FAILED)return;
 audit144=mmap(NULL,sizeof *audit144,3,MAP_SHARED|MAP_ANONYMOUS,-1,0);
 if(audit144==MAP_FAILED){audit144=NULL;return;}
 source144=p;
}
static int read144(struct list144 *out){
 if(!source144)return 0;
 for(int i=0;i<4;i++){
  unsigned seq=__atomic_load_n(&source144->seq,__ATOMIC_ACQUIRE);
  if(!seq||(seq&1))continue;
  memcpy(out,source144,sizeof *out);
  __atomic_thread_fence(__ATOMIC_ACQUIRE);
  if(__atomic_load_n(&source144->seq,__ATOMIC_RELAXED)!=seq)continue;
  return out->count<=500&&mono()-out->stamp<3000000000UL;
 }
 return 0;
}
static void drop144(U v){if(v)((void(*)(U))0x7ff802ed726d)(v);}
static void set144(U dict,U key,U value){
 ((void(*)(U,U,U))0x7ff802ed34e3)(dict,*(U*)key,value);
}
static int number144(U dict,U key,long n){
 U num=((U(*)(U,int,void*))0x7ff802ed63e9)(0,4,&n);
 if(!num)return 0;
 set144(dict,key,num);drop144(num);return 1;
}
static U describe144(const struct win144 *r){
 U dict=((U(*)(U,U,U,U))0x7ff802ed2682)(0,0,0x7ff840203c20,0x7ff840203c80);
 if(!dict)return 0;
 U bounds=((U(*)(Rect))0x7ff8097fa169)((Rect){r->x,r->y,r->w,r->h});
 if(!bounds){drop144(dict);return 0;}
 set144(dict,0x7ff840b56630,bounds);drop144(bounds);
 set144(dict,0x7ff840b56670,*(U*)(r->visible?0x7ff840240008UL:0x7ff840240010UL));
 if(!number144(dict,0x7ff840b56618,r->xid)||
    !number144(dict,0x7ff840b56648,r->pid?(long)r->pid:child_pid)||
    !number144(dict,0x7ff840b56628,0)||
    !number144(dict,0x7ff840b56640,1)||
    !number144(dict,0x7ff840b56638,0)||
    !number144(dict,0x7ff840b56620,2)){drop144(dict);return 0;}
 return dict;
}
static int include144(struct list144 *s,unsigned i,unsigned flags,int relative){
 const struct win144 *r=&s->rows[i];
 if(((flags&1)&&!r->visible)||((flags&16)&&r->desktop))return 0;
 if(!(flags&14))return 1;
 if(relative<0)return 0;
 if(i==(unsigned)relative)return (flags&8)!=0;
 return (flags&(i<(unsigned)relative?2:4))!=0;
}
static U windows144(unsigned flags,unsigned ref){
 __atomic_fetch_add(&observed143->calls[11],1,__ATOMIC_RELAXED);
 struct list144 s;
 if(!read144(&s)||(flags&~31U)){
  __atomic_fetch_add(&audit144->unavailable,1,__ATOMIC_RELAXED);
  return 0;
 }
 int relative=-1;
 for(unsigned i=0;i<s.count;i++)if(s.rows[i].xid==ref)relative=(int)i;
 U array=((U(*)(U,U,U))0x7ff802eea36d)(0,0,0x7ff840099120);
 if(!array)return 0;
 unsigned n=0;
 for(unsigned i=0;i<s.count;i++){
  if(!include144(&s,i,flags,relative))continue;
  U dict=describe144(&s.rows[i]);
  if(!dict){drop144(array);return 0;}
  ((void(*)(U,U))0x7ff802eec058)(array,dict);
  drop144(dict);n++;
 }
 audit144->items=n;audit144->flags=flags;
 __atomic_fetch_add(&audit144->delivered,1,__ATOMIC_RELEASE);
 return array;
}
static void install144(void){
 U *slot=(U*)0x104953fa8;
 if(source144&&*slot==(U)seen143_CGWindowListCopyWindowInfo)*slot=(U)windows144;
}
static void report144(void){
 static unsigned last;
 if(!audit144)return;
 unsigned n=__atomic_load_n(&audit144->delivered,__ATOMIC_ACQUIRE);
 if(n!=last){
  printf("Windows144 delivered=%u items=%u flags=%u unavailable=%u\n",n,audit144->items,audit144->flags,audit144->unavailable);
  fflush(stdout);last=n;
 }
}
static int test144(void){
 if(!source144||*(U*)0x104953fa8!=(U)windows144)return 1;
 U array=windows144(17,0);
 if(!array)return 2;
 U n=((U(*)(U))0x7ff802eebd5b)(array);
 if(!n||n>500)return 3;
 for(U i=0;i<n;i++){
  U dict=((U(*)(U,U))0x7ff802eed924)(array,i);
  U number=((U(*)(U,U))0x7ff802ed44e2)(dict,*(U*)0x7ff840b56618);
  long id=0;
  if(!number||!((int(*)(U,int,void*))0x7ff802ee9f7f)(number,4,&id)||id<=0)return 4;
  U selected=windows144(8,id);
  if(!selected||((U(*)(U))0x7ff802eebd5b)(selected)!=1)return 5;
  drop144(selected);
 }
 drop144(array);
 return 0;
}
