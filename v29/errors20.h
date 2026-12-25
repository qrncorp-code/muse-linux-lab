// Log Swift error type and timing only. Never inspect associated values.
static String19 error20(U type,U witness,U value,U take){
 static _Thread_local int busy;
 if(!busy){
 busy=1;
 unsigned slot=__atomic_fetch_add(&trace->nerrors20,1,__ATOMIC_RELAXED);
 if(slot<512){
 String19 t=((String19(*)(U,int))0x7ff816acf6a0)(type,1);
 if(t.a&&t.b)memcpy(trace->types20[slot],(const void*)t.a,t.b<119?t.b:119);
 trace->errframes20[slot]=trace->frames;
 }
 busy=0;
 }
 return ((String19(*)(U,U,U,U))0x7ff816ad0fd0)(type,witness,value,take);
}
