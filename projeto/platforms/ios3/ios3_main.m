/* ios3_main.m - janela, toque e som do jogo no iOS 3.1 ou mais novo, sem SDL (que exige sistemas mais recentes).
 * So usa o que existia em 2009: sem ARC, sem blocos, sem storyboard. O desenho e o gles_es1.c. */
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <OpenGLES/EAGL.h>
#import <OpenGLES/ES1/gl.h>
#import <OpenGLES/ES1/glext.h>
#import <AudioToolbox/AudioToolbox.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game_boot.h"
#include "gles_es1.h"

/* memset_pattern16: o clang troca os loops de preenchimento do codigo traduzido
 * (j2c_inflate em GameData.c, PacExtractor/SprExtractor/IndexedImageHelper) por
 * chamadas a esta funcao do libsystem_platform. O libsystem_platform.tbd do SDK
 * 9.3 do theos nao a lista (o build.sh acrescenta o simbolo), e esta definicao
 * garante o link mesmo num SDK que nao tenha o .tbd certo. */
void memset_pattern16(void *b, const void *pattern16, size_t len) {
  unsigned char *p = (unsigned char *)b;
  size_t i = 0;
  for (; i + 16 <= len; i += 16) __builtin_memcpy(p + i, pattern16, 16);
  if (i < len) __builtin_memcpy(p + i, pattern16, len - i);
}

extern void tcb_finger(int phase, const void *id, float x, float y);
extern void Audio_render(short *out, int frames);
extern bool AndroidPSP_init(void), ExtraModes_pauseGame;
extern const void *g_gl_backend; extern const void *gles_backend_es1(void);

static EAGLContext *g_ctx; static GLuint g_fb, g_rb; static float g_scale = 1;
static void present(void) { glBindRenderbufferOES(GL_RENDERBUFFER_OES, g_rb); [g_ctx presentRenderbuffer:GL_RENDERBUFFER_OES]; }
/* Menu aberto: o jogo espera dentro do proprio quadro; aqui so a interface anda. */
static void pump(void) {
  static int in; if (in || !ExtraModes_pauseGame) return;
  in = 1;
  CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0, true);
  TCB_ui_frame(true); present();
  in = 0;
}

static void audio_cb(void *u, AudioQueueRef q, AudioQueueBufferRef b) {
  Audio_render((short *)b->mAudioData, (int)(b->mAudioDataBytesCapacity / 4));
  b->mAudioDataByteSize = b->mAudioDataBytesCapacity;
  AudioQueueEnqueueBuffer(q, b, 0, NULL);
}
static void audio_start(void) {
  AudioStreamBasicDescription d = { 44100, kAudioFormatLinearPCM, kLinearPCMFormatFlagIsSignedInteger | kLinearPCMFormatFlagIsPacked, 4, 1, 4, 2, 16, 0 };
  AudioQueueRef q; AudioQueueBufferRef b; int i;
  if (AudioQueueNewOutput(&d, audio_cb, NULL, NULL, NULL, 0, &q)) { fprintf(stderr, "[ios3] sem audio\n"); return; }
  for (i = 0; i < 4; i++) if (!AudioQueueAllocateBuffer(q, 1536 * 4, &b)) audio_cb(NULL, q, b);
  AudioQueueStart(q, NULL);
}

@interface TCBView : UIView
@end
@implementation TCBView
+ (Class)layerClass { return [CAEAGLLayer class]; }
- (void)send:(NSSet *)set phase:(int)phase {
  NSEnumerator *e = [set objectEnumerator]; UITouch *t; float x, y;
  while ((t = [e nextObject])) {
    CGPoint p = [t locationInView:self];
    gles_es1_unproject(p.x * g_scale, p.y * g_scale, &x, &y);
    tcb_finger(phase, t, x, y);
  }
}
- (void)touchesBegan:(NSSet *)s withEvent:(UIEvent *)e { [self send:s phase:0]; }
- (void)touchesMoved:(NSSet *)s withEvent:(UIEvent *)e { [self send:s phase:2]; }
- (void)touchesEnded:(NSSet *)s withEvent:(UIEvent *)e { [self send:s phase:1]; }
- (void)touchesCancelled:(NSSet *)s withEvent:(UIEvent *)e { [self send:s phase:1]; }
@end

@interface TCBApp : NSObject <UIApplicationDelegate>
@end
@implementation TCBApp
- (void)tick:(NSTimer *)timer {
  static int state, in;                              /* 0: falta carregar; 1: jogando; 2: sem os dados */
  if (in || state == 2) return;
  in = 1;
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  if (state == 0) {
    static char docs[600], probe[700]; const char *root = docs; FILE *f;
    snprintf(docs, sizeof docs, "%s/Documents", [NSHomeDirectory() UTF8String]);
    snprintf(probe, sizeof probe, "%s/log.txt", docs); setenv("TCB_LOGFILE", probe, 1);
    snprintf(probe, sizeof probe, "%s/assets/gamedata.pac", docs);
    if (!(f = fopen(probe, "rb"))) {                 /* dados embutidos no .app */
      static char res[600]; snprintf(res, sizeof res, "%s", [[[NSBundle mainBundle] resourcePath] UTF8String]);
      snprintf(probe, sizeof probe, "%s/assets/gamedata.pac", res); f = fopen(probe, "rb"); root = res;
    }
    if (f) fclose(f);
    fprintf(stderr, "[ios3] dados: %s\n", f ? root : "ausentes");
    if (f && AndroidPSP_init() && TCB_boot(root)) { ap_sleep_hook = pump; audio_start(); state = 1; }
    else {
      state = 2;
      [[[UIAlertView alloc] initWithTitle:@"Tap Battle" message:@"Copie a pasta assets e o font.ttf para a pasta Documents do app." delegate:nil
                        cancelButtonTitle:@"OK" otherButtonTitles:nil] show];
    }
  } else { TCB_frame(true); present(); }
  [pool release];
  in = 0;
}
- (void)applicationDidFinishLaunching:(UIApplication *)app {
  CGRect r = [[UIScreen mainScreen] bounds]; GLint w = 0, h = 0;
  [app setStatusBarHidden:YES]; [app setIdleTimerDisabled:YES];
  UIWindow *win = [[UIWindow alloc] initWithFrame:r];
  TCBView *v = [[TCBView alloc] initWithFrame:r];
  [v setMultipleTouchEnabled:YES]; [[v layer] setOpaque:YES];
  [win addSubview:v]; [win makeKeyAndVisible];
  g_ctx = [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES1];
  [EAGLContext setCurrentContext:g_ctx];
  glGenFramebuffersOES(1, &g_fb); glBindFramebufferOES(GL_FRAMEBUFFER_OES, g_fb);
  glGenRenderbuffersOES(1, &g_rb); glBindRenderbufferOES(GL_RENDERBUFFER_OES, g_rb);
  [g_ctx renderbufferStorage:GL_RENDERBUFFER_OES fromDrawable:(CAEAGLLayer *)[v layer]];
  glFramebufferRenderbufferOES(GL_FRAMEBUFFER_OES, GL_COLOR_ATTACHMENT0_OES, GL_RENDERBUFFER_OES, g_rb);
  glGetRenderbufferParameterivOES(GL_RENDERBUFFER_OES, GL_RENDERBUFFER_WIDTH_OES, &w);
  glGetRenderbufferParameterivOES(GL_RENDERBUFFER_OES, GL_RENDERBUFFER_HEIGHT_OES, &h);
  fprintf(stderr, "[ios3] tela %dx%d\n", w, h);
  g_scale = w / r.size.width;
  gles_es1_screen(w, h, h > w);                      /* a tela fica em pe; o jogo se desenha deitado */
  g_gl_backend = gles_backend_es1();
  [NSTimer scheduledTimerWithTimeInterval:1.0 / 60 target:self selector:@selector(tick:) userInfo:nil repeats:YES];
}
@end

int main(int argc, char **argv) {
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  int r = UIApplicationMain(argc, argv, nil, @"TCBApp");
  [pool release];
  return r;
}
