// Mach VM protection is confined to live anonymous guest pages.
// 3 is permanently sealed, 4 temporary read-only, 5 temporary inaccessible.
static int protect120(greg_t *r){
 if(r[REG_RAX]!=0x100000e)return 0;
 U addr=r[REG_RSI],len=r[REG_RDX],max=r[REG_R10],prot=r[REG_R8];
 U offset=addr-(U)anon_base;
 r[REG_RAX]=1;
 if(r[REG_RDI]){r[REG_RAX]=4;return 1;}
 if(offset>=ANON_CAP||len>ANON_CAP-offset)return 1;
 if(!len){r[REG_RAX]=0;return 1;}
 if(max>1||(prot!=0&&prot!=1&&prot!=3)||(max&&prot!=1)){
  r[REG_RAX]=2;return 1;
 }
 unsigned first=offset/4096,end=(offset+len+4095)/4096;
 enter16();
 if(end>top16)goto done120;
 for(unsigned j=first;j<end;j++){
  unsigned state=pages16[j];
  if(state==3){r[REG_RAX]=2;goto done120;}
  if(state!=1&&state!=4&&state!=5)goto done120;
 }
 r[REG_RAX]=2;
 if(!mprotect(anon_base+4096UL*first,4096UL*(end-first),prot==3?PROT_READ|PROT_WRITE:prot==1?PROT_READ:PROT_NONE)){
  memset(pages16+first,max?3:prot==1?4:prot==0?5:1,end-first);
  if(max)trace->ro++;
  r[REG_RAX]=0;
 }
done120:
 leave16();return 1;
}
