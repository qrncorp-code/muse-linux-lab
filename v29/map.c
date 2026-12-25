#define _GNU_SOURCE
#include <sys/prctl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <assert.h>
typedef unsigned long U;
typedef struct{U address,length,offset,slide,bytes,flags;unsigned max,initial;} Region;
typedef struct{double x,y,w,h;} Rect;
typedef double (*Measure)(Rect);
static void *place(U address,U length,int prot,int fd,U off){
 void *p=mmap((void*)address,length,prot,MAP_PRIVATE|MAP_FIXED_NOREPLACE|(fd<0?MAP_ANONYMOUS:0),fd,off);
 if(p!=(void*)address){perror("map");exit(2);}
 return p;
}
#include "darwin.h"
#include "worker.h"
static int regions;
static void cache(int f){
 unsigned header[2];
 assert(pread(f,header,8,0x138)==8 && header[1]==4);
 for(int i=0;i<4;i++){
  Region r;
  assert(pread(f,&r,sizeof r,header[0]+i*sizeof r)==sizeof r);
  assert(r.address>=0x7ff800000000 && r.length<=0x40000000);
  place(r.address,r.length,r.bytes?3:r.initial,f,r.offset);
  if(r.bytes){slide(r,f);if(r.address==0x7ff840000000){U *proxy=(U*)0x7ff840098840;proxy[2]=(U)zsize;proxy[3]=(U)zalloc;proxy[4]=(U)zcalloc;proxy[5]=(U)zpage;proxy[6]=(U)zfree;proxy[7]=(U)zresize;proxy[14]=(U)zalign;}assert(!mprotect((void*)r.address,r.length,r.initial));}
  if(!(r.initial&2))ro[nro++]=(typeof(*ro)){r.address,r.length};
  regions++;
 }
}
int main(int argc,char**argv){
 assert(getuid()!=0);
 char line[256],name[80];int idx;U a,n,size,probe[3]={0};
 while(fgets(line,sizeof line,stdin)){
  if(!strncmp(line,"vfs ",4)){vload(line);continue;}
  if(sscanf(line,"cache %d",&idx)==1){assert(idx>=0 && idx<argc-1);cache(atoi(argv[idx+1]));}
  else if(sscanf(line,"refs %lx %lu",&a,&n)==2){assert(nr<8192);ranges[nr].refs=(const char**)a;ranges[nr++].count=n;}
  else if(sscanf(line,"seg %lx %lu %lu",&a,&n,&size)==3){
   assert(size<=n && n<=128*1024*1024);
   void *m=place(a,n,PROT_READ|PROT_WRITE,-1,0);
   assert(fread(m,1,size,stdin)==size);
   if(a==0x100000000||a==0x300000000||a==0x200000000)ro[nro++]=(typeof(*ro)){a,n};
   assert(!mprotect(m,n,(a==0x100000000 || a==0x300000000||a==0x200000000)?5:3));
  }else if(sscanf(line,"probe %79s %lx",name,&a)==2){
   int k=!strcmp(name,"_CGRectGetWidth")?0:!strcmp(name,"_CGRectGetHeight")?1:2;
   probe[k]=a;
  }else return 3;
 }
 printf("Mapped %d cache regions\n",regions);
 U expected[]={0x7ff809756148,0x7ff809756159,0x7ff809766e24};
 double answer[]={12,8,16};
 for(int i=0;i<3;i++){
  assert(probe[i]!=0);U fn=*(U*)probe[i];
  assert(fn==expected[i]);
  void*page=(void*)(fn&~4095UL);
  assert(!mprotect(page,4096,PROT_READ|PROT_EXEC));
  double result=((Measure)fn)((Rect){10,5,12,-8});
  assert(!mprotect(page,4096,PROT_READ));
  printf("Muse slot %lx -> CoreGraphics %lx = %g\n",probe[i],fn,result);
  assert(result==answer[i]);
 }
 puts("PASS CoreGraphics");
 check_local_queue(probe,answer);
 printf("cache pointers %lu\n",fixes);
 printf("locale key %lx\n",*(U*)0x7ff8437bda68);
 index_names(); build_registry();
 assert(regions==28); init12(); return trial(2);
}
