// NSTextView mouseDown: runs a synchronous tracking loop. Our X11 input
// arrives between frames, so handle single clicks without entering that loop.
static int textClick32(U win,XY10 point,U type){
 static int tracking;
 if(type==2&&tracking){tracking=0;return 1;}
 if(type==6&&tracking)return 1;
 if(type!=1)return 0;
 tracking=0;
 U view=send9(win,"contentView");
 U hit=((U(*)(U,U,XY10))0x7ff802a28080)(view,sel9("hitTest:"),point);
 U tv=((U(*)(const char*))0x7ff802a2ca26)("NSTextView");
 U tf=((U(*)(const char*))0x7ff802a2ca26)("NSTextField");
 Imp call=(Imp)0x7ff802a28080;
 for(int n=0;hit&&n<24;n++,hit=send9(hit,"superview")){
  int editor=call(hit,sel9("isKindOfClass:"),tv,0,0,0)&1;
  if(!editor&&!(call(hit,sel9("isKindOfClass:"),tf,0,0,0)&1))continue;
  if(!(send9(hit,"isEditable")&1)&&!(send9(hit,"isSelectable")&1))return 0;
  tracking=1;
  if(send9(win,"firstResponder")!=hit&&(editor||!send9(hit,"currentEditor"))){
   call(win,sel9("makeFirstResponder:"),hit,0,0,0);
  }
  return 1;
 }
 return 0;
}
