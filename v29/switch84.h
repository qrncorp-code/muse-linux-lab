// Mach thread_switch is advisory. Linux selects the runnable peer.
// Use the runtime's private timed wait without changing any thread's priority.
static int switch84(greg_t *r){
 unsigned op=(unsigned)r[REG_RAX];
 if(op<0x100003b||op>0x100003d)return 0;
 unsigned mode=op==0x100003d?(unsigned)r[REG_RSI]:0;
 unsigned duration=(unsigned)r[REG_RDX];
 __atomic_fetch_add(&trace->switches84[mode<=5?mode:6],1,__ATOMIC_RELAXED);
 if(mode>5){r[REG_RAX]=4;return 1;} // KERN_INVALID_ARGUMENT
 // WAIT uses milliseconds, dispatch contention uses microseconds.
 // DEPRESS is a scheduling hint, not a compulsory sleep.
 U ns=1000;
 if((mode==2||mode==5)&&duration)ns=(U)duration*1000000;
 if(mode==3&&duration)ns=(U)duration*1000;
 if((mode==1||mode==4)&&duration)ns=1000000;
 static int idle;
 int saved=errno;
 wait_inner11(&idle,0,ns);
 errno=saved;
 r[REG_RAX]=0;
 return 1;
}
static int switch_test84(void){
 typedef int (*SwitchFn)(unsigned,unsigned,unsigned);
 SwitchFn call=(SwitchFn)0x7ff802e4abb0;
 for(unsigned mode=0;mode<=5;mode++){
  if(call(0,mode,0)!=0||call(0x103,mode,1)!=0)return 81;
 }
 if(call(0,99,1)!=4)return 82;
 U start=mono();
 if(call(0,2,5)||mono()-start<4500000)return 83;
 start=mono();
 if(call(0,3,500)||mono()-start<450000)return 84;
 if(call(0,1,3))return 85;
 if(((int(*)(void))0x7ff802e4aba4)()!=0)return 86;
 if(((int(*)(int))0x7ff802e4ab98)(0)!=0)return 87;
 for(int i=0;i<7;i++)if(!trace->switches84[i])return 88;
 return 0;
}
