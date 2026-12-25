// Diagnostic for disposable trust160 only. Keep public fixture diagnostics local.
typedef unsigned long U;
extern int open(const char *,int,...),atexit(void (*)(void)),dprintf(int,const char *,...);
extern void NSSetUncaughtExceptionHandler(void (*)(id));
@interface NSString
-(const char*)UTF8String;
@end
@interface NSException
-(NSString*)name;
-(NSString*)reason;
@end
static int tracefd;
static void report(id e){
 dprintf(tracefd,"uncaught %.70s %.160s\n",[[e name] UTF8String],[[e reason] UTF8String]);
}
static void finish(void){dprintf(tracefd,"exit\n");}
__attribute__((constructor)) static void setup(void){
 tracefd=open("/tmp/exception160",0x209,0600);
 dprintf(tracefd,"start\n");
 NSSetUncaughtExceptionHandler(report);
 atexit(finish);
}
