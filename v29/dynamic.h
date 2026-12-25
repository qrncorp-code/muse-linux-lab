static void missing13(const char*);
static void missing_image(const char*);
static int framework_path(const char*full,const char*s){while(*full){if(!strncmp(full,"/Versions/",10)&&full[10]&&full[11]==47&&strncmp(s,"/Versions/",10))full+=11;if(*full++!=*s++)return 0;}return !*s;}
static _Thread_local const char *d_error;
static unsigned drefs[2048];
static U dynopen(void*d,const char*s,int flags){
 if(!s)return (U)-2;
 if(!strcmp(s,"/usr/lib/libobjc-trampolines.dylib")||!strcmp(s,"libobjc-trampolines.dylib"))return 0x300000000;
 for(unsigned i=0;i<count_images(d);i++)if(framework_path(get_name(d,i),s)){
  __atomic_add_fetch(&drefs[i],1,__ATOMIC_RELAXED);return get_header(d,i);
 }
 missing_image(s);
 d_error="image not in loaded set";return 0;
}
static const char *dynerr(void*d){const char *s=d_error;d_error=NULL;return s;}
static int dynclose(void*d,U h){
 if(h==(U)-2)return 0;
 for(unsigned i=0;i<count_images(d);i++)if(get_header(d,i)==h&&drefs[i]){
  __atomic_sub_fetch(&drefs[i],1,__ATOMIC_RELAXED);return 0;
 }
 d_error="unknown image handle";return -1;
}
typedef unsigned char Byte;
static U varint(Byte **cur,Byte *end){
 U val=0;
 for(unsigned shift=0;*cur<end&&shift<64;shift+=7){
  unsigned v=*(*cur)++;val|=(U)(v&127)<<shift;if(v<128)return val;
 }
 return 0;
}
static U resolve_export(U h,const char *s){
 unsigned *mh=(unsigned*)h,*cmd=mh+8;
 U base=0,off=0,len=0;
 for(unsigned j=0;j<mh[4];j++,cmd+=cmd[1]/4){
  if(*cmd==25&&!strcmp((char*)(cmd+2),"__LINKEDIT"))base=*(U*)(cmd+6)-*(U*)(cmd+10)+image_slide(NULL,h);
  if(*cmd==0x80000033){off=cmd[2];len=cmd[3];}
  if(*cmd==0x80000022&&!len){off=cmd[10];len=cmd[11];}
 }
 if(!base||!len)return 0;
 Byte *root=(Byte*)(base+off),*p=root,*end=root+len;
 while(p<end){
  U n=varint(&p,end);
  if(!*s){
   if(!n)return 0;
   U flags=varint(&p,end);
   if(flags&8)return 0;
   return ((flags&3)==2?0:h)+varint(&p,end);
  }
  if(n>=(U)(end-p))return 0;
  p+=n;int count=*p++,match=0;
  for(int i=0;i<count && p<end;i++){
   Byte *edge=p;U l=strnlen((char*)p,end-p);if(l>=(U)(end-p))return 0;
   p+=l+1;U next=varint(&p,end);
   if(l&&next<len&&!strncmp((char*)edge,s,l)){p=root+next;s+=l;match=1;break;}
  }
  if(!match)return 0;
 }
 return 0;
}
static U dynsym(void*d,U handle,const char*s){
 char name[4096]="_";if(!s||strlen(s)>4094)return 0;
 strcpy(name+1,s);
 if(handle==(U)-5)handle=0x100000000;
 if(!strcmp(name,"__mh_execute_header")&&(handle==(U)-2||handle==0||handle==0x100000000))return 0x100000000;
 if(handle==0x300000000)return resolve_export(handle,name);
 for(unsigned i=0;i<count_images(d);i++){
  U h=get_header(d,i);if(h!=handle&&handle!=(U)-2&&handle!=0)continue;
  U v=resolve_export(h,name);if(v)return v;
 }
 missing13(name);d_error="symbol not found";return 0;
}
static int unwind_info(void*d,U addr,U *out){
 U h=containing(d,addr);if(!h)return 0;
 unsigned *mh=(unsigned*)h,*cmd=mh+8;memset(out,0,40);out[0]=h;
 for(unsigned j=0;j<mh[4];j++,cmd+=cmd[1]/4)if(*cmd==25){
  for(unsigned i=0;i<cmd[16];i++){
   U *sec=(U*)(cmd+18+20*i);
   int k=!strncmp((char*)sec,"__eh_frame",16)?1:!strncmp((char*)sec,"__unwind_info",16)?3:0;
   if(k){out[k]=sec[4]+image_slide(d,h);out[k+1]=sec[5];}
  }
 }
 return out[1]||out[3];
}
static int cache_contains(void*d,const char*path){
 if(path)for(unsigned i=0;i<count_images(d);i++)if(get_header(d,i)>=0x7ff800000000UL&&framework_path(get_name(d,i),path))return 1;
 return 0;
}
static int image_sdk_check(void*d,unsigned *h,U query){
 if(!h||*h!=0xfeedfacf)return 0;
 unsigned *cmd=h+8;
 for(unsigned i=0;i<h[4];i++,cmd+=cmd[1]/4){
 if(cmd[0]!=0x32||cmd[2]!=1)continue;
 unsigned sdk=cmd[4],version=query>>32;
 if((unsigned)query==1)return sdk>=version;
 if((unsigned)query==0xffffffff){
 unsigned year=version>>16,major=sdk>>16,minor=(sdk>>8)&255;
 if(major>=26)return year<2000+major-1 || (year==2000+major-1 && (version&65535)<=0x900);
 if(major>=11)return year<2009+major || (year==2009+major && (version&65535)<=0x900);
 if(major==10)return year<2004+minor || (year==2004+minor && (version&65535)<=0x900);
 }
 }
 return 0;
}
static void image_versions(void*d,unsigned*h,U*block){
 if(!h||*h!=0xfeedfacf||!block)return;
 unsigned *cmd=h+8;
 for(unsigned i=0;i<h[4];i++,cmd+=cmd[1]/4){
 if(cmd[0]==0x32)((void(*)(U*,unsigned,unsigned,unsigned))block[2])(block,cmd[2],cmd[4],cmd[3]);
 if(cmd[0]==0x24)((void(*)(U*,unsigned,unsigned,unsigned))block[2])(block,1,cmd[3],cmd[2]);
 }
}
static int link_version(void*d,const char*name){
 unsigned *h=(void*)0x100000000,*cmd=h+8;
 if(!name||!*name)return -1;
 size_t n=strlen(name);
 for(unsigned i=0;i<h[4];i++,cmd+=cmd[1]/4){
 if(cmd[0]!=12 && cmd[0]!=0x80000018)continue;
 const char *s=(char*)cmd+cmd[2],*p=strrchr(s,'/');
 if(p)s=p+1;
 if(!strncmp(s,"lib",3))s+=3;
 if(!strncmp(name,s,n)&&(!s[n]||s[n]=='.'))return cmd[4];
 }
 return -1;
}
