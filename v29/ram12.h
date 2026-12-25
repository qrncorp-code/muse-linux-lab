#define CAP12 (256*1024)
static unsigned char pool12[64][CAP12];
static unsigned used12,dirs12,base12;
static int eligible12(const char*p){
 if(strnlen(p,224)>=224||strstr(p,".."))return 0;
 const char *names[]={"/var/empty/Library/Caches/cask","/tmp/.fbstoragekit_trash","/tmp/com.meta.endo","/var/empty/Library/Application Support/com.meta.prototypes.endo.tokens","/var/empty/Library/Application Support/lifecycle","/var/empty/Library/Application Support/AppExit","/var/empty/Library/Caches/com.meta.endo","/var/empty/Library/Application Support/com.meta.endo","/var/empty/Library/WebKit/com.meta.endo","/var/empty/Library/HTTPStorages","/var/empty/Library/Application Support/Hatch","/var/empty/Documents/locales"};
 for(unsigned i=0;i<sizeof names/sizeof *names;i++){
 size_t n=strlen(names[i]);
 if(!strncmp(p,names[i],n)&&(!p[n]||p[n]=='/'))return 1;
 }
 return 0;
}
static struct vnode* find12(const char*p){
 for(int i=0;i<nn;i++)if(!strcmp(nodes[i].name,p))return nodes+i;
 return NULL;
}
static struct vnode* create12(const char*p,int dir){
 if(nn>=1024||strlen(p)>=224||(!dir&&used12>=64))return NULL;
 struct vnode*v=nodes+nn++;
 strcpy(v->name,p);
 v->size=dir?-1:0;
 if(!dir)v->data=pool12[used12++];else dirs12++;
 return v;
}
static void init12(void){
 base12=nn;
 const char*paths[]={"/tmp","/var","/var/empty","/var/empty/Documents","/var/empty/Library","/var/empty/Library/Caches","/var/empty/Library/Application Support","/var/empty/Library/WebKit"};
 for(unsigned i=0;i<sizeof paths/sizeof *paths;i++)if(!find12(paths[i]))create12(paths[i],1);
}
