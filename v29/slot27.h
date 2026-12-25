#define LANES27 4
struct lane27 {
 _Atomic unsigned post22;
 unsigned psize22,plen22,code22,got22;
 char purl22[8192],fields22[24576],payload22[262144],reply22[1048576],mime22[256];
};
static struct lane27 *acquire27(struct lane27 *lanes){
 for(unsigned i=0;i<LANES27;i++){
  unsigned state=0;
  if(atomic_compare_exchange_strong(&lanes[i].post22,&state,3))return lanes+i;
 }
 return NULL;
}
