#define MSG24 ((Imp)0x7ff802a28080)
static U cls24(const char*s){return ((U(*)(const char*))0x7ff802a2ca26)(s);}
static int loaded24;
static int load24(void){
 unsigned n=trace->len24;
 if(!n)return 1;
 U data=MSG24(cls24("NSData"),sel9("dataWithBytes:length:"),(U)trace->buf24,n,0,0);
 U list=MSG24(cls24("NSPropertyListSerialization"),sel9("propertyListWithData:options:format:error:"),data,1,0,0);
 memset(trace->buf24,0,n);
 if(!list||send9(list,"count")>32)return 0;
 for(U i=0;i<send9(list,"count");i++){
 U item=MSG24(list,sel9("objectAtIndex:"),i,0,0,0);
 records15[i]=send9(item,"mutableCopy");
 if(!records15[i])return 0;
 trace->loaded24++;
 }
 return 1;
}
static int save24(void){
 U items=send9(cls24("NSMutableArray"),"array");
 for(int i=0;i<32;i++)if(records15[i])MSG24(items,sel9("addObject:"),records15[i],0,0,0);
 U data=MSG24(cls24("NSPropertyListSerialization"),sel9("dataWithPropertyList:format:options:error:"),items,200,0,0);
 U n=send9(data,"length");
 if(!n||n>sizeof trace->buf24)return 0;
 memcpy(trace->buf24,(void*)send9(data,"bytes"),n);
 trace->len24=n;trace->commit24=1;
 while(trace->commit24==1){checkpoint();rest23(500000);}
 return trace->commit24==2;
}
