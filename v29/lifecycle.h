static U name13(int i){static U addresses[]={0x7ff843b8a958,0x7ff843b8a948,0x7ff843b8aa00,0x7ff843b8aa08,0x7ff843b8a988,0x7ff843b8a978,0x7ff8407012a8,0x7ff840701298,0x7ff843b8aa50,0x7ff843b8a970};return *(U*)addresses[i];}
static U center13(void){return send9(((U(*)(const char*))0x7ff802a2ca26)("NSNotificationCenter"),"defaultCenter");}
static void noticed13(U a,U b,U note){
 U name=send9(note,"name");
 for(int j=0;j<10;j++)if(((Imp)0x7ff802a28080)(name,sel9("isEqualToString:"),name13(j),0,0,0)&1)trace->notes13[j]++;
}
static void observe13(void){
 U cls=((U(*)(U,const char*,U))0x7ff802a2f6d0)(((U(*)(const char*))0x7ff802a2ca26)("NSObject"),"HostEvents13",0);
 if(!cls)return;
 U sel=sel9("didObserve:");
 if(!((char(*)(U,U,U,const char*))0x7ff802a2fa2b)(cls,sel,(U)noticed13,"v@:@"))return;
 ((void(*)(U))0x7ff802a2bfde)(cls);
 U obj=send9(cls,"new"),center=center13();
 for(int j=0;j<10;j++)((Imp)0x7ff802a28080)(center,sel9("addObserver:selector:name:object:"),obj,sel,name13(j),0);
 trace->watch13=1;
}
static void post13(int idx,U target){
 if(!trace->watch13||trace->notes13[idx])return;
 trace->attempt13|=1<<idx;
 ((Imp)0x7ff802a28080)(center13(),sel9("postNotificationName:object:"),name13(idx),target,0,0);
 trace->return13|=1<<idx;
}
