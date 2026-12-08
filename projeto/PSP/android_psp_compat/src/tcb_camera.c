/* tcb_camera.c - a imagem da camera do aparelho no lugar do cenario da luta ("back"), e as opcoes de VR.
 *
 * O laco de desenho (TCBManajer.DrawExec) pergunta a cada objeto se ele e cenario e se a camera o cobre (Stereo.coversBack). No primeiro
 * do quadro a imagem e desenhada em tela cheia, na profundidade mais distante (em VR enche a vista do olho); os lutadores, efeitos e o
 * HUD vem por cima, como sempre. Enquanto a camera nao entrega nada (sem permissao, abrindo, desconectada), o cenario normal aparece.
 * A camera so fica aberta durante a luta. Captura por plataforma: cam_*.c. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "android_psp.h"
#include "j2c_all.h"
#include "gles_backend.h"
#include "gles_stereo.h"
#include "tcb_camera.h"
#include "gles_soft.h"

#if !defined(__PSP__) && !defined(TCB_NO_CAMTEST)
/* TCB_CAMTEST=1: imagem gerada (faixas e um quadrado que anda) no lugar da camera, para testar sem uma.
 * TCB_NO_CAMTEST tira tudo do build (aparelho sem camera, como o DS): o quadro de teste ocupa 300 KB de .bss. */
static int g_tf;
static bool t_open(bool front) { g_tf = front ? 1000 : 0; return true; }
static void t_close(void) {}
static void t_poll(void) {
  static uint8_t px[240][320][4]; int q = g_tf++ * 2 % 280;
  for (int y = 0; y < 240; y++) for (int x = 0; x < 320; x++) {
    uint8_t *p = px[y][x]; bool in = x >= q && x < q + 40 && y >= 100 && y < 140;
    p[0] = (uint8_t)(in ? 255 : x * 255 / 320); p[1] = (uint8_t)(in ? 255 : y * 255 / 240); p[2] = (uint8_t)(in ? 0 : (x / 32 + y / 24) % 2 * 160); p[3] = 255;
  }
  tcb_cam_push(CAM_FMT_RGBA, px[0][0], 320 * 4, NULL, 0, 320, 240, 0, false);
}
static const TcbCamDriver T = { "teste", t_open, t_close, t_poll };
static const TcbCamDriver *cam_driver(void) { static int t = -1; if (t < 0) { const char *e = getenv("TCB_CAMTEST"); t = e && *e == '1'; } return t ? &T : tcb_cam_driver(); }
#else
static const TcbCamDriver *cam_driver(void) { return tcb_cam_driver(); }
#endif

/* ---------- quadros: o produtor escreve no seu buffer e o troca com o do meio; o consumidor faz o mesmo ---------- */
#if defined(__PSP__) || defined(_3DS) || defined(__3DS__)
#define CAM_MAX_W 320
#define CAM_MAX_H 240
#else
#define CAM_MAX_W 512
#define CAM_MAX_H 512
#endif
typedef struct { uint32_t *px; int w, h; } CamPic;
static CamPic g_f[3]; static int g_wr = 0, g_rd = 1; static volatile int g_mid = 2;      /* g_mid: indice | 4 = quadro novo */
#if defined(__PSP__) || defined(TCB_LOWMEM) || defined(TCB_SDL12)      /* produtor na propria thread do jogo: sem atomicos */
static int swap_mid(int v) { int o = g_mid; g_mid = v; return o; }
#else
static int swap_mid(int v) { return __atomic_exchange_n(&g_mid, v, __ATOMIC_ACQ_REL); }
#endif

static inline uint32_t yuv(int y, int u, int v) {
  int c = (y - 16) * 298 + 128, d = u - 128, e = v - 128;
  int r = (c + 409 * e) >> 8, g = (c - 100 * d - 208 * e) >> 8, b = (c + 516 * d) >> 8;
  r = r < 0 ? 0 : r > 255 ? 255 : r; g = g < 0 ? 0 : g > 255 ? 255 : g; b = b < 0 ? 0 : b > 255 ? 255 : b;
  return 0xFF000000u | (uint32_t)b << 16 | (uint32_t)g << 8 | (uint32_t)r;
}
static inline uint32_t sample(int fmt, const uint8_t *row, const uint8_t *uvRow, int x) {
  const uint8_t *p;
  switch (fmt) {
    case CAM_FMT_RGBA: p = row + x * 4; return 0xFF000000u | (uint32_t)p[2] << 16 | (uint32_t)p[1] << 8 | p[0];
    case CAM_FMT_BGRA: p = row + x * 4; return 0xFF000000u | (uint32_t)p[0] << 16 | (uint32_t)p[1] << 8 | p[2];
    case CAM_FMT_RGB565: { unsigned c = (unsigned)row[x * 2] | (unsigned)row[x * 2 + 1] << 8, r = c >> 11, g = (c >> 5) & 63, b = c & 31;
                           return 0xFF000000u | (b << 3 | b >> 2) << 16 | (g << 2 | g >> 4) << 8 | (r << 3 | r >> 2); }
    case CAM_FMT_YUYV: p = row + (x & ~1) * 2; return yuv(p[(x & 1) * 2], p[1], p[3]);
    case CAM_FMT_UYVY: p = row + (x & ~1) * 2; return yuv(p[1 + (x & 1) * 2], p[0], p[2]);
    case CAM_FMT_NV12: p = uvRow + (x & ~1); return yuv(row[x], p[0], p[1]);
    default:           p = uvRow + (x & ~1); return yuv(row[x], p[1], p[0]);
  }
}
void tcb_cam_push(int fmt, const uint8_t *data, int stride, const uint8_t *uv, int uvStride, int w, int h, int rot, bool mirror) {
  if (!data || w < 2 || h < 2) return;
  bool turn = rot == 90 || rot == 270;
  int sw = turn ? h : w, sh = turn ? w : h, dw = sw, dh = sh;                       /* tamanho ja em pe, reduzido ate caber */
  if (dw > CAM_MAX_W) { dh = dh * CAM_MAX_W / dw; dw = CAM_MAX_W; }
  if (dh > CAM_MAX_H) { dw = dw * CAM_MAX_H / dh; dh = CAM_MAX_H; }
  if (dw < 1 || dh < 1) return;
  CamPic *f = &g_f[g_wr];
  if (!f->px && !(f->px = (uint32_t *)malloc((size_t)CAM_MAX_W * CAM_MAX_H * 4))) return;
  for (int y = 0; y < dh; y++) {
    uint32_t *d = f->px + (size_t)y * dw; int uy = y * sh / dh;
    for (int x = 0; x < dw; x++) {
      int ux = x * sw / dw, sx, sy; if (mirror) ux = sw - 1 - ux;
      switch (rot) { case 90: sx = uy; sy = h - 1 - ux; break; case 180: sx = w - 1 - ux; sy = h - 1 - uy; break;
                     case 270: sx = w - 1 - uy; sy = ux; break; default: sx = ux; sy = uy; }
      d[x] = sample(fmt, data + (ptrdiff_t)sy * stride, uv ? uv + (ptrdiff_t)(sy / 2) * uvStride : NULL, sx);
    }
  }
  f->w = dw; f->h = dh;
  g_wr = swap_mid(g_wr | 4) & 3;
}
static CamPic *take(void) {                             /* quadro novo, ou NULL */
  if (!(g_mid & 4)) return NULL;
  g_rd = swap_mid(g_rd) & 3;
  return &g_f[g_rd];
}

/* ---------- opcoes ---------- */
static int g_cam, g_vr, g_anchor; static bool g_loaded, g_sbs, g_dirty, g_gyro;
static float g_yaw, g_pitch;
static const char *const ANCHOR_N[] = { "off", "far", "medium", "large" };
static const char *const CAM_N[] = { "off", "back", "front" };
static const char *const VR_N[] = { "off", "phone", "sbs", "openxr" };

static char g_boot[512];
static bool cfg_path(char *out, size_t n) {
  const char *d = Utility_activ ? Context_getFilesDir(Utility_activ) : g_boot[0] ? g_boot : NULL; if (!d) return false;
  snprintf(out, n, "%s/Config/CameraVR.ini", d); return true;
}
static int name_index(const char *const *v, int n, const char *s) { for (int i = 0; i < n; i++) if (!strcmp(v[i], s)) return i; return -1; }
static void set_key(const char *k, const char *v) {
  int i;
  if (!strcmp(k, "Camera") && (i = name_index(CAM_N, 3, v)) >= 0) g_cam = i;
  else if (!strcmp(k, "Anchor") && (i = name_index(ANCHOR_N, 4, v)) >= 0) g_anchor = i;
  else if (!strcmp(k, "VR") && (i = name_index(VR_N, 4, v)) >= 0) g_vr = i;
  else if (!strcmp(k, "VRDepth")) gles_stereo_set_strength((float)atof(v));
}
static void save(void) {
  char p[600]; if (!cfg_path(p, sizeof p)) return;
  FILE *f = fopen(p, "wb"); if (!f) return;
  fprintf(f, "// Camera = imagem da camera no lugar do cenario da luta: off, back (traseira), front (frontal)\n"
             "// VR = off, phone (celular em oculos tipo Cardboard), sbs (TV 3D lado a lado), openxr (visor ligado ao PC)\n"
             "// VRDepth = distancia entre as camadas (0 a 20)\n// Anchor = arena no mundo, acompanhada pelo giroscopio: off, medium, large\n"
             "Camera=%s\nVR=%s\nVRDepth=%g\nAnchor=%s\n", CAM_N[g_cam], VR_N[g_vr], (double)gles_stereo_strength(), ANCHOR_N[g_anchor]);
  fclose(f);
}
static void apply_vr(void) {
  if (g_sbs) gles_stereo_set_mode(g_vr == 1 ? GLES_STEREO_VR : g_vr >= 2 ? GLES_STEREO_SBS : GLES_STEREO_OFF);
}
static void load(void) {
  char p[600], l[200]; if (g_loaded || !cfg_path(p, sizeof p)) return;
  g_loaded = true;
  FILE *f = fopen(p, "rb");
  while (f && fgets(l, sizeof l, f)) {
    char *e = strchr(l, '='); if (!e || l[0] == '/' || l[0] == ';') continue;
    *e++ = 0; e[strcspn(e, "\r\n \t")] = 0; set_key(l, e);
  }
  if (f) fclose(f);
#ifndef __PSP__
  const char *v = getenv("TCB_CAMERA"); if (v) set_key("Camera", v);             /* testes: valem mais que o arquivo */
  if ((v = getenv("TCB_STEREO"))) set_key("VR", v);
  if ((v = getenv("TCB_STEREO_PX"))) set_key("VRDepth", v);
  if ((v = getenv("TCB_ANCHOR"))) set_key("Anchor", v);
#endif
  if (g_vr == 3 && !tcb_xr_available()) g_vr = 0;
  apply_vr();
}
static void changed(void) { g_dirty = true; save(); }
static void changed_anchor(void) { save(); }
/* Aparelho so com a camera frontal (notebook): "traseira" vira "frontal", e vice-versa. */
static int g_sides = -1;
static int sides(bool again) {
  const TcbCamDriver *d = cam_driver();
  if (again || g_sides < 0) g_sides = d && d->sides ? d->sides() : 3;
  return g_sides ? g_sides : 3;
}
static int real_cam(void) { return g_cam == 0 || (sides(false) & g_cam) ? g_cam : 3 - g_cam; }
int tcb_camera_mode(void) { load(); return cam_driver() || tcb_xr_passthrough() ? real_cam() : -1; }
void tcb_camera_next(void) {
  load(); int c = real_cam(), s = sides(true);
  do c = (c + 1) % 3; while (c && !(s & c));
  g_cam = c; changed();
}
void tcb_vr_allow(bool sbs) { g_sbs = sbs; }
extern void ap_files_dir(const char *base, char *out, size_t n);
int tcb_vr_boot(const char *root) { ap_files_dir(root ? root : ".", g_boot, sizeof g_boot); return tcb_vr_mode(); }   /* mesma pasta do Context (core.c) */
int tcb_camera_mode_raw(void) { return g_cam; }
int tcb_vr_mode(void) { load(); return g_sbs ? g_vr : -1; }
void tcb_vr_next(void) {
  load(); g_vr = (g_vr + 1) % (tcb_xr_available() ? 4 : 3);
  if (g_vr == 1 && g_cam == 0) g_cam = 1;                                         /* VR de celular comeca com a camera traseira no cenario */
  apply_vr(); changed();
}

/* ---------- desenho ---------- */
static bool g_open, g_failed, g_drawn, g_cover; static int g_idle = 1000;

/* ---------- arena no mundo ---------- */
#define FOCAL 0.785f                                /* radianos -> fracao da largura (lente de ~65 graus) */
void tcb_anchor_allow(bool a) { g_gyro = a; }
int tcb_anchor_mode(void) { load(); return g_sbs && (g_gyro || tcb_xr_available()) ? g_anchor : -1; }
void tcb_anchor_next(void) { load(); g_anchor = (g_anchor + 1) % 4; g_yaw = g_pitch = 0.f; changed_anchor(); }
float tcb_anchor_zoom(void) { return tcb_anchor_mode() > 0 ? (g_anchor == 1 ? 0.55f : g_anchor == 2 ? 1.6f : 2.2f) : 1.f;   /* far: lutadores longe, a arena fica pequena no mundo */ }
bool tcb_anchor_world(int prio) { return g_anchor > 0 && g_idle <= 2 && prio >= 0 && prio < 299; }
void tcb_anchor_rotate(float yaw, float pitch) {
  float z = tcb_anchor_zoom();
  if (z == 1.f || g_idle > 2) { g_yaw = g_pitch = 0.f; }        /* fora da luta: a proxima comeca centralizada */
  else {
    float lim = (z < 1.f ? (1.f + z) : (z - 1.f)) * 0.5f / FOCAL;                       /* ate as bordas da arena, sem se perder */
    g_yaw += yaw; g_pitch += pitch;
    if (g_yaw > lim) g_yaw = lim; else if (g_yaw < -lim) g_yaw = -lim;
    if (g_pitch > lim) g_pitch = lim; else if (g_pitch < -lim) g_pitch = -lim;
  }
  float ox = g_yaw * FOCAL, oy = g_pitch * FOCAL;
#ifndef __PSP__
  const char *e = getenv("TCB_ANCHOR_TEST"); if (e && g_idle <= 2) sscanf(e, "%f,%f", &ox, &oy);
#endif
  gles_stereo_set_view(g_vr == 3 ? 1.f : z, ox, oy);            /* no visor quem gira e a cabeca: so a tela virtual cresce */
}
static void *g_tex; static float g_su, g_sv; static int g_tw, g_th;

static void quad(void) {
  GLint vp[4] = { 0 }; glGetIntegerv(0x0BA2 /* GL_VIEWPORT */, vp);
  float w = (float)vp[2], h = (float)vp[3]; if (w < 1.f || h < 1.f) return;
  float scr = gles_stereo_fill_aspect(w / h), img = (float)g_tw / (float)g_th, cu = 0.f, cv = 0.f;   /* enche a tela e corta a sobra */
  if (img > scr) cu = (1.f - scr / img) * 0.5f; else cv = (1.f - img / scr) * 0.5f;
  GLVertex v[4]; memset(v, 0, sizeof v);
  for (int i = 0; i < 4; i++) {
    v[i].color = 0xFFFFFFFFu; v[i].x = (i & 1) ? w : 0.f; v[i].y = (i & 2) ? h : 0.f;
    v[i].u = ((i & 1) ? 1.f - cu : cu) * g_su; v[i].v = ((i & 2) ? 1.f - cv : cv) * g_sv;
  }
  GlobalWork *gw = Utility_GetGlobalWork(); if (gw) Graphics2D_flash(Graphics2D_getInstance(), gw->gl);   /* o que o jogo ja juntou sai antes */
  bool bl = glIsEnabled(GL_BLEND); if (bl) glDisable(GL_BLEND);
  float d = gles_stereo_depth(); gles_stereo_set_depth(1.f); gles_stereo_fill(true);
  g_gl_backend->tex_bind(g_tex, true, false);
#if defined(AP_SDL) && !defined(TCB_C3D)
  if (gles_stereo_real() == gles_backend_soft()) {        /* um triangulo so, que passa da tela: a emenda de dois deixava pixels vazios na diagonal */
    v[1].x *= 3.f; v[1].u = v[0].u + (v[1].u - v[0].u) * 3.f; v[2].y *= 3.f; v[2].v = v[0].v + (v[2].v - v[0].v) * 3.f;
    g_gl_backend->draw(GL_TRIANGLES, v, 3, true);
  } else
#endif
  g_gl_backend->draw(GL_TRIANGLE_STRIP, v, 4, true);
  gles_stereo_fill(false); gles_stereo_set_depth(d);
  if (bl) glEnable(GL_BLEND);
}
bool tcb_camera_covers(int prio, int acttype, int flags) {
  if (prio < 12 || prio > 14 || acttype != 1 || !(flags & 2)) return false;                    /* camadas do cenario (TCB_OBJDUMP) */
  g_idle = 0;                                                                                  /* ha luta na tela */
  if (g_cam == 0) return false;
  if (g_drawn) return g_cover;
  g_drawn = true; g_cover = false;
  if (g_vr == 3 && tcb_xr_passthrough()) {                                          /* o visor mistura a camera dele onde o alfa for 0 */
    GlobalWork *gw = Utility_GetGlobalWork(); if (gw) Graphics2D_flash(Graphics2D_getInstance(), gw->gl);
    g_gl_backend->clear(0, true, false); return g_cover = true;
  }
  CamPic *f = take();
  if (f && g_gl_backend) {
    if (g_tex) g_gl_backend->tex_destroy(g_tex);
    g_tex = gles_tex_from_abgr(f->px, f->w, f->h, &g_su, &g_sv); g_tw = f->w; g_th = f->h;
  }
  if (g_tex) { quad(); g_cover = true; }
  return g_cover;
}
static void cam_close(void) {
  const TcbCamDriver *d = cam_driver();
  if (g_open && d) d->close();
  g_open = false; g_mid &= 3;                                                        /* descarta quadro velho */
  if (g_tex && g_gl_backend) g_gl_backend->tex_destroy(g_tex);
  g_tex = NULL;
}
void tcb_camera_frame(void) {
  load(); g_drawn = false;
  if (g_idle < 1000) g_idle++;
  const TcbCamDriver *d = cam_driver(); if (!d) return;
  if (g_dirty) { g_dirty = false; cam_close(); g_failed = false; }
  if (g_idle > 180) { if (g_open) cam_close(); g_failed = false; }                   /* fora da luta ha ~3 s */
  else if (!g_open && !g_failed && g_cam != 0 && !tcb_xr_passthrough()) {
    sides(true); g_open = d->open(real_cam() == 2); g_failed = !g_open;
    Log_ef("camera", "%s (%s): %s", d->name, CAM_N[g_cam], g_open ? "aberta" : "nao encontrada; cenario normal");
  }
  if (g_open && d->poll) d->poll();
}
