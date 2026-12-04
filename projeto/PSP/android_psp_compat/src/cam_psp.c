/* cam_psp.c - Go!Cam (camera USB) no PSP: quadros MJPEG 320x240 lidos sem bloquear e decodificados pelo sceJpeg (Media Engine). */
#ifdef __PSP__
#include <pspkernel.h>
#include <psputility_usbmodules.h>
#include <psputility_avmodules.h>
#include <pspusb.h>
#include <pspusbacc.h>
#include <pspusbcam.h>
#include <pspjpeg.h>
#include <malloc.h>
#include <string.h>
#include "tcb_camera.h"

#define CW 320
#define CH 240
#define JPG_MAX 20480
#define WORK (68 * 1024)
static uint8_t *g_jpg, *g_work; static uint32_t *g_rgba;
static bool g_usb, g_video, g_jpeg, g_reading, g_mods, g_front;

static void c_close(void) {
  if (g_video) { if (g_reading) sceUsbCamWaitReadVideoFrameEnd(); sceUsbCamStopVideo(); }
  g_video = g_reading = false;
  if (g_jpeg) { sceJpegDeleteMJpeg(); sceJpegFinishMJpeg(); g_jpeg = false; }
  if (g_usb) { sceUsbDeactivate(PSP_USBCAM_PID); sceUsbStop(PSP_USBCAM_DRIVERNAME, 0, 0); sceUsbStop(PSP_USBACC_DRIVERNAME, 0, 0); sceUsbStop(PSP_USBBUS_DRIVERNAME, 0, 0); g_usb = false; }
  free(g_jpg); free(g_work); free(g_rgba); g_jpg = g_work = NULL; g_rgba = NULL;
}
static bool c_open(bool front) {
  g_front = front;
  if (!g_mods) {                                                /* ficam carregados: cada um so uma vez */
    sceUtilityLoadAvModule(PSP_AV_MODULE_AVCODEC);              /* ja carregado pelo video: o erro e ignorado */
    if (sceUtilityLoadUsbModule(PSP_USB_MODULE_ACC) < 0 || sceUtilityLoadUsbModule(PSP_USB_MODULE_CAM) < 0) return false;
    g_mods = true;
  }
  g_jpg = (uint8_t *)memalign(64, JPG_MAX); g_work = (uint8_t *)memalign(64, WORK); g_rgba = (uint32_t *)memalign(64, CW * CH * 4);
  if (!g_jpg || !g_work || !g_rgba) { c_close(); return false; }
  g_usb = true;
  if (sceUsbStart(PSP_USBBUS_DRIVERNAME, 0, 0) < 0 || sceUsbStart(PSP_USBACC_DRIVERNAME, 0, 0) < 0 || sceUsbStart(PSP_USBCAM_DRIVERNAME, 0, 0) < 0 ||
      sceUsbActivate(PSP_USBCAM_PID) < 0) { c_close(); return false; }
  return true;                                                  /* a camera pode ser encaixada depois: ver c_poll */
}
static void start_video(void) {
  PspUsbCamSetupVideoParam p; memset(&p, 0, sizeof p);
  p.size = sizeof p; p.resolution = PSP_USBCAM_RESOLUTION_320_240; p.framerate = PSP_USBCAM_FRAMERATE_15_FPS; p.wb = PSP_USBCAM_WB_AUTO;
  p.saturation = 125; p.brightness = 128; p.contrast = 64; p.sharpness = 0; p.effectmode = PSP_USBCAM_EFFECTMODE_NORMAL;
  p.framesize = JPG_MAX; p.evlevel = PSP_USBCAM_EVLEVEL_0_0;
  if (sceUsbCamSetupVideo(&p, g_work, WORK) < 0) return;
  sceUsbCamAutoImageReverseSW(1);                               /* lente girada para o jogador: o driver corrige a imagem */
  if (sceUsbCamStartVideo() < 0) return;
  g_video = true;
  if (sceJpegInitMJpeg() >= 0) { g_jpeg = sceJpegCreateMJpeg(CW, CH) >= 0; if (!g_jpeg) sceJpegFinishMJpeg(); }
}
static void c_poll(void) {
  if (!g_video) { if ((sceUsbGetState() & 0xF) == PSP_USB_CONNECTION_ESTABLISHED) start_video(); return; }
  if (!g_jpeg) return;
  if (g_reading) {
    int n = sceUsbCamPollReadVideoFrameEnd();
    if (n == 0) return;
    g_reading = false;
    if (n > 0) {
      sceKernelDcacheWritebackInvalidateAll();                  /* o sceJpeg le e escreve direto na RAM */
      if (sceJpegDecodeMJpeg(g_jpg, (SceSize)n, (u8 *)g_rgba, 0) >= 0)
        tcb_cam_push(CAM_FMT_RGBA, (const uint8_t *)g_rgba, CW * 4, NULL, 0, CW, CH, 0, g_front);
    }
  }
  g_reading = sceUsbCamReadVideoFrame(g_jpg, JPG_MAX) >= 0;
}
static const TcbCamDriver D = { "gocam", c_open, c_close, c_poll };
const TcbCamDriver *tcb_cam_driver(void) { return &D; }
#endif
