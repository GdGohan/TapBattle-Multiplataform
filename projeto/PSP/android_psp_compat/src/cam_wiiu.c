/* cam_wiiu.c - camera do GamePad do Wii U (640x480 NV12). So existe a frontal: as duas opcoes usam a mesma. */
#ifdef __WIIU__
#include <camera/camera.h>
#include <coreinit/cache.h>
#include <malloc.h>
#include <string.h>
#include "tcb_camera.h"

#define NS 2
static CAMHandle g_cam = -1; static void *g_work, *g_px[NS]; static volatile unsigned g_free; static bool g_front;   /* g_free: bit i = superficie i pronta para reenviar */

static void on_event(CAMEventData *e) {                        /* thread da camera */
  if (e->eventType != CAMERA_DECODE_DONE) return;
  for (int i = 0; i < NS; i++) if (g_px[i] == e->decode.surfaceBuffer) {
    if (!e->decode.failed) {
      const uint8_t *p = (const uint8_t *)g_px[i]; DCInvalidateRange(g_px[i], CAMERA_YUV_BUFFER_SIZE);
      tcb_cam_push(CAM_FMT_NV12, p, CAMERA_PITCH, p + CAMERA_Y_BUFFER_SIZE, CAMERA_PITCH, CAMERA_WIDTH, CAMERA_HEIGHT, 0, g_front);
    }
    __atomic_or_fetch(&g_free, 1u << i, __ATOMIC_ACQ_REL);
  }
}
static void c_close(void) {
  if (g_cam >= 0) { CAMClose(g_cam); CAMExit(g_cam); }
  g_cam = -1; g_free = 0; free(g_work); g_work = NULL;
  for (int i = 0; i < NS; i++) { free(g_px[i]); g_px[i] = NULL; }
}
static bool c_open(bool front) {
  CAMSetupInfo s; CAMError err = 0; memset(&s, 0, sizeof s); g_front = front;
  s.streamInfo.type = CAMERA_STREAM_TYPE_1; s.streamInfo.width = CAMERA_WIDTH; s.streamInfo.height = CAMERA_HEIGHT;
  int need = CAMGetMemReq(&s.streamInfo); if (need <= 0) return false;
  g_work = memalign(256, (size_t)need); if (!g_work) return false;
  for (int i = 0; i < NS; i++) if (!(g_px[i] = memalign(CAMERA_YUV_BUFFER_ALIGNMENT, CAMERA_YUV_BUFFER_SIZE))) { c_close(); return false; }
  s.workMem.size = (uint32_t)need; s.workMem.pMem = g_work; s.eventHandler = on_event;
  s.mode.forceDrc = CAMERA_FORCE_DRC_OFF; s.mode.fps = CAMERA_FPS_30; s.threadAffinity = OS_THREAD_ATTRIB_AFFINITY_ANY;
  g_cam = CAMInit(0, &s, &err);
  if (g_cam < 0 || CAMOpen(g_cam) != CAMERA_ERROR_OK) { c_close(); return false; }
  g_free = (1u << NS) - 1;
  return true;
}
static void c_poll(void) {
  for (int i = 0; i < NS; i++) if (g_free & (1u << i)) {
    CAMSurface f; memset(&f, 0, sizeof f); f.surfaceSize = CAMERA_YUV_BUFFER_SIZE; f.surfaceBuffer = g_px[i];
    f.width = CAMERA_WIDTH; f.height = CAMERA_HEIGHT; f.pitch = CAMERA_PITCH; f.alignment = CAMERA_YUV_BUFFER_ALIGNMENT;
    __atomic_and_fetch(&g_free, ~(1u << i), __ATOMIC_ACQ_REL);
    if (CAMSubmitTargetSurface(g_cam, &f) != CAMERA_ERROR_OK) __atomic_or_fetch(&g_free, 1u << i, __ATOMIC_ACQ_REL);
  }
}
static int c_sides(void) { return 2; }                        /* a do GamePad olha para o jogador */
static const TcbCamDriver D = { "gamepad", c_open, c_close, c_poll, c_sides };
const TcbCamDriver *tcb_cam_driver(void) { return &D; }
#endif
