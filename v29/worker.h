/* One-process ABI check. Only the three known CoreGraphics functions run
 * here. Darwin's workq_kernreturn protocol isn't available in this probe. */
typedef struct {
 Measure fn[3];
 double result[3];
 pthread_t owner;
 unsigned done;
} Probe;
static void *local_queue(void *arg){
 Probe *job=arg;
 if(pthread_equal(job->owner,pthread_self()))return NULL;
 for(unsigned j=0;j<3;j++){
  job->result[j]=job->fn[j]((Rect){10,5,12,-8});
  job->done++;
 }
 return job;
}
static void check_local_queue(U slots[3],double want[3]){
 pthread_t worker;
 Probe job={.owner=pthread_self()};
 for(unsigned j=0;j<3;j++){
  U addr=*(U*)slots[j];
  job.fn[j]=(Measure)addr;
  assert(!mprotect((void*)(addr&~4095UL),4096,PROT_READ|PROT_EXEC));
 }
 assert(!pthread_create(&worker,NULL,local_queue,&job));
 void *res=NULL;
 assert(!pthread_join(worker,&res));
 assert(res==&job && job.done==3);
 for(unsigned j=0;j<3;j++)assert(job.result[j]==want[j]);
 puts("PASS local pthread: CoreGraphics 3/3");
}
