static int fd24=-1;
static int init24(void){
 if(!getenv("PROFILEFD"))return 1;
 fd24=atoi(getenv("PROFILEFD"));
 struct timeval t={8,0};
 setsockopt(fd24,SOL_SOCKET,SO_RCVTIMEO,&t,sizeof t);
 setsockopt(fd24,SOL_SOCKET,SO_SNDTIMEO,&t,sizeof t);
 unsigned n=0;
 if(send(fd24,&n,4,MSG_NOSIGNAL)!=4||recv(fd24,&n,4,MSG_WAITALL)!=4||n>sizeof trace->buf24)return 0;
 if(n&&recv(fd24,trace->buf24,n,MSG_WAITALL)!=n)return 0;
 trace->len24=n;trace->enabled24=1;
 return 1;
}
static void commit24(void){
 unsigned n=trace->len24;char ok=0;
 int saved=n&&n<=sizeof trace->buf24&&send(fd24,&n,4,MSG_NOSIGNAL)==4&&send(fd24,trace->buf24,n,MSG_NOSIGNAL)==n&&recv(fd24,&ok,1,MSG_WAITALL)==1&&ok=='Y';
 memset(trace->buf24,0,sizeof trace->buf24);
 if(saved)trace->saved24++;
 trace->commit24=saved?2:3;
}
