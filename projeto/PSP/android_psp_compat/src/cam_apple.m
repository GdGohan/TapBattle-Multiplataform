/* cam_apple.m - camera no iOS e no macOS (AVFoundation). Precisa de NSCameraUsageDescription no Info.plist do app. */
#import <AVFoundation/AVFoundation.h>
#import <TargetConditionals.h>
#include "tcb_camera.h"

@interface TcbCam : NSObject <AVCaptureVideoDataOutputSampleBufferDelegate>
@end
static AVCaptureSession *g_s; static TcbCam *g_d; static dispatch_queue_t g_q; static bool g_front;

@implementation TcbCam
- (void)captureOutput:(AVCaptureOutput *)o didOutputSampleBuffer:(CMSampleBufferRef)sb fromConnection:(AVCaptureConnection *)c {
  CVImageBufferRef ib = CMSampleBufferGetImageBuffer(sb); if (!ib) return;
  CVPixelBufferLockBaseAddress(ib, kCVPixelBufferLock_ReadOnly);
  tcb_cam_push(CAM_FMT_BGRA, (const uint8_t *)CVPixelBufferGetBaseAddress(ib), (int)CVPixelBufferGetBytesPerRow(ib), NULL, 0,
               (int)CVPixelBufferGetWidth(ib), (int)CVPixelBufferGetHeight(ib), 0, g_front);
  CVPixelBufferUnlockBaseAddress(ib, kCVPixelBufferLock_ReadOnly);
}
@end

#if TARGET_OS_IPHONE
static AVCaptureDevice *side(bool front) {
  AVCaptureDevicePosition p = front ? AVCaptureDevicePositionFront : AVCaptureDevicePositionBack;
  if ([AVCaptureDevice respondsToSelector:@selector(defaultDeviceWithDeviceType:mediaType:position:)])
    return [AVCaptureDevice defaultDeviceWithDeviceType:AVCaptureDeviceTypeBuiltInWideAngleCamera mediaType:AVMediaTypeVideo position:p];
  for (AVCaptureDevice *d in [AVCaptureDevice devicesWithMediaType:AVMediaTypeVideo]) if (d.position == p) return d;      /* iOS 9 ou antes */
  return nil;
}
#endif
static AVCaptureDevice *pick(bool front) {
#if TARGET_OS_IPHONE
  AVCaptureDevice *d = side(front);
  if (d) return d;
#endif
  return [AVCaptureDevice defaultDeviceWithMediaType:AVMediaTypeVideo];
}
static bool c_open(bool front) {
  AVCaptureDevice *dev = pick(front); if (!dev) return false;
#if TARGET_OS_IPHONE
  if (![[NSBundle mainBundle] objectForInfoDictionaryKey:@"NSCameraUsageDescription"]) return false;      /* sem a descricao o sistema derruba o app */
#endif
  AVCaptureDeviceInput *in = [AVCaptureDeviceInput deviceInputWithDevice:dev error:nil]; if (!in) return false;
  g_front = front; g_s = [[AVCaptureSession alloc] init]; g_d = [[TcbCam alloc] init];
  if ([g_s canSetSessionPreset:AVCaptureSessionPreset640x480]) g_s.sessionPreset = AVCaptureSessionPreset640x480;
  AVCaptureVideoDataOutput *out = [[AVCaptureVideoDataOutput alloc] init];
  out.videoSettings = @{ (id)kCVPixelBufferPixelFormatTypeKey : @(kCVPixelFormatType_32BGRA) };
  out.alwaysDiscardsLateVideoFrames = YES;
  if (!g_q) g_q = dispatch_queue_create("tcb.camera", DISPATCH_QUEUE_SERIAL);
  [out setSampleBufferDelegate:g_d queue:g_q];
  if (![g_s canAddInput:in] || ![g_s canAddOutput:out]) { g_s = nil; g_d = nil; return false; }
  [g_s addInput:in]; [g_s addOutput:out];
#if TARGET_OS_IPHONE
  { AVCaptureConnection *c = [out connectionWithMediaType:AVMediaTypeVideo];       /* o jogo so roda em paisagem */
    if (c.isVideoOrientationSupported) c.videoOrientation = AVCaptureVideoOrientationLandscapeRight; }
#endif
  AVCaptureSession *s = g_s; dispatch_async(g_q, ^{ [s startRunning]; });          /* bloqueia: fora da thread do jogo */
  return true;
}
static void c_close(void) { AVCaptureSession *s = g_s; if (s) dispatch_sync(g_q, ^{ [s stopRunning]; }); g_s = nil; g_d = nil; }
static int c_sides(void) {
#if TARGET_OS_IPHONE
  int r = 0;
  for (int f = 0; f < 2; f++)
    if (side(f)) r |= f ? 2 : 1;
  return r;
#else
  return 2;                                                   /* Mac: a camera olha para o usuario */
#endif
}
static const TcbCamDriver D = { "avfoundation", c_open, c_close, NULL, c_sides };
const TcbCamDriver *tcb_cam_driver(void) { return &D; }
