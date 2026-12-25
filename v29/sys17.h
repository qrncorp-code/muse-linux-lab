// Read-only Darwin MIB results. Guest pointers are used in the guest only.
#include <time.h>
#include <sys/resource.h>
static unsigned cpus17,limit17;
static U memory17;
static void init17(void){
 struct rlimit lim;if(!getrlimit(RLIMIT_NOFILE,&lim)&&lim.rlim_cur<=0x7fffffff)limit17=lim.rlim_cur;
 long n=sysconf(_SC_NPROCESSORS_ONLN),pages=sysconf(_SC_PHYS_PAGES),size=sysconf(_SC_PAGESIZE);
 if(n>0&&n<=65536)cpus17=n;
 if(pages>0&&size>0)memory17=(U)pages*size;
}
static int result17(greg_t*r,const void*value,U length){
 if(!r[REG_R10]||r[REG_R8]||r[REG_R9])return 0;
 U *size=(void*)r[REG_R10];
 int err=r[REG_RDX]&&*size<length?12:0;
 if(r[REG_RDX]&&!err)memcpy((void*)r[REG_RDX],value,length);
 *size=length;r[REG_RAX]=err;r[REG_EFL]=(r[REG_EFL]&~1UL)|!!err;
 return 1;
}
static int mib17(greg_t*r){
 if(r[REG_RAX]!=0x20000ca||r[REG_RSI]!=2||!r[REG_RDI])return 0;
 const unsigned*m=(void*)r[REG_RDI];
 if(!m[0]&&m[1]==3&&r[REG_R8]&&r[REG_R9]>0&&r[REG_R9]<64){
 static const struct {const char*name;unsigned oid[2];} names[]={
 {"kern.osversion",{1,65}},{"kern.maxfilesperproc",{1,29}},
 {"hw.machine",{6,1}},{"hw.ncpu",{6,3}},{"hw.availcpu",{6,25}},{"hw.memsize",{6,24}},{"hw.pagesize",{6,7}}
 };
 const char *s=(void*)r[REG_R8];U n=r[REG_R9];if(s[n-1]==0)n--;
 for(unsigned i=0;i<sizeof names/sizeof *names;i++)if(strlen(names[i].name)==n&&!memcmp(s,names[i].name,n)){
 greg_t a=r[REG_R8],b=r[REG_R9];r[REG_R8]=r[REG_R9]=0;
 int ok=result17(r,names[i].oid,8);r[REG_R8]=a;r[REG_R9]=b;return ok;
 }
 }
 if(m[0]==1){
 if(m[1]==65)return result17(r,"25G429",7);
 if(m[1]==29&&limit17)return result17(r,&limit17,4);
 }
 if(m[0]==6){
 if(m[1]==1)return result17(r,"x86_64",7);
 if((m[1]==3||m[1]==25)&&cpus17)return result17(r,&cpus17,4);
 if(m[1]==24&&memory17)return result17(r,&memory17,8);
 }
 return 0;
}
