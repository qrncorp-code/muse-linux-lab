static void main10(U job,Task10 original){
 trace->mainjobs++;if(trace->net10==2)trace->postmain++;
 original(job);
}
// The original runtime now owns scheduling. Hooks count submissions only.
static void global10(U job,Task10 original){
 __atomic_fetch_add(&trace->globaljobs,1,__ATOMIC_RELAXED);
 if(trace->net10==2)__atomic_fetch_add(&trace->postglobal,1,__ATOMIC_RELAXED);
 original(job);
}
static void delay11(U ns,U job,void(*original)(U,U)){
 trace->sleep11++;
 original(ns,job);
}
static void deadline11(U sec,U ns,U ts,U tn,U clock,U job,void(*original)(U,U,U,U,U,U)){
 trace->dead11++;trace->clock11=clock;trace->sec11=sec;trace->now11=mono();
 original(sec,ns,ts,tn,clock,job);
}
static void jobs10(void){
 U *d=(U*)0x7ffe4431c848;
 if(!d[0])d[0]=(U)delay11;
 if(!d[1])d[1]=(U)deadline11;
 U *g=(U*)0x7ffe4431c840,*m=(U*)0x7ffe4431c870;
 if(!*g)*g=(U)global10;
 if(!*m)*m=(U)main10;
 trace->mainhook13=*m==(U)main10;
}
static void globalcheck(U bit){__atomic_fetch_or(&trace->qos,1u<<bit,__ATOMIC_RELAXED);}
static void test10(void){
 unsigned priorities[]={9,17,21,25,33};
 for(int i=0;i<5;i++){
 U q=((U(*)(U,U))0x7ff802ce1f6c)(priorities[i],0);
 if(q)((void(*)(U,U,Task10))0x7ff802cd9cf0)(q,i,globalcheck);
 }
}
