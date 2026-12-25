struct route150 {unsigned seq,pad;U stamp;char ip4[16],ip6[48];};
_Static_assert(sizeof(struct route150)==80,"resolver page");
static const struct route150 *routes150;
static void setup150(void){
 const char *s=getenv("GATEWAY150");
 if(!s)return;
 void *p=mmap(NULL,4096,PROT_READ,MAP_SHARED,atoi(s),0);
 if(p!=MAP_FAILED)routes150=p;
}
static int index150(const char *host){
 const char *names[]={"vm.muse.ai","vm.meta.ai","hatch.metaaivm.com","gateway.meta.ai"};
 if(host)for(int i=0;i<4;i++)if(!strcmp(host,names[i]))return i;
 return -1;
}
static int address150(int i,const void *hints,char dst[48]){
 if(!routes150||i<0||i>=4)return 0;
 int flags[2]={0};
 if(hints)memcpy(flags,hints,sizeof flags);
 // Darwin AI_NUMERICHOST, AI_CANONNAME, AF_INET, AF_INET6.
 if((flags[0]&6)||(flags[1]!=0&&flags[1]!=2&&flags[1]!=30))return 0;
 const struct route150 *p=&routes150[i];
 unsigned before=__atomic_load_n(&p->seq,__ATOMIC_ACQUIRE);
 if(!before||(before&1)||mono()-p->stamp>90000000000UL)return 0;
 if(flags[1]==30||(!flags[1]&&!p->ip4[0]))memcpy(dst,p->ip6,48);
 else memcpy(dst,p->ip4,16);
 __atomic_thread_fence(__ATOMIC_ACQUIRE);
 return before==__atomic_load_n(&p->seq,__ATOMIC_RELAXED)&&dst[0]&&!dst[47]&&strspn(dst,"0123456789.:abcdefABCDEF")==strlen(dst);
}
