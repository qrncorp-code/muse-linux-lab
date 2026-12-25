static struct {U addr,path,modified;} records[2048];
static struct {unsigned version,count;void *records,*notification;unsigned char detached,libsystem;} infos;
static void images_init(void){
 unsigned n=count_images(NULL);assert(n<2048);
 for(unsigned i=0;i<n;i++){
 records[i].addr=get_header(NULL,i);
 records[i].path=(U)get_name(NULL,i);
 }
 records[n].addr=0x300000000;records[n].path=(U)"/usr/lib/libobjc-trampolines.dylib";
 infos=(typeof(infos)){2,n+1,records,NULL,0,1};
}
