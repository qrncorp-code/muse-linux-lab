// The private VFS starts with no website records and permits no persistent writes.
// Answer only the initial enumeration before the first navigation.
static void empty_store(U block){
 U array=send9(((U(*)(const char*))0x7ff802a2ca26)("NSArray"),"array");
 ((void(*)(U,U))((U*)block)[2])(block,array);
 trace->enumerated++;
 ((void(*)(U))0x7ff802b43f2d)(block);
}
static U svc2(U a,U b,U c,U d,U e,U f){
 if(!__atomic_fetch_add(trace->services+2,1,__ATOMIC_RELAXED)&&d&&!trace->web[0]&&!trace->web[1]&&!trace->web[2]&&!trace->services[1]){
 U copy=((U(*)(U))0x7ff802b43c9c)(d);
 if(copy){((void(*)(U,U,Task10))0x7ff802cd9cf0)(0x7ff8437ba780,copy,empty_store);return 0;}
 }
 return service[2](a,b,c,d,e,f);
}
