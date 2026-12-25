// Darwin libdyld TLV terminator list has its own pthread key.
// One key per process, a different list for every Darwin thread.
static void cleanup197(void *head){
 if(head)((void(*)(U,void*))0x7ff802a7ed00)(0x7ff8437b3ec8,head);
}
static unsigned order197;
static void record197(U n){order197=order197*10+n;}
static void init197(void){
 U *slot=(U*)0x7ff8437b3ec8;
 assert(*slot==0 || *slot==~0UL);
 assert(!((int(*)(U*,void(*)(void*)))0x7ff802e8a0e4)(slot,cleanup197));
 assert(*slot>3 && *slot<2048);
}
static void test197(void){
 U *slot=(U*)0x7ff8437b3ec8;
 U (*get)(U)=(void*)0x7ff802e8a899;
 assert(!get(*slot));
 for(U i=1;i<=9;i++)((void(*)(void(*)(U),U))0x7ff802a683be)(record197,i);
 assert(get(*slot));
 ((void(*)(void))0x7ff802a6846a)();
 assert(order197==987654321 && !get(*slot));
}
