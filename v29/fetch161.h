// Bounded GET for public issuer certificates only. No redirects or credentials.
extern void *curl_easy_init(void);
extern int curl_easy_setopt(void*,int,...),curl_easy_getinfo(void*,int,...),curl_easy_perform(void*);
extern void curl_easy_cleanup(void*);
extern int dprintf(int,const char*,...);
@interface NSObject (FetchData161)
+ (id)data;
- (unsigned long)length;
- (void)appendBytes:(const void*)p length:(unsigned long)len;
- (id)initWithURL:(id)url statusCode:(long)status HTTPVersion:(id)v headerFields:(id)h;
@end
static unsigned long chunk161(void *bytes,unsigned long width,unsigned long n,void *ctx){
 if(!width||n>1048576/width||[(id)ctx length]+width*n>1048576)return 0;
 [(id)ctx appendBytes:bytes length:width*n];return width*n;
}
static id fetch161(id req,const char *url,id *resp,id *err){
 void *c=curl_easy_init();
 if(!c)return 0;
 id body=[objc_getClass("NSMutableData") data];long status=0;
 int rc=curl_easy_setopt(c,10002,url)||curl_easy_setopt(c,20011,chunk161)||
 curl_easy_setopt(c,10001,body)||curl_easy_setopt(c,99,1L)||
 curl_easy_setopt(c,13,6L)||curl_easy_setopt(c,78,4L)||curl_easy_setopt(c,10004,"");
 if(!rc)rc=curl_easy_perform(c);
 if(!rc)rc=curl_easy_getinfo(c,0x200002,&status);
 curl_easy_cleanup(c);
 dprintf(2,"issuer curl=%d http=%ld bytes=%lu\n",rc,status,[body length]);
 if(rc||status!=200||![body length]){
  *err=[objc_getClass("NSError") errorWithDomain:@"NSURLErrorDomain" code:rc==28?-1001:-1011 userInfo:0];return 0;
 }
 *resp=[[[objc_getClass("NSHTTPURLResponse") alloc] initWithURL:[req URL] statusCode:status HTTPVersion:@"HTTP/1.1" headerFields:0] autorelease];
 return body;
}
