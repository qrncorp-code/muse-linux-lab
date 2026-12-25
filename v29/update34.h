// Validate property-list updates without reading or logging credential contents.
// Service, account, class and group cannot be changed by an update.
static U attr34(const char *s){
 return MSG24(cls24("NSString"),sel9("stringWithUTF8String:"),(U)s,0,0,0);
}
static int merge34(U obj,U changes){
 if(!changes||!supported15(changes))return -25291;
 U names=send9(changes,"allKeys"),count=send9(names,"count");
 if(!count||count>16)return -25291;
 for(U j=0;j<count;j++){
  U k=MSG24(names,sel9("objectAtIndex:"),j,0,0,0);
  U v=MSG24(changes,sel9("objectForKey:"),k,0,0,0);
  if(same15(k,*(U*)0x7ff840634120)||same15(k,attr34("gena"))){
   if(!(MSG24(v,sel9("isKindOfClass:"),cls24("NSData"),0,0,0)&1))return -25291;
   continue;
  }
  if(same15(k,attr34("pdmn"))||same15(k,attr34("labl"))||same15(k,attr34("desc"))||same15(k,attr34("icmt"))){
   if(!(MSG24(v,sel9("isKindOfClass:"),cls24("NSString"),0,0,0)&1))return -25291;
   continue;
  }
  U old=MSG24(obj,sel9("objectForKey:"),k,0,0,0);
  if(!old||!same15(old,v))return -25291;
 }
 MSG24(obj,sel9("addEntriesFromDictionary:"),changes,0,0,0);
 return 0;
}
