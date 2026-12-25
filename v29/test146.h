#include "test147.h"
static int test146(AX145*w){
 U key=text145("AXChildren"),role=text145("AXRole"),title=text145("AXTitle"),arr=0,out=0;
 int (*get)(AX145*,U,U*)=(void*)*(U*)0x104953b10;
 U deadline=mono()+5000000000UL;
 while(get(w,key,&arr)){
  if(mono()>deadline)return 30;
  rest23(50000000);
 }
 if(length145(arr)!=3)return 31;
 const char *roles[]={"AXButton","AXCheckBox","AXTextField"};
 for(int i=0;i<3;i++){
  AX145*node=(AX145*)at145(arr,i);
  char text[64];
  if(get(node,role,&out)||!name145(out,text)||strcmp(roles[i],text))return 32;
  drop144(out);
  int err=get(node,title,&out);
  if(i==2){if(err!=axMissing145||out)return 33;}
  else{
   if(err||!name145(out,text)||strcmp(text,i?"Далее":"Проверка · Test"))return 34;
   drop144(out);
  }
 }
 int status=test147(w,key,&arr);if(status)return status;
 AX145*button=(AX145*)at145(arr,0);
 __atomic_store_n(&audit144->ax145,4,__ATOMIC_RELEASE);
 deadline=mono()+8000000000UL;
 for(;;){
  int err=get(button,title,&out);
  if(err==axInvalid145)break;
  if(err||mono()>deadline)return 35;
  drop144(out);rest23(50000000);
 }
 if(attempt147(button)!=axInvalid145)return 48;
 if(get(w,key,&out)!=axAttr145||out)return 36;
 drop144(arr);drop144(title);drop144(role);drop144(key);
 return 0;
}
