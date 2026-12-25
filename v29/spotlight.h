// No macOS search index service exists on the Linux host.
static U unavailable13(U a,U b){return 0;}
static void noindex13(U a,U b){trace->batches13++;}
static void noend13(U a,U b,U state,U completion){
 trace->ended13++;
 if(completion){
 U domain=((Imp)0x7ff802a28080)(((U(*)(const char*))0x7ff802a2ca26)("NSString"),sel9("stringWithUTF8String:"),(U)"NSPOSIXErrorDomain",0,0,0);
 U err=((Imp)0x7ff802a28080)(((U(*)(const char*))0x7ff802a2ca26)("NSError"),sel9("errorWithDomain:code:userInfo:"),domain,45,0,0);
 ((void(*)(U,U))((U*)completion)[2])(completion,err);
 }
}
static void index13(void){
 U cls=((U(*)(const char*))0x7ff802a2ca26)("CSSearchableIndex");
 if(!cls)return;
 const char*names[]={"isIndexingAvailable","beginIndexBatch","endIndexBatchWithClientState:completionHandler:"};
 U methods[]={(U)unavailable13,(U)noindex13,(U)noend13};
 for(int j=0;j<3;j++){
 U m=((U(*)(U,U))0x7ff802a2ea3b)(j?cls:*(U*)cls,sel9(names[j]));
 if(m)((U(*)(U,U))0x7ff802a35a86)(m,methods[j]);
 }
}
