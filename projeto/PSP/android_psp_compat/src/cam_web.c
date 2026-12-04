/* cam_web.c - camera no navegador (getUserMedia; exige https ou localhost). O quadro e lido do <video> por um canvas 480x360. */
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <stdlib.h>
#include "tcb_camera.h"

#define CW 480
#define CH 360
static uint8_t *g_px; static bool g_front;

EM_JS(int, js_cam_open, (int front), {
  if (!navigator.mediaDevices || !navigator.mediaDevices.getUserMedia) return 0;
  var c = Module.tcbCam = { video: document.createElement('video'), canvas: document.createElement('canvas'), stream: null, t: -1, closed: false };
  c.video.playsInline = true; c.video.muted = true;
  navigator.mediaDevices.getUserMedia({ audio: false, video: { facingMode: { ideal: front ? 'user' : 'environment' }, width: { ideal: 640 }, height: { ideal: 480 } } })
    .then(function (s) { if (c.closed) { s.getTracks().forEach(function (t) { t.stop(); }); return; } c.stream = s; c.video.srcObject = s; c.video.play(); })
    .catch(function (e) { console.warn('[camera]', e); });
  return 1;
});
EM_JS(void, js_cam_close, (void), {
  var c = Module.tcbCam; if (!c) return;
  c.closed = true; if (c.stream) c.stream.getTracks().forEach(function (t) { t.stop(); });
  Module.tcbCam = null;
});
/* 1 = quadro novo copiado para p (w x h RGBA, recortado para a proporcao do canvas) */
EM_JS(int, js_cam_read, (uint8_t *p, int w, int h), {
  var c = Module.tcbCam; if (!c || !c.stream || c.video.readyState < 2 || c.video.currentTime === c.t) return 0;
  c.t = c.video.currentTime; c.canvas.width = w; c.canvas.height = h;
  var g = c.canvas.getContext('2d', { willReadFrequently: true }), vw = c.video.videoWidth, vh = c.video.videoHeight, s = Math.max(w / vw, h / vh);
  g.drawImage(c.video, (w - vw * s) / 2, (h - vh * s) / 2, vw * s, vh * s);
  HEAPU8.set(g.getImageData(0, 0, w, h).data, p);
  return 1;
});
static bool c_open(bool front) {
  g_front = front; if (!g_px && !(g_px = (uint8_t *)malloc(CW * CH * 4))) return false;
  return js_cam_open(front) != 0;
}
static void c_close(void) { js_cam_close(); }
static void c_poll(void) { if (js_cam_read(g_px, CW, CH)) tcb_cam_push(CAM_FMT_RGBA, g_px, CW * 4, NULL, 0, CW, CH, 0, g_front); }
static const TcbCamDriver D = { "navegador", c_open, c_close, c_poll };
const TcbCamDriver *tcb_cam_driver(void) { return &D; }
#endif
