// Auxiliary empty document has no script or resource body. Keep its navigation
// callbacks separate from the signed-in document and its script bridge.
struct blank35 {U view,nav;};
static void notify35(U ptr){
 struct blank35 *state=(void*)ptr;
 U view=state->view,nav=state->nav;
 const char *names[]={"webView:didStartProvisionalNavigation:","webView:didCommitNavigation:","webView:didFinishNavigation:"};
 for(unsigned i=0;i<3;i++){
  U delegate=send9(view,"navigationDelegate"),method=sel9(names[i]);
  if(delegate&&(((Imp)0x7ff802a28080)(delegate,sel9("respondsToSelector:"),method,0,0,0)&1))
   ((Imp)0x7ff802a28080)(delegate,method,view,nav,0,0);
 }
 send9(view,"release");
 state->view=0;
}
static U blank35(U view){
 aux36=view;
 static struct blank35 slots[8];
 for(int i=0;i<8;i++)if(!slots[i].view){
  U nav=((U(*)(U,U))0x7ff802a27dc3)(cl10("WKNavigation"),0);
  if(!nav)return 0;
  slots[i]=(struct blank35){send9(view,"retain"),nav};
  ((void(*)(U,U,Task10))0x7ff802cd9cf0)(0x7ff8437ba780,(U)&slots[i],notify35);
  return nav;
 }
 return 0;
}
