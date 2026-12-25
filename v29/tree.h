static U drawing47[128];
#include "motion28.h"
static unsigned vi,visibleSheet30[128];
static void hierarchy(U view,unsigned depth){
 if(!view||vi>=128||depth>12)return;
 char *name=((char*(*)(U))0x7ff802a31a9d)(view);
 if(!strcmp(name,"Endo.HatchAccountBrowserHost"))browser14(view);
 trace->dims[vi]=((Rect(*)(U,U))0x7ff802a28840)(view,sel9("frame"));trace->alpha[vi]=((double(*)(U,U))0x7ff802a28080)(view,sel9("alphaValue"));trace->hide[vi]=send9(view,"isHidden")&1;
 motion28(view,depth,name,vi);
 visibleSheet30[vi]=visible28[depth];
 drawing47[vi]=visibleSheet30[vi]&&strstr(name,"SwiftUI.CGDrawingView")?view:0;
 char *dst=trace->tree[vi++];
 memset(dst,0,128);memset(dst,' ',depth);memcpy(dst+depth,name,strnlen(name,110));
 U arr=send9(view,"subviews"),n=send9(arr,"count");
 for(U k=0;k<n&&vi<128;k++)hierarchy(((U(*)(U,U,U))0x7ff802a28080)(arr,sel9("objectAtIndex:"),k),depth+1);
}
