static struct vnode { char name[224];long size;void*data;} nodes[1024];
static int nn;
static struct {struct vnode *node;U off;int write;unsigned flags;} handles[128];
static void vload(char*line){
 assert(nn<1024);struct vnode*v=nodes+nn++;
 assert(sscanf(line,"vfs %ld %223[^\n]",&v->size,v->name)==2);
 if(v->size>0){
 assert(v->size<256*1024*1024);
 // Read-only resources stay file-backed so Linux can reclaim unused pages.
 off_t pos=ftello(stdin);
 if(pos>=0){
 size_t delta=pos%4096;
 void *base=mmap(NULL,v->size+delta,PROT_READ,MAP_PRIVATE,fileno(stdin),pos-delta);
 assert(base!=MAP_FAILED);
 v->data=(char*)base+delta;
 assert(!fseeko(stdin,pos+v->size,SEEK_SET));
 }else{
 v->data=mmap(NULL,v->size,3,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
 assert(v->data!=MAP_FAILED && fread(v->data,1,v->size,stdin)==v->size);
 assert(!mprotect(v->data,v->size,1));
 }
 }
}
#include "flock20.h"
#include "ram12.h"
#include "attrs18.h"
#include "rename16.h"
static int locked12(greg_t*r){
 int op=r[REG_RAX]-0x2000000;
 U a=r[REG_RDI],b=r[REG_RSI],c=r[REG_RDX],d=r[REG_R10],res=0;
 int err=0,fd=(int)(op==197?r[REG_R8]:a)-800;
 struct vnode*v=NULL;char joined16[224];
 switch(op){
 case 10:case 128:case 137:err=move16(op,(const char*)a,(const char*)b);if(!err)trace->move16++;goto out;
 case 463:case 464:case 466:case 470:case 475:{
 const char *name=(const char*)b;
 if(!name){err=14;goto out;}
 if(!*name){err=2;goto out;}
 if(*name!='/'){
 if((unsigned)fd>=128||!handles[fd].node){err=9;goto out;}
 struct vnode*dir=handles[fd].node;
 if(dir->size>=0){err=20;goto out;}
 while(name[0]=='.'&&name[1]=='/')name+=2;
 if(strstr(name,"..")){err=13;goto out;}
 size_t l=strlen(dir->name),m=strnlen(name,224);
 if(l+1+m>=sizeof joined16){err=63;goto out;}
 memcpy(joined16,dir->name,l+1);
 if(strcmp(name,".")){joined16[l]='/';memcpy(joined16+l+1,name,m+1);}
 name=joined16;
 }
 a=(U)name;b=c;op=op==475?136:op==470?338:op==466?33:5;
 break;}
 case 136:case 5:case 398:case 33:case 338:case 340:case 220:case 188:case 190:case 58:break;
 case 131:case 406:case 201:case 154:case 414:case 415:case 4:case 397:case 95:case 3:case 396:case 6:case 399:case 339:case 199:case 197:case 153:case 173:case 92:case 344:
 if((unsigned)fd>=128 || !(v=handles[fd].node))return 0;
 break;
 default:return 0;
 }
 if(!v){
 if(!a)return 0;
 if(!*(const char*)a){err=2;goto out;}
 const char*p=(void*)a;if(!strncmp(p,"//System/Library/PrivateFrameworks/CoreEmoji.framework",strlen("//System/Library/PrivateFrameworks/CoreEmoji.framework")))p++;size_t len=strnlen(p,224);if(len==224){err=63;goto out;}if(len>1&&p[len-1]=='/'){while(len>1&&p[len-1]=='/')len--;memmove(joined16,p,len);joined16[len]=0;p=joined16;}
 for(int i=0;i<nn;i++)if(strlen(nodes[i].name)==len&&!memcmp(p,nodes[i].name,len)){v=nodes+i;break;}
 unsigned k=__atomic_fetch_add(&trace->nv,1,__ATOMIC_RELAXED)%4096;
 trace->ops[k]=op;trace->hit[k]=!!v;memcpy(trace->paths[k],p,len);trace->paths[k][len]=0;
 if(op==136||((op==5||op==398)&&(b&512))){
 if(v&&(op==136||(b&2048))){err=17;goto out;}
 if(!v&&eligible12(p)){
 char dir[224];strcpy(dir,p);*strrchr(dir,'/')=0;
 struct vnode*parent=find12(dir);
 if(parent&&parent->size<0){
 v=create12(p,op==136);if(!v){err=28;goto out;}
 if(op==136){trace->dirs12++;goto out;}
 trace->files12++;
 }
 }
 }
 if(!v){err=2;goto out;}
 }
 switch(op){
 case 220:if(v<nodes+base12){err=45;break;}err=attrs18(v,(void*)b,(void*)c,d,r[REG_R8]);if(!err)trace->nattr18++;else trace->attrfail18++;break;
 case 33:if((b&2)&&v<nodes+base12)err=30;break;
 case 338:case 340:case 339:{
 unsigned char*s=(void*)b;memset(s,0,144);*(int*)s=1;*(short*)(s+4)=v>=nodes+base12?(v->size<0?0040700:0100600):(v->size<0?0040555:0100444);*(short*)(s+6)=1;*(U*)(s+8)=2+(v-nodes);
 if(v>=nodes+base12){*(unsigned*)(s+16)=local_ids[1];*(unsigned*)(s+20)=local_ids[2];}
 *(U*)(s+96)=v->size<0?0:v->size;*(U*)(s+104)=(v->size+511)/512;*(int*)(s+112)=4096;break;}
 case 131:err=flock20(fd,b);break;
 case 5:case 398:
 if((b&3)&&(v<nodes+base12||v->size<0)){err=30;break;}
 
 for(fd=0;fd<128;fd++)if(!handles[fd].node){handles[fd].node=v;handles[fd].off=(b&8)&&v->size>0?v->size:0;handles[fd].flags=b;handles[fd].write=!!(b&3);res=800+fd;break;}
 if(!res)err=24;
 else if((b&48)&&(err=flock20(fd,((b>>4)&3)|(b&4))))handles[fd].node=NULL;
 else if((b&3)&&(b&1024)){memset(v->data,0,CAP12);v->size=0;handles[fd].off=0;}
 break;
 case 95:if(v<nodes+base12)err=30;break;
 case 201:{
 if(!handles[fd].write||v<nodes+base12||v->size<0){err=9;break;}
 if((long)b<0){err=22;break;}
 if(b>CAP12){err=28;break;}
 if(b<(U)v->size)memset((char*)v->data+b,0,v->size-b);
 if(b>(U)v->size)memset((char*)v->data+v->size,0,b-v->size);
 v->size=b;trace->truncate18++;break;}
 case 154:case 415:case 4:case 397:{
 int positional=op==154||op==415;
 U off=positional?d:((handles[fd].flags&8)&&v->size>=0?(U)v->size:handles[fd].off);
 if(!handles[fd].write||v<nodes+base12||v->size<0){err=9;break;}
 if(off>CAP12||c>CAP12-off){err=28;break;}
 if(!c)break;
 memcpy(v->data+off,(void*)b,c);if(!positional)handles[fd].off=off+c;
 if(off+c>(U)v->size)v->size=off+c;
 trace->writes12+=c;res=c;break;}
 case 6:case 399:locks20[fd]=0;handles[fd].node=NULL;break;
 case 199:{long o=b+(c==1?handles[fd].off:c==2?v->size:0);if(o<0||c>2)err=22;else res=handles[fd].off=o;break;}
 case 3:case 396:case 153:case 173:case 414:{
 U o=op==153||op==173||op==414?d:handles[fd].off;
 if(v->size<0){err=21;break;}
 if(o<(U)v->size){res=v->size-o;if(c<res)res=c;memcpy((void*)b,v->data+o,res);if(op==3||op==396)handles[fd].off+=res;trace->nread+=res;}break;}
 case 197:{U off=r[REG_R9];if(c!=1||v->size<=0||off>v->size||b>v->size-off)err=22;else{res=(U)v->data+off;trace->nmaps++;}break;}
 case 92:case 406:
 if(b==1)res=!!(handles[fd].flags&0x1000000);
 else if(b==2)handles[fd].flags=(handles[fd].flags&~0x1000000u)|((c&1)<<24);
 else if(b==4)handles[fd].flags=(handles[fd].flags&~12u)|(c&12);
 else if(b==3)res=handles[fd].flags&15;else if(b==50)strcpy((char*)c,v->name);else err=45;
 break;
 case 58:err=22;break;
 case 344:{
 if(v->size>=0){err=20;break;}
 if(d)*(U*)d=handles[fd].off;
 size_t plen=strlen(v->name);
 for(;handles[fd].off<nn;handles[fd].off++){
 unsigned i=handles[fd].off;
 const char*s=nodes[i].name;
 if(strncmp(s,v->name,plen))continue;
 if(plen>1&&s[plen]!='/')continue;
 s+=plen+(plen>1);
 if(!*s||strchr(s,'/'))continue;
 size_t n=strlen(s),size=(21+n+7)&~7UL;
 if(size>c-res)break;
 unsigned char*e=(void*)(b+res);memset(e,0,size);
 *(U*)e=i+2;*(U*)(e+8)=i+1;*(short*)(e+16)=size;*(short*)(e+18)=n;e[20]=nodes[i].size<0?4:8;
 memcpy(e+21,s,n);res+=size;
 }
 break;}
 default:err=45;
 }
out:if(v&&strstr(v->name,"/transaction.lock")&&trace->nlock20<64){
 unsigned *o=trace->oplock20[trace->nlock20++];o[0]=op;o[1]=(op==5||op==398||op==92||op==406||op==131)?b:0;o[2]=err;}
 r[REG_RAX]=err?err:res;r[REG_EFL]=(r[REG_EFL]&~1UL)|!!err;return 1;
}

static int vfs(greg_t*r){
 static unsigned busy;
 while(__atomic_exchange_n(&busy,1,__ATOMIC_ACQUIRE))__asm__ volatile("pause");
 int result=locked12(r);
 __atomic_store_n(&busy,0,__ATOMIC_RELEASE);
 return result;
}
