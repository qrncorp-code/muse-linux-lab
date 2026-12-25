// Operates exclusively on disposable test records in the local adapter.
static void profiletest15(void){
 U dict=((U(*)(const char*))0x7ff802a2ca26)("NSMutableDictionary");
 U data=((U(*)(const char*))0x7ff802a2ca26)("NSData");
 U number=((U(*)(const char*))0x7ff802a2ca26)("NSNumber");
 U q=send9(dict,"new"),update=send9(dict,"new"),result=0;
 U sample=((Imp)0x7ff802a28080)(data,sel9("dataWithBytes:length:"),(U)"probe",5,0,0);
 U yes=((Imp)0x7ff802a28080)(number,sel9("numberWithBool:"),1,0,0,0);
 U text=((Imp)0x7ff802a28080)(((U(*)(const char*))0x7ff802a2ca26)("NSString"),sel9("stringWithUTF8String:"),(U)"org.local.muse-test.v15",0,0,0);
 #define SET15(obj,k,v) ((Imp)0x7ff802a28080)(obj,sel9("setObject:forKey:"),v,*(U*)k,0,0)
 SET15(q,0x7ff840634128,text);
 SET15(q,0x7ff840634140,text);
 SET15(q,0x7ff8406334d0,*(U*)0x7ff8406334e0);
 SET15(update,0x7ff840634120,sample);
 unsigned check=0;
 MSG24(update,sel9("setObject:forKey:"),attr34("ak"),attr34("pdmn"),0,0);
 if(profile15(2,q,update)==-25300&&profile15(0,q,0)==-25300&&profile15(1,q,0)==0){
 check|=1;
 if(profile15(1,q,0)==-25299)check|=2;
 if(profile15(2,q,update)==0)check|=4;
 SET15(update,0x7ff840634140,attr34("wrong-account"));
 if(profile15(2,q,update)!=-25291)check=0;
 SET15(q,0x7ff840632658,yes);
 if(profile15(0,q,(U)&result)==0&&same15(sample,result))check|=8;
 send9(result,"release");
 if(profile15(3,q,0)==0&&profile15(0,q,0)==-25300)check|=16;
 }
 trace->test15=check;
 // Group isolation, implicit empty account, duplicate handling, deletion.
 U local=send9(dict,"new");
 SET15(local,0x7ff840634128,text);
 SET15(local,0x7ff8406325c0,text);
 SET15(local,0x7ff840634120,sample);
 unsigned grouped=0;
 if(store21(1,local,0)==0){
 grouped|=1;
 if(store21(1,local,0)==-25299)grouped|=2;
 SET15(local,0x7ff840632658,yes);
 result=0;
 if(store21(0,local,(U)&result)==0&&same15(sample,result))grouped|=4;
 send9(result,"release");
 U blank=send9(((U(*)(const char*))0x7ff802a2ca26)("NSString"),"string");
 SET15(q,0x7ff840634140,blank);
 if(store21(0,q,0)==-25300)grouped|=8;
 SET15(q,0x7ff8406325c0,text);
 if(store21(3,q,0)==0&&store21(0,local,0)==-25300)grouped|=16;
 }
 send9(local,"release");
 trace->grouped21=grouped;
 send9(q,"release");send9(update,"release");
 #undef SET15
}
