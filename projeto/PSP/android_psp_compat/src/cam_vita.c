/* cam_vita.c - cameras do PS Vita (sceCamera), 480x272 ABGR. A leitura espera o proximo quadro: roda em thread propria. */
#ifdef __vita__
#include <psp2/camera.h>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/threadmgr.h>
#include <pthread.h>
#include <string.h>
#include "tcb_camera.h"

#define CW 480
#define CH 272
static SceUID g_blk = -1; static void *g_px; static int g_dev; static pthread_t g_th; static volatile bool g_stop;

static void *run(void *a) {
  (void)a; uint64_t last = 0;
  while (!g_stop) {
    SceCameraRead r; memset(&r, 0, sizeof r); r.size = sizeof r;
    if (sceCameraRead(g_dev, &r) < 0 || r.frame == last) { sceKernelDelayThread(8000); continue; }
    last = r.frame;
    tcb_cam_push(CAM_FMT_RGBA, (const uint8_t *)g_px, CW * 4, NULL, 0, CW, CH, 0, g_dev == SCE_CAMERA_DEVICE_FRONT);
  }
  return NULL;
}
static void mem_free(void) { if (g_blk >= 0) sceKernelFreeMemBlock(g_blk); g_blk = -1; g_px = NULL; }
static bool c_open(bool front) {
  SceCameraInfo in; memset(&in, 0, sizeof in); g_dev = front ? SCE_CAMERA_DEVICE_FRONT : SCE_CAMERA_DEVICE_BACK;
  g_blk = sceKernelAllocMemBlock("tcb_camera", SCE_KERNEL_MEMBLOCK_TYPE_USER_CDRAM_RW, 768 * 1024, NULL);       /* CDRAM: multiplos de 256 KB */
  if (g_blk < 0 || sceKernelGetMemBlockBase(g_blk, &g_px) < 0) { mem_free(); return false; }
  in.size = sizeof in; in.format = SCE_CAMERA_FORMAT_ABGR; in.resolution = SCE_CAMERA_RESOLUTION_480_272; in.framerate = SCE_CAMERA_FRAMERATE_30_FPS;
  in.sizeIBase = CW * CH * 4; in.pIBase = g_px;
  if (sceCameraOpen(g_dev, &in) < 0) { mem_free(); return false; }
  g_stop = false;
  if (sceCameraStart(g_dev) < 0) { sceCameraClose(g_dev); mem_free(); return false; }
  if (pthread_create(&g_th, NULL, run, NULL) != 0) { sceCameraStop(g_dev); sceCameraClose(g_dev); mem_free(); return false; }
  return true;
}
static void c_close(void) { g_stop = true; pthread_join(g_th, NULL); sceCameraStop(g_dev); sceCameraClose(g_dev); mem_free(); }
static const TcbCamDriver D = { "vita", c_open, c_close, NULL };
const TcbCamDriver *tcb_cam_driver(void) { return &D; }
#endif
