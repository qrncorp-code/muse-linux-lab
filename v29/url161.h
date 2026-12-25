// Test-only read-only components. Preserve the full original URL when used
// for network requests. Unsupported mutations must raise, never lose fields.
@interface NSObject { Class isa; }
+ (id)alloc;
- (id)init;
- (id)autorelease;
- (id)retain;
- (void)release;
- (void)dealloc;
@end
@interface URL161:NSObject
- (id)absoluteURL;
- (id)absoluteString;
- (id)relativeString;
- (id)baseURL;
- (id)scheme;
- (id)host;
- (id)port;
- (id)path;
- (id)query;
- (id)fragment;
- (id)user;
@end
static char partsKey;
@interface Parts161:NSObject
@end
@implementation Parts161
- (id)initWithURL:(URL161*)url {
 if((self=[super init]))objc_setAssociatedObject(self,&partsKey,url,01401);
 return self;
}
- (URL161*)source {return objc_getAssociatedObject(self,&partsKey); }
- (id)URL {return [self source];}
- (id)string {return [[self source] relativeString];}
- (id)scheme {return [[self source] scheme];}
- (id)host {return [[self source] host];}
- (id)path {return [[self source] path];}
- (id)port {return [[self source] port];}
- (id)query {return [[self source] query];}
- (id)fragment {return [[self source] fragment];}
- (id)user {return [[self source] user];}
@end
static id fromURL(id cls,SEL sel,URL161 *url,signed char resolve){
 if(!url||(!resolve&&[url baseURL]))return 0;
 return [[[Parts161 alloc] initWithURL:resolve?[url absoluteURL]:url] autorelease];
}
__attribute__((constructor)) static void components161(void){
 Class meta=object_getClass((id)objc_getClass("NSURLComponents"));
 SEL s=sel_registerName("componentsWithURL:resolvingAgainstBaseURL:");
 if(meta&&!class_getInstanceMethod(meta,s))class_addMethod(meta,s,(void*)fromURL,"@@:@c");
}
