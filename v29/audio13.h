// No CoreAudio devices are exposed in the guest. Handle only the selectors
// for the device list and the three default device IDs.
static int devices13(unsigned id,unsigned*addr,unsigned qual,void*spec,unsigned*len,void*out){
 if(id==1&&addr&&len){
  unsigned k=addr[0];
  if(k==0x64657623){*len=0;trace->audio13++;return 0;}
  if((k==0x64496e20||k==0x644f7574||k==0x734f7574)&&out&&*len>=4){
   *len=4;*(unsigned*)out=0;trace->audio13++;return 0;
  }
 }
 return ((int(*)(unsigned,unsigned*,unsigned,void*,unsigned*,void*))0x7ff805a7b73f)(id,addr,qual,spec,len,out);
}
static int audioSize13(unsigned id,unsigned*addr,unsigned qual,void*spec,unsigned*len){
 if(id==1&&addr&&len&&addr[0]==0x64657623){*len=0;trace->audio13++;return 0;}
 return ((int(*)(unsigned,unsigned*,unsigned,void*,unsigned*))0x7ff805a82330)(id,addr,qual,spec,len);
}
