static unsigned qlimit[PORTS20];
static _Atomic unsigned timer[PORTS20];static _Atomic U due[PORTS20];
static U guards[PORTS20];static unsigned guarded[PORTS20];
static unsigned sets[PORTS20];static unsigned char member[PORTS20][PORTS20];
static int portset(greg_t*r){
 if(r[REG_RAX]==0x100005b&&port_count<PORTS20){unsigned i=reserve_port();if(i>=PORTS20)return 0;r[REG_RAX]=timer[i]=ports[i]=(i+1)*256+3;return 1;}
 for(unsigned i=0;i<port_count;i++)if(timer[i]&&timer[i]==r[REG_RDI]){switch(r[REG_RAX]){case 0x100005c:timer[i]=0;due[i]=0;break;case 0x100005d:due[i]=r[REG_RSI];break;case 0x100005e:{U previous=atomic_exchange(&due[i],0);if(r[REG_RSI])*(U*)r[REG_RSI]=previous;break;}default:return 0;}r[REG_RAX]=0;return 1;}
 if(r[REG_RDI])return 0;
 unsigned op=r[REG_RAX],p=r[REG_RSI],s=r[REG_RDX];
 if(op==0x1000028&&s==1){unsigned *n=(void*)r[REG_R8];r[REG_RAX]=15;for(unsigned i=0;i<port_count;i++)if(p&&ports[i]==p&&!sets[i]){if(!*n){r[REG_RAX]=4;break;}*(unsigned*)r[REG_R10]=qlimit[i]?qlimit[i]:5;*n=1;r[REG_RAX]=0;break;}return 1;}
 if(op==0x1000029||op==0x100002a){r[REG_RAX]=15;for(unsigned i=0;i<port_count;i++)if(p&&ports[i]==p&&!sets[i]){r[REG_RAX]=4;if(op==0x1000029&&!guarded[i]){guards[i]=r[REG_RDX];guarded[i]=1;r[REG_RAX]=0;}else if(op==0x100002a&&guarded[i]&&guards[i]==r[REG_RDX]){guarded[i]=0;r[REG_RAX]=0;}break;}return 1;}
 if(op==0x100004c){r[REG_RAX]=15;for(unsigned i=0;i<port_count;i++)if(p&&p==ports[i]){*(unsigned*)r[REG_RDX]=sets[i]?0x80000:0x20000|(refs[i]?0x10000:0);r[REG_RAX]=0;break;}return 1;}
 if(op==0x1000010&&(p==3||p==1)){
 unsigned name=0,n=p==1?ordinary114(&name):reserve_port();if(n>=PORTS20)return 0;
 if(p==3)name=sets[n]=256*(n+1)+3;
 __atomic_store_n(&ports[n],name,__ATOMIC_RELEASE);
 *(unsigned*)r[REG_RDX]=ports[n];r[REG_RAX]=0;return 1;}
 if(op==0x1000016||op==0x1000017||op==0x1000014){
 for(unsigned i=0;i<port_count;i++)if(ports[i]==p&&!sets[i]){
 for(unsigned j=0;j<port_count;j++)if((sets[j]==s&&s)||(!s&&op==0x1000014)){
 if(op==0x1000017&&!member[i][j]){r[REG_RAX]=12;return 1;}
 if(op==0x1000016&&member[i][j]){r[REG_RAX]=11;return 1;}
 if(op==0x1000014){memset(member[i],0,PORTS20);}member[i][j]=(op!=0x1000017&&s);r[REG_RAX]=0;return 1;}
 }}
 return 0;
}
