/* cam_linux.c - webcam no Linux (V4L2 com mmap; YUYV ou, se a camera so tiver, MJPEG). */
#if defined(__linux__) && !defined(__ANDROID__) && !defined(__EMSCRIPTEN__) && defined(AP_SDL)
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/select.h>
#include <unistd.h>
#include <linux/videodev2.h>
#include "stb_image.h"
#include "tcb_camera.h"

#define NBUF 4
static int g_fd = -1, g_w, g_h, g_stride, g_nbuf; static uint32_t g_fmt; static bool g_front;
static struct { void *p; size_t n; } g_b[NBUF];
static pthread_t g_th; static volatile bool g_stop;

static int ctl(unsigned long r, void *a) { int e; do e = ioctl(g_fd, r, a); while (e < 0 && errno == EINTR); return e; }
static void release(void) {
  for (int i = 0; i < g_nbuf; i++) munmap(g_b[i].p, g_b[i].n);
  g_nbuf = 0; if (g_fd >= 0) close(g_fd);
  g_fd = -1;
}
static bool setup(const char *path) {
  g_fd = open(path, O_RDWR | O_NONBLOCK); if (g_fd < 0) return false;
  struct v4l2_capability cap; memset(&cap, 0, sizeof cap);
  if (ctl(VIDIOC_QUERYCAP, &cap) < 0) return false;
  uint32_t dc = (cap.capabilities & V4L2_CAP_DEVICE_CAPS) ? cap.device_caps : cap.capabilities;
  if (!(dc & V4L2_CAP_VIDEO_CAPTURE) || !(dc & V4L2_CAP_STREAMING)) return false;            /* no de metadados da mesma webcam */
  static const uint32_t want[] = { V4L2_PIX_FMT_YUYV, V4L2_PIX_FMT_MJPEG };
  g_fmt = 0;
  for (int i = 0; i < 2 && !g_fmt; i++) {
    struct v4l2_format f; memset(&f, 0, sizeof f); f.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    f.fmt.pix.width = 640; f.fmt.pix.height = 480; f.fmt.pix.pixelformat = want[i]; f.fmt.pix.field = V4L2_FIELD_ANY;
    if (ctl(VIDIOC_S_FMT, &f) == 0 && f.fmt.pix.pixelformat == want[i]) { g_fmt = want[i]; g_w = (int)f.fmt.pix.width; g_h = (int)f.fmt.pix.height; g_stride = (int)f.fmt.pix.bytesperline; }
  }
  if (!g_fmt) return false;
  if (g_stride < g_w * 2) g_stride = g_w * 2;
  struct v4l2_requestbuffers rq; memset(&rq, 0, sizeof rq); rq.count = NBUF; rq.type = V4L2_BUF_TYPE_VIDEO_CAPTURE; rq.memory = V4L2_MEMORY_MMAP;
  if (ctl(VIDIOC_REQBUFS, &rq) < 0) return false;
  for (unsigned i = 0; i < rq.count && i < NBUF; i++) {
    struct v4l2_buffer b; memset(&b, 0, sizeof b); b.type = rq.type; b.memory = rq.memory; b.index = i;
    if (ctl(VIDIOC_QUERYBUF, &b) < 0) return false;
    void *p = mmap(NULL, b.length, PROT_READ | PROT_WRITE, MAP_SHARED, g_fd, b.m.offset); if (p == MAP_FAILED) return false;
    g_b[g_nbuf].p = p; g_b[g_nbuf++].n = b.length;
    if (ctl(VIDIOC_QBUF, &b) < 0) return false;
  }
  int t = V4L2_BUF_TYPE_VIDEO_CAPTURE; return g_nbuf > 0 && ctl(VIDIOC_STREAMON, &t) == 0;
}
static void *run(void *a) {
  (void)a;
  while (!g_stop) {
    fd_set s; FD_ZERO(&s); FD_SET(g_fd, &s); struct timeval tv = { 0, 200000 };
    if (select(g_fd + 1, &s, NULL, NULL, &tv) <= 0) continue;
    struct v4l2_buffer b; memset(&b, 0, sizeof b); b.type = V4L2_BUF_TYPE_VIDEO_CAPTURE; b.memory = V4L2_MEMORY_MMAP;
    if (ctl(VIDIOC_DQBUF, &b) < 0) { if (errno == EAGAIN) continue; break; }                 /* ENODEV: camera desconectada */
    const uint8_t *p = (const uint8_t *)g_b[b.index].p;
    if (g_fmt == V4L2_PIX_FMT_YUYV) { if (b.bytesused >= (uint32_t)g_stride * (uint32_t)g_h) tcb_cam_push(CAM_FMT_YUYV, p, g_stride, NULL, 0, g_w, g_h, 0, g_front); }
    else {
      int w, h, n; uint8_t *px = stbi_load_from_memory(p, (int)b.bytesused, &w, &h, &n, 4);
      if (px) { tcb_cam_push(CAM_FMT_RGBA, px, w * 4, NULL, 0, w, h, 0, g_front); stbi_image_free(px); }
    }
    if (ctl(VIDIOC_QBUF, &b) < 0) break;
  }
  return NULL;
}
static bool c_open(bool front) {
  bool ok = false; g_front = front;
  for (int i = 0; i < 10 && !ok; i++) {                       /* frontal = de tras para frente: pega outra camera se houver mais de uma */
    char p[32]; snprintf(p, sizeof p, "/dev/video%d", front ? 9 - i : i);
    ok = setup(p); if (!ok) release();
  }
  if (!ok) return false;
  g_stop = false;
  if (pthread_create(&g_th, NULL, run, NULL) != 0) { release(); return false; }
  return true;
}
static void c_close(void) {
  g_stop = true; pthread_join(g_th, NULL);
  int t = V4L2_BUF_TYPE_VIDEO_CAPTURE; ctl(VIDIOC_STREAMOFF, &t); release();
}
static const TcbCamDriver D = { "v4l2", c_open, c_close, NULL };
const TcbCamDriver *tcb_cam_driver(void) { return &D; }
#endif
