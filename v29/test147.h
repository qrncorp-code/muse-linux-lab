static int attempt147(AX145*o){
 U action=text145("AXPress");
 int err=((int(*)(AX145*,U))*(U*)0x104954728)(o,action);
 drop144(action);return err;
}
static int test147(AX145*w,U key,U*arr){
 AX145*box=(AX145*)at145(*arr,1);
 int (*get)(AX145*,U,U*)=(void*)*(U*)0x104953b10;
 int (*names)(AX145*,U*)=(void*)*(U*)0x104954540;
 U a=0,value=text145("AXValue"),v=0;
 if(names(box,&a))return 40;
 if(!getenv("TEST147")){
  if(length145(a)||attempt147(box)!=axAction145)return 41;
  drop144(a);drop144(value);return 0;
 }
 char name[64];
 if(length145(a)!=1||!name145(at145(a,0),name)||strcmp(name,"AXPress"))return 42;
 drop144(a);
 if(get(box,value,&v)||v!=*(U*)0x7ff840240010UL)return 43;
 drop144(v);
 if(attempt147((AX145*)at145(*arr,2))!=axAction145)return 44;
 if(attempt147(box))return 45;
 if(attempt147(box)!=axInvalid145)return 46;
 U until=mono()+3000000000UL;
 while(mono()<until){
  rest23(50000000);
  if(get(w,key,&a))continue;
  if(length145(a)==3&&!get((AX145*)at145(a,1),value,&v)){
   int changed=v==*(U*)0x7ff840240008UL;
   drop144(v);
   if(changed){drop144(*arr);*arr=a;drop144(value);return 0;}
  }
  drop144(a);
 }
 return 47;
}
