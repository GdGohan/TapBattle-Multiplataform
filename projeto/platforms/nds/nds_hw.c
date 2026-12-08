/* nds_hw.c - motor 3D do Nintendo DS (libnds/videoGL). So este arquivo inclui <nds.h>:
 * os tipos do videoGL (GL_TRIANGLES, GLenum...) batem de frente com os do android_psp_compat. */
#include <nds.h>
#include <stdio.h>
#include "nds_hw.h"

/* Quadro do jogo (480x272) reduzido para a tela do DS (256x192): 256/480 = 0,533.
 * A altura fica 145 px, com 23 px de barra em cima e embaixo. */
#define GAME_W 480
#define GAME_H 272
#define SCR_W  256
#define SCR_H  192
#define VIEW_H 145
#define VIEW_Y ((SCR_H - VIEW_H) / 2)

/* O motor do DS guarda poucos vertices por primitiva: os triangulos vao em lotes. */
#define BATCH 96
#define VBUF  (7 * 3 * BATCH)

static int g_vbuf[VBUF];
static int g_vn;                       /* inteiros ja gravados no lote */
static int g_alpha = -1, g_textured = -1;
static int g_palBytes, g_texBytes;
static int g_viewOn;

static void set_fmt(void) {
  glPolyFmt(POLY_ALPHA(g_alpha) | POLY_CULL_NONE | POLY_ID(0) | POLY_MODULATION);
  if (g_textured) glEnable(GL_TEXTURE_2D); else glDisable(GL_TEXTURE_2D);
}

/* ---------- video ---------- */
void nds_hw_video_init(void) {
  videoSetMode(MODE_0_3D);                   /* tela de cima: camada 3D */
  vramSetBankA(VRAM_A_MAIN_BG);              /* quadro do motor 3D (256x192x2 = 96 KB) */
  vramSetBankB(VRAM_B_TEXTURE);              /* 3 x 128 KB de textura = 384 KB (B, C e D sao os bancos grandes; */
  vramSetBankC(VRAM_C_TEXTURE);              /* E = 64 KB de paletas; F/G so tem 16 KB cada; H/I nao servem */
  vramSetBankD(VRAM_D_TEXTURE);              /* para textura no libnds) */
  vramSetBankE(VRAM_E_TEX_PALETTE);          /* 64 KB: 128 paletas de 256 cores (texturas 8 bpp) */
  videoSetModeSub(MODE_0_2D);                /* tela de baixo: console de diagnostico */
  consoleDemoInit();

  glInit();
  glEnable(GL_BLEND);
  glClearColor(0, 0, 0, 31);   /* cor da tela de fundo (atras das barras) */
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrthof32(0, inttof32(GAME_W), inttof32(GAME_H), 0, inttof32(-1), inttof32(1));   /* y para baixo, como o jogo */
  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();
  glViewport(0, VIEW_Y, SCR_W - 1, VIEW_Y + VIEW_H - 1);
  glPolyFmt(POLY_ALPHA(31) | POLY_CULL_NONE | POLY_ID(0));
  g_viewOn = 0;
}

void nds_hw_begin(void) { g_vn = 0; g_alpha = -1; g_textured = -1; }

/* O videoGL do libnds nao tem glClear: limpar = dois triangulos opacos cobrindo o quadro inteiro
 * (com a projecao da tela toda, que nds_hw_view repoe aqui). */
void nds_hw_clear(int rgb15, int alpha) {
  nds_hw_flush();
  nds_hw_view(0, 0, 0, 0);
  g_alpha = 31; g_textured = 0; set_fmt();
  glBegin(GL_TRIANGLES);
  glColor3b((u8)((rgb15 & 31) << 3), (u8)(((rgb15 >> 5) & 31) << 3), (u8)(((rgb15 >> 10) & 31) << 3));
  glVertex3v16(0, 0, 0); glVertex3v16(inttof32(GAME_W), 0, 0); glVertex3v16(0, inttof32(GAME_H), 0);
  glVertex3v16(0, inttof32(GAME_H), 0); glVertex3v16(inttof32(GAME_W), 0, 0); glVertex3v16(inttof32(GAME_W), inttof32(GAME_H), 0);
  glEnd();
  (void)alpha;
}

void nds_hw_blend(int on) { if (on) glEnable(GL_BLEND); else glDisable(GL_BLEND); }

/* Recorte: o DS nao tem scissor; o viewport e a janela de recorte E a escala. Entao a projecao
 * passa a cobrir exatamente o retangulo recortado, que cai no viewport do mesmo tamanho na tela. */
void nds_hw_view(int x, int y, int w, int h) {
  nds_hw_flush();
  if (w <= 0 || h <= 0 || (x <= 0 && y <= 0 && w >= GAME_W && h >= GAME_H)) {
    if (g_viewOn) {                                   /* volta para a tela toda */
      glMatrixMode(GL_PROJECTION);
      glLoadIdentity();
      glOrthof32(0, inttof32(GAME_W), inttof32(GAME_H), 0, inttof32(-1), inttof32(1));
      glViewport(0, VIEW_Y, SCR_W - 1, VIEW_Y + VIEW_H - 1);
      g_viewOn = 0;
    }
    return;
  }
  int x1 = x * SCR_W / GAME_W, x2 = (x + w) * SCR_W / GAME_W;
  int y1 = VIEW_Y + y * VIEW_H / GAME_H, y2 = VIEW_Y + (y + h) * VIEW_H / GAME_H;
  if (x1 < 0) x1 = 0;
  if (y1 < VIEW_Y) y1 = VIEW_Y;
  if (x2 > SCR_W) x2 = SCR_W;
  if (y2 > VIEW_Y + VIEW_H) y2 = VIEW_Y + VIEW_H;
  if (x2 <= x1) x2 = x1 + 1;
  if (y2 <= y1) y2 = y1 + 1;
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrthof32(inttof32(x), inttof32(x + w), inttof32(y + h), inttof32(y), inttof32(-1), inttof32(1));
  glViewport(x1, y1, x2, y2);
  g_viewOn = 1;
}

void nds_hw_end(void) { nds_hw_flush(); glFlush(0); }

/* ---------- texturas ---------- */
int nds_hw_tex_new(int w, int h, int pal, const void *idx, const unsigned short *clut, const unsigned short *px15) {
  int name = 0;
  glGenTextures(1, &name);
  if (!name) return 0;
  glBindTexture(0, name);
  if (!glTexImage2D(0, 0, pal ? GL_RGB256 : GL_RGBA, w, h, 0, TEXGEN_TEXCOORD, pal ? idx : px15)) {
    glDeleteTextures(1, &name);
    return 0;
  }
  if (pal) glColorTableEXT(0, 0, 256, 0, 0, clut);
  g_texBytes += w * h * (pal ? 1 : 2);
  if (pal) g_palBytes += 512;
  return name;
}

void nds_hw_tex_free(int id) {
  if (!id) return;
  nds_hw_flush();
  glBindTexture(0, 0);
  glDeleteTextures(1, &id);
}

void nds_hw_tex_bind(int id, int linear, int repeat) {
  (void)linear;                                     /* o motor do DS so amostra por vizinho mais proximo */
  if (!id) return;
  nds_hw_flush();
  glBindTexture(0, id);
  glTexParameter(0, TEXGEN_TEXCOORD | (repeat ? (GL_TEXTURE_WRAP_S | GL_TEXTURE_WRAP_T) : 0));
}

int nds_hw_tex_vram_bytes(void) { return g_texBytes + g_palBytes; }

/* ---------- desenho ---------- */
void nds_hw_flush(void) {
  if (!g_vn) return;
  set_fmt();
  glBegin(GL_TRIANGLES);
  for (int i = 0; i < g_vn; i += 7) {
    const int *p = g_vbuf + i;
    glColor3b((u8)p[4], (u8)p[5], (u8)p[6]);
    if (g_textured) glTexCoord2t16((t16)p[2], (t16)p[3]);
    glVertex3v16((v16)p[0], (v16)p[1], 0);
  }
  glEnd();
  g_vn = 0;
}

void nds_hw_tri(const int *v, int nv, int alpha, int textured) {
  if (alpha <= 0) return;                                   /* invisivel: o DS nao tem alfa por vertice */
  if (alpha > 31) alpha = 31;
  if (alpha != g_alpha || textured != g_textured) { nds_hw_flush(); g_alpha = alpha; g_textured = textured; }
  if (g_vn + nv * 7 > VBUF) nds_hw_flush();
  for (int i = 0; i < nv * 7; i++) g_vbuf[g_vn++] = v[i];
}
