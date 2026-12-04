/* ios_old.m - so no build de 32 bits: o compilador traduz @available para estas funcoes, que os Xcode novos nao trazem mais para armv7. */
#import <UIKit/UIKit.h>
#include <stdint.h>
static int32_t at_least(uint32_t a, uint32_t b, uint32_t c) {
  static uint32_t v;
  if (!v) { NSArray *p = [[[UIDevice currentDevice] systemVersion] componentsSeparatedByString:@"."];
            for (NSUInteger i = 0; i < 3; i++) v = v << 8 | (i < p.count ? (uint32_t)[p[i] intValue] & 255 : 0); }
  return v >= (a << 16 | b << 8 | c);
}
__attribute__((weak)) int32_t __isOSVersionAtLeast(int32_t a, int32_t b, int32_t c) { return at_least(a, b, c); }
__attribute__((weak)) int32_t __isPlatformVersionAtLeast(uint32_t plat, uint32_t a, uint32_t b, uint32_t c) { (void)plat; return at_least(a, b, c); }
