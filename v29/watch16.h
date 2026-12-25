// Observe calls without inspecting network traffic or account values.
static int pathstatus16(U p){
 int value=((int(*)(U))0x7ff80c18d460)(p);
 __atomic_fetch_add(&trace->paths16,1,__ATOMIC_RELAXED);trace->status16=value;
 return value;
}
static void handler16(U monitor,U block){
 if(block)trace->handlers16++;
 ((void(*)(U,U))0x7ff80c0d1cf0)(monitor,block);
}
static void cancel16(U monitor){
 trace->cancel16++;
 ((void(*)(U))0x7ff80c0d2ef0)(monitor);
}
