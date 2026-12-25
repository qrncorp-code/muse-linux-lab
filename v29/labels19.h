// Retain only offsets in the app's bundled Russian localization.
static struct vnode*ru19;
static const unsigned off19[]={41056,40512,189736,40460,41312,173796,155852,158572,180928,157228,153708,173720,173320,173100,156308,160168,164860,172632,172668,155776,41516,41692,41928,42132,42212,42352,42408,42484,41264,41204,177672,177520},len19[]={47,112,36,39,10,53,89,150,18,28,81,22,329,36,46,10,42,21,44,33,161,221,188,66,127,43,62,45,106,45,58,137};
static unsigned matched19,permissions40,apps43;
static void label19(U obj){
 static _Thread_local int busy;
 if(!obj||!ru19||busy||!is_main)return;
 busy=1;
 long length=((long(*)(U))0x7ff802ed4977)(obj);
 char s[768];
 if(length>=5&&length<=320&&((unsigned char(*)(U,char*,long,unsigned))0x7ff802ed4b74)(obj,s,sizeof s,0x08000100)){
 if(trace->probe25&&trace->frames>0&&trace->num19<480&&strlen(s)>=8&&((unsigned char)s[0]==208||(unsigned char)s[0]==209)){
 size_t size=strlen(s);
 char *found=memmem((char*)ru19->data,ru19->size,s,size);
 if(found){
 unsigned off=found-(char*)ru19->data,seen=0;
 for(unsigned i=0;i<trace->num19;i++)if(trace->labels19[i][0]==off)seen++;
 if(!seen){unsigned*m=trace->labels19[trace->num19++];m[0]=off;m[1]=size;m[2]=trace->frames;}
 }
 }
 if(!apps43&&ru19->size>=47778&&strlen(s)==74&&!memcmp(s,(char*)ru19->data+47704,74))apps43=1;
 if(!permissions40&&ru19->size>=50495&&strlen(s)==75&&!memcmp(s,(char*)ru19->data+50420,75))permissions40=1;
 for(unsigned k=0;k<32;k++){
 unsigned off=off19[k],n=len19[k];
 if((matched19&(1u<<k))||off+n>ru19->size||strlen(s)!=n||memcmp((char*)ru19->data+off,s,n))continue;
 matched19|=1u<<k;
 unsigned *m=trace->labels19[trace->num19++];m[0]=off;m[1]=n;m[2]=trace->frames;
 }
 }
 busy=0;

}
typedef struct {U a,b;} String19;
static String19 from19(U obj){
 label19(obj);return ((String19(*)(U))0x7ff8049c5170)(obj);
}
static U to19(U a,U b){
 U obj=((U(*)(U,U))0x7ff8049c5530)(a,b);label19(obj);return obj;
}
static U class19(const char *name){return ((U(*)(const char*))0x7ff802a2ca26)(name);}
