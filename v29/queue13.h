static void count13(int i,U q){
 if(q==0x7ff8437ba780)__atomic_fetch_add(trace->main13+i,1,__ATOMIC_RELAXED);
}
static void async13(U q,U block){count13(0,q);((void(*)(U,U))0x7ff802cd9e6e)(q,block);}
static void function13(U q,U ctx,U fn){count13(1,q);((void(*)(U,U,U))0x7ff802cd9cf0)(q,ctx,fn);}
static void swift13(U q,U job,U a,U b,U c,U d){count13(2,q);__atomic_fetch_add(&trace->submitted13,1,__ATOMIC_RELAXED);((void(*)(U,U,U,U,U,U))0x7ff802cdf89c)(q,job,a,b,c,d);}
