// One request at a time. Quarantine a desynchronized pipe for this session.
static char exchange153(int tx,int rx,char command,int ms){
 static int lost;
 char ans;
 struct pollfd f={tx,POLLOUT,0};
 if(lost)return 'E';
 if(poll(&f,1,0)==1&&(f.revents&POLLOUT)&&write(tx,&command,1)==1){
  f=(struct pollfd){rx,POLLIN,0};
  if(poll(&f,1,ms)==1&&(f.revents&POLLIN)&&read(rx,&ans,1)==1)return ans;
 }
 lost=1;
 return 'E';
}
