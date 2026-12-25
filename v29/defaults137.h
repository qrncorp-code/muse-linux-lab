// Persist only a boolean written by Muse. Never infer a grant from onboarding.
static Imp defaults137[5];
static _Thread_local int busy137;
static int key137(U key){
 if(!key||busy137)return 0;
 busy137=1;
 const char *s=(void*)send9(key,"UTF8String");
 int k=s&&!strcmp(s,"endo_first_run_complete")?1:s&&!strcmp(s,"endo_onboarding_complete")?2:0;
 busy137=0;
 return k;
}
static U call137(unsigned i,U a,U b,U c,U d,U e,U f){
 int k=key137(i==1||i==3?d:c);
 if(k)__atomic_fetch_or(&trace->ops137,1u<<(i+5*(k-1)),__ATOMIC_RELAXED);
 if(k==1&&i==0){
  unsigned val=__atomic_load_n(&trace->pref137,__ATOMIC_ACQUIRE);
  if(val==1||val==2)return val-1;
 }
 U result=defaults137[i](a,b,c,d,e,f);
 if(k==1&&(i==1||i==4))__atomic_store_n(&trace->pref137,i==4?0:1+(c&1),__ATOMIC_RELEASE);
 return result;
}
#define DEF137(n) static U method137_##n(U a,U b,U c,U d,U e,U f){return call137(n,a,b,c,d,e,f);}
DEF137(0) DEF137(1) DEF137(2) DEF137(3) DEF137(4)
static void install137(void){
 if(!trace->on137)return;
 const char *names[]={"boolForKey:","setBool:forKey:","objectForKey:","setObject:forKey:","removeObjectForKey:"};
 Imp callbacks[]={method137_0,method137_1,method137_2,method137_3,method137_4};
 U cls=cl10("NSUserDefaults");
 if(!cls)return;
 for(int i=0;i<5;i++){
  U m=((U(*)(U,U))0x7ff802a2ea3b)(cls,sel9(names[i]));
  if(m)defaults137[i]=((Imp(*)(U,Imp))0x7ff802a35a86)(m,callbacks[i]);
 }
}
