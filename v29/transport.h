#include <sys/socket.h>
static void transport(void){
 int fd=atoi(getenv("NETFD"));struct timeval timeout={7,0};
 setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof timeout);
 size_t len=strnlen(trace->url10,8192);
 unsigned result[2]={0};
 if(len&&len<8192&&send(fd,trace->url10,len,MSG_NOSIGNAL)==len&&recv(fd,result,8,MSG_WAITALL)==8&&recv(fd,trace->metadata11,9224,MSG_WAITALL)==9224&&result[1]<=sizeof trace->body10&&(!result[1]||recv(fd,trace->body10,result[1],MSG_WAITALL)==result[1])){
 trace->status10=result[0];trace->size10=result[1];
 }
 memset(trace->url10,0,8192);trace->net10=2;
}
static void send22(struct lane27 *lane,int fd){
 struct timeval timeout={7,0};
 setsockopt(fd,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof timeout);
 setsockopt(fd,SOL_SOCKET,SO_SNDTIMEO,&timeout,sizeof timeout);
 unsigned hdr[]={lane->plen22,lane->psize22},out[2]={0};
 lane->code22=lane->got22=0;
 if(hdr[0]&&hdr[0]<8192&&hdr[1]<=sizeof lane->payload22&&
 send(fd,hdr,8,MSG_NOSIGNAL)==8&&send(fd,lane->purl22,hdr[0],MSG_NOSIGNAL)==hdr[0]&&
 send(fd,lane->fields22,24576,MSG_NOSIGNAL)==24576&&
 send(fd,lane->payload22,hdr[1],MSG_NOSIGNAL)==hdr[1]&&
 recv(fd,out,8,MSG_WAITALL)==8&&recv(fd,lane->mime22,256,MSG_WAITALL)==256&&out[1]<=sizeof lane->reply22&&
 (!out[1]||recv(fd,lane->reply22,out[1],MSG_WAITALL)==out[1])){
 lane->code22=out[0];lane->got22=out[1];
 }else shutdown(fd,SHUT_RDWR);
 memset(lane->fields22,0,24576);memset(lane->purl22,0,8192);memset(lane->payload22,0,sizeof lane->payload22);
 lane->post22=2;
}
static int postfd27(int i){
 char name[16];snprintf(name,sizeof name,"POSTFD%d",i);
 const char *s=getenv(name);assert(s);return atoi(s);
}
static pthread_t io27[LANES27+1];
static _Atomic int stopping27;
static void *worker27(void *arg){
 U i=(U)arg;
 int fd=i<LANES27?postfd27(i):atoi(getenv("NETFD"));
 while(!stopping27){
  if(i==LANES27){
   if(trace->net10==1)transport();else usleep(4000);
  }else{
   struct lane27 *lane=&trace->lanes[i];
   if(lane->post22==1)send22(lane,fd);else usleep(2000);
  }
 }
 return NULL;
}
static void start27(void){
 for(U i=0;i<=LANES27;i++)assert(!pthread_create(io27+i,NULL,worker27,(void*)i));
}
static void stop27(void){
 stopping27=1;
 for(int i=0;i<LANES27;i++)shutdown(postfd27(i),SHUT_RDWR);
 shutdown(atoi(getenv("NETFD")),SHUT_RDWR);
 for(int i=0;i<=LANES27;i++)pthread_join(io27[i],NULL);
}
