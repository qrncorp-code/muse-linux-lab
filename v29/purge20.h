// Volatile scratch allocations remain resident unless explicitly emptied.
static _Atomic unsigned volatile20[sizeof pages/4096];
static int control20(greg_t*r){
 if(r[REG_RAX]!=0x100000b||r[REG_RDI])return 0;
 U at=(U)r[REG_RSI]-(U)pages,op=r[REG_RDX];unsigned *state=(void*)r[REG_R10];
 r[REG_RAX]=4;
 if(at>=cursor||(at&4095)||op>1||!state)return 1;
 _Atomic unsigned*slot=volatile20+at/4096;
 unsigned old=*slot;
 if(!old||old>>2>cursor-at)return 1;
 if(!op){
 unsigned next=*state&3;
 if(next==3)return 1;
 if(next==2)memset(pages+at,0,old>>2);
 *slot=(old&~3u)|next;
 }
 *state=old&3;r[REG_RAX]=0;trace->controls20++;return 1;
}
