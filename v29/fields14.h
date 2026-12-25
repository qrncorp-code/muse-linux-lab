// Only presence and Boolean flags. No values from account data.
static U offsets14[32];
static void fields14(void){
 const char*names[]={"Endo.HatchAccountBrowserHost","Endo.HatchAccountBrowser"};
 const char*keys[]={"browser","webView","coordinator","model","showsWebContent","hasFocusedWebView","refreshTask","preparationTask","onOperationsReady","couldRunOperations","isInvalidated","canShowLoginWelcome"};
 for(int i=0;i<2;i++){
 U cls=((U(*)(const char*))0x7ff802a2ca26)(names[i]);
 if(!cls)continue;
 unsigned n=0;U *fields=((U*(*)(U,unsigned*))0x7ff802a365d0)(cls,&n);
 for(int j=0;j<n;j++){
 const char*name=((const char*(*)(U))0x7ff802a36753)(fields[j]);
 for(int k=0;k<12;k++)if(name&&!strcmp(name,keys[k]))offsets14[k]=((U(*)(U))0x7ff802a35504)(fields[j]);
 }
 }
}
static void browser14(U view){
 if(!offsets14[0])fields14();
 if(!offsets14[0])return;
 U browser=*(U*)(view+offsets14[0]);
 unsigned state=browser?1:0;
 if(browser&&offsets14[3])trace->presentation15=*(unsigned char*)(browser+offsets14[3]);
 if(browser)for(int k=1;k<12;k++)if(offsets14[k]){
 U a=browser+offsets14[k];
 if((k==4||k==5||k==9||k==10)?*(unsigned char*)a!=0:*(U*)a!=0)state|=1<<k;
 }
 if(trace->n14<512&&(!trace->n14||trace->flags14[trace->n14-1]!=state))trace->flags14[trace->n14++]=state;
}
