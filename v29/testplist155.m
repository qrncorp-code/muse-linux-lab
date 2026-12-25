typedef signed char BOOL;
@interface NSObject
- (BOOL)isEqual:(id)other;
@end
@interface NSAutoreleasePool:NSObject
+ (id)new;
- (void)drain;
@end
@interface NSURL:NSObject
+ (id)fileURLWithPath:(id)path;
@end
@interface NSDictionary:NSObject
+ (id)dictionaryWithObject:(id)value forKey:(id)key;
+ (id)dictionaryWithContentsOfURL:(id)url;
- (BOOL)writeToURL:(id)url error:(id *)error;
@end
@interface NSArray:NSObject
+ (id)arrayWithObject:(id)value;
+ (id)arrayWithContentsOfURL:(id)url;
- (BOOL)writeToURL:(id)url error:(id *)error;
@end
extern int puts(const char *);
int main(void){
 NSAutoreleasePool *pool=[NSAutoreleasePool new];
 NSURL *url=[NSURL fileURLWithPath:@"/tmp/test-plist155.plist"];
 NSDictionary *dict=[NSDictionary dictionaryWithObject:@"Русский • English" forKey:@"k"];
 id error=0;
 if(![dict writeToURL:url error:&error]||error)return 1;
 if(![dict isEqual:[NSDictionary dictionaryWithContentsOfURL:url]])return 2;
 NSArray *list=[NSArray arrayWithObject:dict];
 if(![list writeToURL:url error:&error]||error)return 3;
 if(![list isEqual:[NSArray arrayWithContentsOfURL:url]])return 4;
 if([dict writeToURL:[NSURL fileURLWithPath:@"/tmp/test-plist155.plist/child"] error:&error]||!error)return 5;
 puts("Foundation plist Unicode dictionary, nested array, readback and write error OK");
 [pool drain];return 0;
}
