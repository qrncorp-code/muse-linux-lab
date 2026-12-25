extern unsigned mach_task_self_;
extern int task_get_special_port(unsigned,int,unsigned*),bootstrap_look_up(unsigned,const char*,unsigned*),mach_port_deallocate(unsigned,unsigned);
extern unsigned mach_host_self(void);
extern int host_info(unsigned,int,int*,unsigned*);
extern long read(int,void*,unsigned long),write(int,const void*,unsigned long);
extern void *dispatch_get_global_queue(long,unsigned long),*pthread_self(void);
extern void dispatch_sync_f(void*,void*,void(*)(void*));
extern void dispatch_async_f(void*,void*,void(*)(void*));
extern void* dispatch_semaphore_create(long);
extern long dispatch_semaphore_signal(void*),dispatch_semaphore_wait(void*,unsigned long);
extern unsigned long dispatch_time(unsigned long,long);
static unsigned bp;
static void *sema,*mainThread;
typedef struct {char c,result;} Request;
static void lookup(void*arg){
 Request *r=arg;
 const char *names[]={"org.darlinghq.iokitd","com.apple.system.notification_center","com.apple.cfprefsd.daemon","com.apple.cfprefsd.agent","com.apple.windowserver.active","com.apple.windowserver","com.apple.coreservices.launchservicesd","com.apple.trustd.agent"};
 unsigned port=0;
 int rc=bootstrap_look_up(bp,names[r->c-'0'],&port);
 if(!rc && port){r->result='Y';mach_port_deallocate(mach_task_self_,port);}
 if(rc==1102)r->result='N';
 if(pthread_self()==mainThread)r->result='E';
 dispatch_semaphore_signal(sema);
}
int main(void){
 char c;
 sema=dispatch_semaphore_create(0);mainThread=pthread_self();
 while(read(0,&c,1)==1){
  Request r={c,'E'};
  if(c=='H'){
   unsigned count=8;int values[8]={0};unsigned host=mach_host_self();
   int err=host_info(host,5,values,&count);mach_port_deallocate(mach_task_self_,host);
   if(err||count!=8||write(1,values,32)!=32)return 4;
   continue;
  }
  if(c=='B' && (bp||!task_get_special_port(mach_task_self_,4,&bp)) && bp)r.result='B';
  if(bp && c>='0' && c<='7'){
   dispatch_async_f(dispatch_get_global_queue(0,0),&r,lookup);
   if(dispatch_semaphore_wait(sema,dispatch_time(0,3000000000L)))return 3;
  }
  if(write(1,&r.result,1)!=1)return 2;
 }
 return 0;
}
