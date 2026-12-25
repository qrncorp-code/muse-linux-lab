static void present9(int input,int output){
 unsigned w=trace->width,h=trace->height,id=trace->winid;
 if(w&&h&&id&&w<=2048&&h<=1536&&trace->online){
  char header[72];
  int web50=trace->enabled24&&trace->embed==2&&strstr(trace->tree[2],"HatchFullWindowConfigurator")&&strstr(trace->tree[5],"HatchEmbedHostContainerView");
  int len=snprintf(header,sizeof header,"%c %u %u %u\n",web50?'B':'F',id,w,h);
  if(write(output,header,len)==len){
   size_t n=w*h*4;
   char*src=(char*)trace->pixels;
   while(n){ssize_t count=write(output,src,n);if(count<=0)break;src+=count;n-=count;}
   unsigned result=0;
   struct pollfd fd={input,POLLIN,0};
   if(!n&&poll(&fd,1,750)>0&&read(input,&result,4)==4){
    unsigned count=result>>8;trace->xstate11=(result>>2)&3;result&=3;
    if(count&&count<=32&&read(input,trace->batch,count*28)==count*28)trace->events=count;
    if(result==1)trace->blank++;
    if(result==2){trace->shown++;int fd=atoi(getenv("MUSE_PREVIEW"));if(pwrite(fd,trace->pixels,w*h*4,0)==(ssize_t)(w*h*4))printf("Preview %ux%u\n",w,h);}
   }
  }
 }
 trace->ready9=0;
}
