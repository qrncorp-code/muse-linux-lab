static U app11,window11;
static unsigned focused11;
static Imp active11[3];
static U isactive11(U a,U b,U c,U d,U e,U f){return a==app11?focused11:active11[0](a,b,c,d,e,f);}
static U iskey11(U a,U b,U c,U d,U e,U f){return a==window11?focused11:active11[1](a,b,c,d,e,f);}
static U ismain11(U a,U b,U c,U d,U e,U f){return a==window11?focused11:active11[2](a,b,c,d,e,f);}
static void focusHooks11(void){
 const char*names[]={"isActive","isKeyWindow","isMainWindow"};
 Imp methods[]={isactive11,iskey11,ismain11};
 for(int i=0;i<3;i++){
 U cls=((U(*)(const char*))0x7ff802a2ca26)(i?"NSWindow":"NSApplication");
 U m=((U(*)(U,U))0x7ff802a2ea3b)(cls,sel9(names[i]));
 if(m)active11[i]=((Imp(*)(U,Imp))0x7ff802a35a86)(m,methods[i]);
 }
}
static void notify149(int idx,U target){
 if(!trace->watch13)return;
 static const U extra[]={0x7ff843b8a990,0x7ff843b8a960,0x7ff843b8aa38,0x7ff843b8aa40};
 U name=idx<10?name13(idx):*(U*)extra[idx-10];
 ((Imp)0x7ff802a28080)(center13(),sel9("postNotificationName:object:"),name,target,0,0);
}
#include "focus149.h"
