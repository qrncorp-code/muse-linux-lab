static unsigned local_ids[8];
// Darwin getattrlist for the private in-memory filesystem. Fields are 4-byte packed.
static int attrs18(struct vnode*v,const unsigned*req,void*dst,U cap,U opt){
 if(!req||!dst)return 14;
 if((req[0]&65535)!=5||cap<4)return 22;
 unsigned char out[1024]={0};unsigned pos=4,refs[2]={0},mask[5]={0};
 unsigned common=req[1],dir=v->size<0,ret=common>>31;
 unsigned can=0x8e27802f,cm=common&can;
 unsigned dm=dir?(req[3]&5):0,fm=dir?0:(req[4]&0x3607);
 if((!ret||(opt&8))&&(common!=cm||req[2]||req[3]!=dm||req[4]!=fm||req[5]))return 45;
 if(ret)pos+=20;
 mask[0]=cm;mask[2]=dm;mask[3]=fm;
 if(ret)memcpy(out+4,mask,20);
 U inode=2+(v-nodes),size=dir?0:v->size;
 #define A18(x) do {unsigned z=(x);memcpy(out+pos,&z,4);pos+=4;}while(0)
 #define B18(x) do {U z=(x);memcpy(out+pos,&z,8);pos+=8;}while(0)
 if(cm&1){refs[0]=pos;pos+=8;}
 if(cm&2)A18(1);
 if(cm&4)B18(1);
 if(cm&8)A18(dir?2:1);
 if(cm&32)B18(inode);
 if(cm&0x8000)A18(local_ids[0]);
 if(cm&0x10000)A18(local_ids[2]);
 if(cm&0x20000)A18((dir?0040000:0100000)|(v<nodes+base12?(dir?0555:0444):(dir?0700:0600)));
 if(cm&0x40000)A18(0);
 if(cm&0x200000)A18(4|(dir?1:0)|(v>=nodes+base12?2:0));
 if(cm&0x2000000)B18(inode);
 if(cm&0x4000000){
 char parent[224];strcpy(parent,v->name);char*sep=strrchr(parent,'/');
 if(!sep)return 22;
 if(sep==parent)sep++;
 *sep=0;struct vnode*p=find12(parent);if(!p)return 2;
 B18(2+(p-nodes));
 }
 if(cm&0x8000000){refs[1]=pos;pos+=8;}
 if(dm&1)A18(1);
 if(dm&4)A18(!strcmp(v->name,"/"));
 if(fm&1)A18(1);
 if(fm&2)B18(size);
 if(fm&4)B18((size+511)&~511UL);
 if(fm&512)B18(size);
 if(fm&1024)B18((size+511)&~511UL);
 if(fm&4096)B18(0);
 if(fm&8192)B18(0);
 #undef A18
 #undef B18
 for(int i=0;i<2;i++)if(refs[i]){
 const char*name=v->name;if(!i&&name[1])name=strrchr(name,'/')+1;
 unsigned n=strlen(name)+1,ref[]={pos-refs[i],n};
 memcpy(out+refs[i],ref,8);memcpy(out+pos,name,n);pos+=(n+3)&~3U;
 }
 unsigned length=(opt&4)||pos<cap?pos:cap;
 memcpy(out,&length,4);memcpy(dst,out,pos<cap?pos:cap);return 0;
}
