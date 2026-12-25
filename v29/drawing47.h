// Draw visible SwiftUI drawing views in their own local coordinates.
static void draw47(U gc,U root){
 U ctx=class19("NSGraphicsContext");
 Imp call=(Imp)0x7ff802a28080;
 U ng=call(ctx,sel9("graphicsContextWithCGContext:flipped:"),gc,1,0,0);
 if(!ng)return;
 send9(ctx,"saveGraphicsState");
 call(ctx,sel9("setCurrentContext:"),ng,0,0,0);
 for(unsigned i=0;i<vi;i++){
  U v=drawing47[i];
  if(!v)continue;
  Rect bounds=((Rect(*)(U,U))0x7ff802a28840)(v,sel9("bounds"));
  if(!(bounds.w>0&&bounds.h>0&&bounds.w<=2048&&bounds.h<=1536))continue;
  XY10 p=((XY10(*)(U,U,XY10,U))0x7ff802a28080)(v,sel9("convertPoint:toView:"),(XY10){0,0},root);
  send9(ctx,"saveGraphicsState");
  ((void(*)(U,double,double))0x7ff8097b097c)(gc,p.x,p.y);
  U layer=send9(v,"layer");
  if(layer)call(layer,sel9("drawInContext:"),gc,0,0,0);
  send9(ctx,"restoreGraphicsState");
 }
 send9(ctx,"restoreGraphicsState");
}
