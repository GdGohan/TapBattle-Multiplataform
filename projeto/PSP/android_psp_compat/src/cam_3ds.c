/* cam_3ds.c - cameras do Nintendo 3DS (cam:u), 320x240 RGB565, sem bloquear. So inclui a libctru (nomes do jogo colidem com ela). */
#if defined(__3DS__) || defined(_3DS)
#include <3ds.h>
#include <stdlib.h>
#include <string.h>
#include "tcb_camera.h"

#define CW 320
#define CH 240
#define BYTES (CW * CH * 2)
static u8 *g_buf; static Handle g_rx, g_err; static u32 g_unit; static bool g_on, g_front;

static void receive(void) { if (R_FAILED(CAMU_SetReceiving(&g_rx, g_buf, PORT_CAM1, BYTES, (s16)g_unit))) g_rx = 0; }
static void c_close(void) {
  if (g_on) { CAMU_StopCapture(PORT_CAM1); bool busy = true; for (int i = 0; i < 100 && busy; i++) { if (R_FAILED(CAMU_IsBusy(&busy, PORT_CAM1))) break; if (busy) svcSleepThread(1000000LL); }
    CAMU_ClearBuffer(PORT_CAM1); CAMU_Activate(SELECT_NONE); }
  if (g_rx) svcCloseHandle(g_rx);
  if (g_err) svcCloseHandle(g_err);
  g_rx = g_err = 0;
  if (g_on) camExit();
  g_on = false; free(g_buf); g_buf = NULL;
}
static bool c_open(bool front) {
  u32 sel = front ? SELECT_IN1 : SELECT_OUT1; g_front = front;             /* as duas saem pela porta CAM1 */
  if (!(g_buf = (u8 *)malloc(BYTES))) return false;
  if (R_FAILED(camInit())) { free(g_buf); g_buf = NULL; return false; }
  g_on = true;
  if (R_FAILED(CAMU_SetSize(sel, SIZE_QVGA, CONTEXT_A)) || R_FAILED(CAMU_SetOutputFormat(sel, OUTPUT_RGB_565, CONTEXT_A)) ||
      R_FAILED(CAMU_SetFrameRate(sel, FRAME_RATE_30))) { c_close(); return false; }
  CAMU_SetNoiseFilter(sel, true); CAMU_SetAutoExposure(sel, true); CAMU_SetAutoWhiteBalance(sel, true); CAMU_SetTrimming(PORT_CAM1, false);
  if (R_FAILED(CAMU_GetMaxBytes(&g_unit, CW, CH)) || R_FAILED(CAMU_SetTransferBytes(PORT_CAM1, g_unit, CW, CH)) || R_FAILED(CAMU_Activate(sel)) ||
      R_FAILED(CAMU_GetBufferErrorInterruptEvent(&g_err, PORT_CAM1))) { c_close(); return false; }
  CAMU_ClearBuffer(PORT_CAM1); receive();
  if (R_FAILED(CAMU_StartCapture(PORT_CAM1))) { c_close(); return false; }
  return true;
}
static void c_poll(void) {
  if (g_err && svcWaitSynchronization(g_err, 0) == 0) {                    /* buffer estourou (quadro do jogo demorou): recomeca a captura */
    if (g_rx) { svcCloseHandle(g_rx); g_rx = 0; }
    CAMU_StopCapture(PORT_CAM1); CAMU_ClearBuffer(PORT_CAM1); receive(); CAMU_StartCapture(PORT_CAM1);
    return;
  }
  if (!g_rx) { receive(); return; }
  if (svcWaitSynchronization(g_rx, 0) != 0) return;
  svcCloseHandle(g_rx); g_rx = 0;
  tcb_cam_push(CAM_FMT_RGB565, g_buf, CW * 2, NULL, 0, CW, CH, 0, g_front);
  receive();
}
static const TcbCamDriver D = { "3ds", c_open, c_close, c_poll };
const TcbCamDriver *tcb_cam_driver(void) { return &D; }
#endif
