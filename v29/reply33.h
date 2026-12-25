// The guest can switch between cooperative workers on a host thread.
static _Thread_local unsigned reply33[33];
static unsigned special33(unsigned worker){
 if(worker>=33)return 0;
 unsigned p=reply33[worker];
 if(p&&ports[(p>>8)-1]==p)return p;
 unsigned i=ordinary114(&p);
 if(i>=PORTS20)return 0;
 __atomic_store_n(&ports[i],p,__ATOMIC_RELEASE);
 return reply33[worker]=p;
}
