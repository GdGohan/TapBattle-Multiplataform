/* http_apple.m - download no macOS e no iOS (NSURLSession). Ver tcb_http.c. */
#import <Foundation/Foundation.h>
#include <stdlib.h>
#include "tcb_http.h"
uint8_t *tcb_http_apple(const char *url, size_t *len) {
  @autoreleasepool {
    NSURL *u = [NSURL URLWithString:[NSString stringWithUTF8String:url]]; if (!u) return NULL;
    NSMutableURLRequest *rq = [NSMutableURLRequest requestWithURL:u cachePolicy:NSURLRequestReloadIgnoringLocalCacheData timeoutInterval:15];
    __block NSData *d = nil; dispatch_semaphore_t sem = dispatch_semaphore_create(0);
    [[[NSURLSession sharedSession] dataTaskWithRequest:rq completionHandler:^(NSData *data, NSURLResponse *r, NSError *e) {
      if (!e && [r isKindOfClass:[NSHTTPURLResponse class]] && ((NSHTTPURLResponse *)r).statusCode == 200) d = data;
      dispatch_semaphore_signal(sem);
    }] resume];
    dispatch_semaphore_wait(sem, DISPATCH_TIME_FOREVER);
    if (d.length == 0 || d.length > (64u << 20)) return NULL;
    uint8_t *p = (uint8_t *)malloc(d.length); if (p) { [d getBytes:p length:d.length]; *len = d.length; }
    return p;
  }
}
