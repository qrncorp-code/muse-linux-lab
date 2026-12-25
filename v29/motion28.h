static unsigned visible28[13],active28,burst28,skip28;
static void inspect28(U layer,unsigned depth,unsigned *nodes,unsigned *keys){
 if(!layer||depth>10||*nodes>=256)return;
 ++*nodes;
 *keys+=send9(send9(layer,"animationKeys"),"count");
 U a=send9(layer,"sublayers"),n=send9(a,"count");
 for(U i=0;i<n&&i<256&&*nodes<256;i++)
  inspect28(((U(*)(U,U,U))0x7ff802a28080)(a,sel9("objectAtIndex:"),i),depth+1,nodes,keys);
}
static void motion28(U view,unsigned depth,const char *name,unsigned index){
 visible28[depth]=(!depth||visible28[depth-1])&&!trace->hide[index]&&trace->alpha[index]>.001;
 if(strcmp(name,"Lottie.LottieAnimationView"))return;
 unsigned nodes=0,keys=0;
 inspect28(send9(view,"layer"),0,&nodes,&keys);
 trace->samples28++;
 if(nodes>trace->nodes28)trace->nodes28=nodes;
 if(keys>trace->keys28)trace->keys28=keys;
 if(visible28[depth]){
  trace->shown28++;
  if(keys)active28=1;
 }
}
