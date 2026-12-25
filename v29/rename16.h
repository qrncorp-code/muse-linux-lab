// Called under the VFS lock. Unlinked nodes remain valid for open handles.
static int move16(unsigned op,const char*src,const char*dest){
 if(!src||!*src||strnlen(src,224)>=224)return 2;
 struct vnode*v=find12(src);
 if(!v)return 2;
 if(v<nodes+base12||!eligible12(src))return 30;
 if(op==137){
 if(v->size>=0)return 20;
 size_t n=strlen(src);
 for(int i=0;i<nn;i++)if(!strncmp(nodes[i].name,src,n)&&nodes[i].name[n]=='/')return 66;
 v->name[0]=0;return 0;
 }
 if(v->size<0)return 21;
 if(op==10){v->name[0]=0;return 0;}
 if(!dest||!eligible12(dest))return 30;
 if(!strcmp(src,dest))return 0;
 char dir[224];strcpy(dir,dest);
 char *slash=strrchr(dir,'/');
 if(!slash||!slash[1]||!strcmp(slash+1,"."))return 22;
 *slash=0;struct vnode*parent=find12(dir);
 if(!parent)return 2;
 if(parent->size>=0)return 20;
 struct vnode*old=find12(dest);
 if(old){
 if(old<nodes+base12)return 30;
 if(old->size<0)return 21;
 old->name[0]=0;
 }
 strcpy(v->name,dest);return 0;
}
