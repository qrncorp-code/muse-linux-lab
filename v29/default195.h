// Adapt only the callback for the first default monitor created during startup.
static _Atomic U first195;
static U create195(void){
 U m=((U(*)(void))0x7ff80c0d0d60)(),empty=0;
 if(m&&reach194&&reach194->ok==1)atomic_compare_exchange_strong(&first195,&empty,m);
 return m;
}
struct Callback195 { U isa,flags,invoke,desc,original; };
static void retain195(struct Callback195 *dst,const struct Callback195 *src){
 dst->original=((U(*)(U))0x7ff802b43c9c)(src->original);
}
static void dispose195(struct Callback195 *b){
 if(b->original)((void(*)(U))0x7ff802b43f2d)(b->original);
}
static void call195(struct Callback195 *b,U path){
 U old=observed194;
 observed194=path;
 if(b->original)((void(*)(U,U))((U*)b->original)[2])(b->original,path);
 observed194=old;
}
static void handler195(U m,U block){
 U exact=m;
 if(!m||!block||!atomic_compare_exchange_strong(&first195,&exact,1)){handler16(m,block);return;}
 static const U desc[]={0,sizeof(struct Callback195),(U)retain195,(U)dispose195};
 struct Callback195 b={0x7ff8437b77a0,1UL<<25,(U)call195,(U)desc,block};
 handler16(m,(U)&b);
}
static void cancel195(U m){
 U exact=m;
 if(m)atomic_compare_exchange_strong(&first195,&exact,1);
 cancel16(m);
}
