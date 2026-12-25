// Read-only AX metadata for same-user windows. No change to the trust APIs.
typedef struct {U base[2]; unsigned kind,pid,xid,generation,index,epoch;} AX145;
enum {axSystem145=1,axApp145,axWindow145,axNode146};
enum {axFail145=-25200,axArg145=-25201,axInvalid145=-25202,axBusy145=-25204,
 axAttr145=-25205,axAction145=-25206,axUnsupported145=-25208,axMissing145=-25212};
static U type145;
static U id145(void){return type145;}
static U cfType145(U obj){return obj?((U(*)(U))0x7ff802eee13f)(obj):0;}
static unsigned char equal145(const AX145*a,const AX145*b){
 return a->kind==b->kind&&a->pid==b->pid&&a->xid==b->xid&&a->generation==b->generation&&a->epoch==b->epoch&&a->index==b->index;
}
static U hash145(const AX145*a){return ((U)a->pid<<32)^a->xid^((U)a->generation<<4)^a->kind^((U)a->epoch<<22)^a->index;}
static const struct {U version;const char *name;U init,copy,finalize,equal,hash,desc,debug,reclaim,refcount,alignment;} class145={
 0,"LinuxAXElement",0,0,0,(U)equal145,(U)hash145,0,0,0,0,0};
static U make145(unsigned kind,unsigned pid,unsigned xid,unsigned generation){
 AX145*o=((AX145*(*)(U,U,U,U))0x7ff802ed127f)(0,type145,sizeof(AX145)-16,0);
 if(o){o->kind=kind;o->pid=pid;o->xid=xid;o->generation=generation;o->epoch=0;o->index=0;}
 return (U)o;
}
static U app145(int pid){
 __atomic_fetch_add(&observed143->calls[5],1,__ATOMIC_RELAXED);
 return pid>0?make145(axApp145,pid,0,0):0;
}
static U system145(void){
 __atomic_fetch_add(&observed143->calls[6],1,__ATOMIC_RELAXED);
 return make145(axSystem145,0,0,0);
}
static unsigned owner145(const struct win144*w){return w->pid?w->pid:(unsigned)child_pid;}
static U window145(const struct win144*w){return make145(axWindow145,owner145(w),w->xid,w->generation);}
static U text145(const char *s){return ((U(*)(U,const char*,unsigned))0x7ff802ed0169)(0,s,0x08000100);}
static int name145(U key,char dst[64]){
 return key&&cfType145(key)==((U(*)(void))0x7ff802eee951)()&&
  ((unsigned char(*)(U,char*,long,unsigned))0x7ff802ed4b74)(key,dst,64,0x08000100);
}
static U array145(void){return ((U(*)(U,U,U))0x7ff802eea36d)(0,0,0x7ff840099120);}
static void push145(U a,U v){((void(*)(U,U))0x7ff802eec058)(a,v);drop144(v);}
static long length145(U a){return ((long(*)(U))0x7ff802eebd5b)(a);}
static U at145(U a,long i){return ((U(*)(U,long))0x7ff802eed924)(a,i);}
static U value145(unsigned type,const void *v){return ((U(*)(unsigned,const void*))0x7ff80a246d67)(type,v);}
#include "ax146.h"
static int resolve145(AX145 *o,struct list144*s,const struct win144**out){
 if(!o||cfType145((U)o)!=type145)return axInvalid145;
 struct header146 h;
 if(o->kind==axNode146&&!current146(o,&h,NULL))return axInvalid145;
 if(!read144(s))return axBusy145;
 if(o->kind==axSystem145)return 0;
 for(unsigned i=0;i<s->count;i++){
  const struct win144*w=&s->rows[i];
  if(w->desktop||owner145(w)!=o->pid)continue;
  if(o->kind==axApp145)return 0;
  if(o->xid==w->xid&&o->generation==w->generation){if(out)*out=w;return 0;}
 }
 return axInvalid145;
}
static int pid145(AX145*o,int *pid){
 if(!pid)return axArg145;
 struct list144 s;
 int e=resolve145(o,&s,NULL);if(e)return e;
 *pid=o->kind==axSystem145?-1:(int)o->pid;return 0;
}
static int attr145(AX145*o,U key,U*out){
 __atomic_fetch_add(&observed143->calls[7],1,__ATOMIC_RELAXED);
 if(!out)return axArg145;
 *out=0;
 char name[64];if(!name145(key,name))return axArg145;
 struct list144 s;const struct win144*w=NULL;
 int e=resolve145(o,&s,&w);if(e)return e;
 if(o->kind==axNode146)return attr146(o,name,out);
 if(w&&!strcmp(name,"AXChildren"))return children146(o,out);
 if(!strcmp(name,"AXRole"))*out=text145(w?"AXWindow":o->kind==axApp145?"AXApplication":"AXSystemWide");
 else if(w&&(!strcmp(name,"AXPosition")||!strcmp(name,"AXSize"))){
  int size=!strcmp(name,"AXSize");
  double pair[2]={size?(double)w->w:(double)w->x,size?(double)w->h:(double)w->y};
  *out=value145(size?2:1,pair);
 }else if(w&&!strcmp(name,"AXParent"))*out=app145(o->pid);
 else if(o->kind==axApp145&&(!strcmp(name,"AXWindows")||!strcmp(name,"AXChildren"))){
  U a=array145();if(!a)return axFail145;
  for(unsigned i=0;i<s.count;i++){
   w=&s.rows[i];if(w->desktop||owner145(w)!=o->pid)continue;
   U item=window145(w);
   if(!item){drop144(a);return axFail145;}
   push145(a,item);
  }
  *out=a;
 }else return axAttr145;
 return *out?0:axFail145;
}
static int names145(AX145 *o,U*out){
 if(!out)return axArg145;
 *out=0;
 struct list144 s;
 int e=resolve145(o,&s,NULL);if(e)return e;
 const char *keys[]={"AXRole","AXWindows","AXChildren","AXParent","AXPosition","AXSize","AXTitle","AXEnabled","AXValue"};
 struct header146 h;
 U a=array145();if(!a)return axFail145;
 struct node146 node;int num=o->kind==axNode146&&current146(o,&h,&node)&&node.role>=2&&node.role<=4?9:8;
 for(int i=0;i<num;i++)if(i==0||(o->kind==axApp145&&i<3)||(o->kind==axWindow145&&((i>=3&&i<=5)||(i==2&&current146(o,&h,NULL))))||(o->kind==axNode146&&i>=3)){
  U v=text145(keys[i]);if(!v){drop144(a);return axFail145;}push145(a,v);
 }
 *out=a;return 0;
}
static int count145(AX145*o,U key,long*out){
 if(!out)return axArg145;
 *out=0;U arr;int e=attr145(o,key,&arr);if(e)return e;
 if(cfType145(arr)!=((U(*)(void))0x7ff802f08e11)())e=axArg145;
 else *out=length145(arr);
 drop144(arr);return e;
}
static int slice145(AX145*o,U key,long start,long count,U*out){
 if(!out||start<0||count<0)return axArg145;
 *out=0;U arr;int e=attr145(o,key,&arr);if(e)return e;
 if(cfType145(arr)!=((U(*)(void))0x7ff802f08e11)()||start>length145(arr)){drop144(arr);return axArg145;}
 U a=array145();if(!a){drop144(arr);return axFail145;}
 for(long i=start;i<length145(arr)&&i-start<count;i++)((void(*)(U,U))0x7ff802eec058)(a,at145(arr,i));
 drop144(arr);*out=a;return 0;
}
static int multiple145(AX145*o,U keys,unsigned options,U*out){
 if(!out||options>1||cfType145(keys)!=((U(*)(void))0x7ff802f08e11)()||length145(keys)>128)return axArg145;
 *out=0;U a=array145();if(!a)return axFail145;
 for(long i=0;i<length145(keys);i++){
  U v;int e=attr145(o,at145(keys,i),&v);
  if(e){
   if(options||e!=axAttr145){drop144(a);return e;}
   v=value145(5,&e);if(!v){drop144(a);return axFail145;}
  }
  push145(a,v);
 }
 *out=a;return 0;
}
static int canSet145(AX145*o,U name,unsigned char*out){
 if(!out)return axArg145;
 *out=0;U v;int e=attr145(o,name,&v);drop144(v);return e;
}
#include "press147.h"
static int actions145(AX145*o,U*out){
 if(!out)return axArg145;
 *out=0;struct list144 s;int e=resolve145(o,&s,NULL);if(e)return e;
 U a=array145();if(!a)return axFail145;
 if(cmd147&&o->kind==axNode146){
  struct header146 h;struct node146 n;
  if(!current146(o,&h,&n)){drop144(a);return axInvalid145;}
  if(n.enabled&2){U action=text145("AXPress");if(!action){drop144(a);return axFail145;}push145(a,action);}
 }
 *out=a;return 0;
}
static int perform145(AX145*o,U name){
 __atomic_fetch_add(&observed143->calls[8],1,__ATOMIC_RELAXED);
 char key[64];if(!name145(name,key)||strcmp(key,"AXPress"))return axAction145;
 struct list144 s;int err=resolve145(o,&s,NULL);
 return err?err:press147(o);
}
static int set145(AX145*o,U key,U val){return axAttr145;}
static int param145(AX145*o,U key,U val,U*out){if(out)*out=0;return axUnsupported145;}
static int hit145(AX145*o,float x,float y,U*out){if(out)*out=0;return axUnsupported145;}
static int timeout145(AX145*o,float t){return axUnsupported145;}
static void install145(void){
 if(!observed143)return;
 static const struct {U slot,old,fn;} hooks[]={
 {0x104950fc8,0x7ff80a2363cc,(U)timeout145},
 {0x104950fd0,(U)seen143_AXUIElementCreateApplication,(U)app145},
 {0x104953b08,0x7ff80a227804,(U)id145},
 {0x104953b10,(U)seen143_AXUIElementCopyAttributeValue,(U)attr145},
 {0x104953b20,0x7ff80a231c1c,(U)names145},
 {0x104953b28,0x7ff80a233301,(U)canSet145},
 {0x104953b30,0x7ff80a2340cc,(U)param145},
 {0x104953b38,0x7ff80a234334,(U)set145},
 {0x104954540,0x7ff80a234d52,(U)actions145},
 {0x104954570,0x7ff80a2363b1,(U)pid145},
 {0x104954718,0x7ff80a2347db,(U)multiple145},
 {0x104954728,(U)seen143_AXUIElementPerformAction,(U)perform145},
 {0x104954730,0x7ff80a236375,(U)hit145},
 {0x1049547b0,(U)seen143_AXUIElementCreateSystemWide,(U)system145},
 {0x1049547d0,0x7ff80a232a64,(U)count145},
 {0x1049547f8,0x7ff80a232e13,(U)slice145}};
 for(unsigned i=0;i<sizeof hooks/sizeof *hooks;i++)if(*(U*)hooks[i].slot!=hooks[i].old)return;
 type145=((U(*)(const void*))0x7ff802ed46c6)(&class145);
 if(!type145||type145>65535){type145=0;return;}
 for(unsigned i=0;i<sizeof hooks/sizeof *hooks;i++)*(U*)hooks[i].slot=hooks[i].fn;
 __atomic_store_n(&audit144->ax145,1,__ATOMIC_RELEASE);
}
static void report145(void){
 static unsigned previous;
 if(!audit144)return;
 unsigned state=__atomic_load_n(&audit144->ax145,__ATOMIC_ACQUIRE);
 if(state==previous)return;
 printf("AX145 state=%u\n",state);fflush(stdout);previous=state;
}
#include "test146.h"
static int test145(void){
 if(!type145)return 10;
 struct list144 sample;
 if(!read144(&sample))return 11;
 const char *pidtext=getenv("FIXTURE145");
 unsigned pick=pidtext?(unsigned)atoi(pidtext):0;
 unsigned i=0;
 while(i<sample.count&&(sample.rows[i].desktop||(pick&&owner145(sample.rows+i)!=pick)))i++;
 if(i>=sample.count)return 12;
 const struct win144 *row=sample.rows+i;
 int pid=owner145(row),check=0;
 AX145 *app=((AX145*(*)(int))(*(U*)0x104950fd0))(pid);
 if(!app||cfType145((U)app)!=type145||pid145(app,&check)||check!=pid)return 13;
 U key=text145("AXWindows"),arr=0;
 int (*get)(AX145*,U,U*)=(void*)*(U*)0x104953b10;
 if(get(app,key,&arr)||!length145(arr))return 14;
 AX145 *w=(void*)at145(arr,0);
 ((U(*)(U))0x7ff802ed1b88)((U)w);
 drop144(arr);
 if(w->xid!=row->xid||w->generation!=row->generation)return 15;
 U sub=0;long n=0;
 if(count145(app,key,&n)||n<1||slice145(app,key,0,1,&sub)||length145(sub)!=1)return 16;
 if(!((unsigned char(*)(U,U))0x7ff802ed58b4)((U)w,at145(sub,0)))return 17;
 drop144(sub);drop144(key);
 U keys=array145();
 push145(keys,text145("AXRole"));push145(keys,text145("AXPosition"));push145(keys,text145("AXSize"));
 if(multiple145(w,keys,1,&arr)||length145(arr)!=3)return 18;
 char role[64];if(!name145(at145(arr,0),role)||strcmp(role,"AXWindow"))return 19;
 for(int t=1;t<=2;t++){
  double pair[2]={0};
  if(!((unsigned char(*)(U,int,void*))0x7ff80a246e27)(at145(arr,t),t,pair))return 20;
  if(t==1?(pair[0]!=row->x||pair[1]!=row->y):(pair[0]!=row->w||pair[1]!=row->h))return 21;
 }
 drop144(arr);drop144(keys);
 if(getenv("TEST146")){int err=test146(w);if(err)return err;}
 const struct list144 *orig=source144;
 source144=&sample;
 sample.rows[i].generation++;
 key=text145("AXRole");
 if(get(w,key,&arr)!=axInvalid145||arr)return 22;
 sample.count=0;
 if(get(w,key,&arr)!=axInvalid145||arr)return 23;
 source144=orig;
 if(pick){
  __atomic_store_n(&audit144->ax145,2,__ATOMIC_RELEASE);
  U deadline=mono()+8000000000UL;
  int closed=0;
  while(mono()<deadline){
   int status=get(w,key,&arr);
   if(status==axInvalid145){closed=1;break;}
   if(status)return 24;
   drop144(arr);rest23(50000000);
  }
  if(!closed)return 25;
 }
 drop144(key);drop144((U)app);drop144((U)w);
 __atomic_store_n(&audit144->ax145,3,__ATOMIC_RELEASE);
 return 0;
}
