/* Backend GPU do Nintendo 3DS (citro3d / PICA200) para gles_core.c. So compila com -DTCB_C3D (platforms/3ds-gpu).
 *
 * O jogo entrega triangulos em coordenadas de tela do quadro 480x272 (origem no topo-esquerdo, como no GU do PSP).
 * Cada quadro e GRAVADO (vertices + estado) e, no fim, reproduzido para as duas telas:
 *   - tela de cima (400x240): sempre;
 *   - tela de baixo (320x240): so quando gles_c3d_set_bottom(true) (menus; na partida fica apagada).
 * Gravar primeiro evita desenhar o mesmo quadro duas vezes no jogo e deixa o recorte (scissor) por software, sem depender da
 * orientacao girada do framebuffer do 3DS.
 *
 * Texturas: RGBA4444 (metade da memoria do RGBA8), tiles 8x8 em ordem Morton, cada textura potencia de 2 entre 8 e 1024. */
#include "gles_backend.h"
<<<<<<< HEAD
=======
#include "gles_stereo.h"
>>>>>>> deec5fe (commit)
#ifdef TCB_C3D
#define Thread CtrThread   /* libctru tambem define "Thread": renomeia so dentro dos cabecalhos dela */
#include <3ds.h>
#include <citro3d.h>
#undef Thread
#ifndef GL_ONE_MINUS_DST_ALPHA
#define GL_ONE_MINUS_DST_ALPHA 0x0305
#endif
#ifndef GL_ONE_MINUS_DST_COLOR
#define GL_ONE_MINUS_DST_COLOR 0x0307
#endif
#include <math.h>
#include <stdlib.h>
#include <string.h>

extern const unsigned char vshader_shbin[];   /* gerado por picasso a partir de platforms/3ds-gpu/vshader.v.pica */
extern const unsigned int vshader_shbin_size;

#define MAX_VERTS 49152
<<<<<<< HEAD
#define MAX_CMDS 4096
#define GAME_W 480
#define GAME_H 272

typedef struct { C3D_Tex tex; } C3Tex;
typedef struct { C3Tex *tex; bool lin, rep, blend; GLenum bs, bd; int first, count; } Cmd;

static C3D_RenderTarget *g_top, *g_bot;
static DVLB_s *g_dvlb; static shaderProgram_s g_prog; static int g_uProj;
static C3D_AttrInfo g_attr; static C3D_BufInfo g_buf;
static GLVertex *g_vbo; static int g_nv; static Cmd g_cmd[MAX_CMDS]; static int g_nc;
=======
#define MAX_CMDS 2048
/* A libctru aborta (svcBreak) se o buffer de comandos enche: cabe o pior caso, MAX_CMDS x 3 vistas (2 olhos + tela de baixo) x ~300 bytes. O padrao (256 KB) estourava em cenas cheias. */
#define CMDBUF_BYTES 0x1E0000
#define GAME_W 480
#define GAME_H 272

typedef struct C3Tex { C3D_Tex tex; float su, sv; unsigned used; struct C3Tex *next; } C3Tex;   /* used: ultimo quadro que a desenhou; su/sv: tamanho do jogo / tamanho alocado (textura < 8 px vira 8) */
typedef struct { C3Tex *tex; bool lin, rep, blend; GLenum bs, bd; int first, count; float depth; } Cmd;

static C3D_RenderTarget *g_top, *g_topR, *g_bot;   /* g_topR: olho direito (efeito 3D) */
static DVLB_s *g_dvlb; static shaderProgram_s g_prog; static int g_uProj;
static C3D_AttrInfo g_attr; static C3D_BufInfo g_buf;
static GLVertex *g_vbo, *g_vbos[2]; static int g_vbi;   /* um grava enquanto a GPU le o outro */
static unsigned g_serial = 2; static C3Tex *g_dead;       /* texturas apagadas que a GPU ou a lista do quadro ainda usam */
static int g_nv; static Cmd g_cmd[MAX_CMDS]; static int g_nc;
>>>>>>> deec5fe (commit)
static C3Tex *g_curTex; static bool g_lin = true, g_rep, g_blend; static GLenum g_bs = GL_ONE, g_bd = GL_ZERO;
static bool g_scOn; static int g_scx, g_scy, g_scw, g_sch;
static bool g_botOn = true, g_botDirty = true;
static unsigned g_dropV, g_dropC;

void gles_c3d_set_bottom(bool on) { g_botOn = on; }

static bool b_init(int w, int h) {
  (void)w; (void)h;
<<<<<<< HEAD
  if (!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)) return false;
  g_top = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH16);
=======
  if (!C3D_Init(CMDBUF_BYTES)) return false;
  g_top = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH16);
  g_topR = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH16);      /* sem memoria para ele: so nao ha 3D */
>>>>>>> deec5fe (commit)
  g_bot = C3D_RenderTargetCreate(240, 320, GPU_RB_RGBA8, GPU_RB_DEPTH16);
  if (!g_top || !g_bot) return false;
  const u32 flags = GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) |
                    GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) | GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO);
  C3D_RenderTargetSetOutput(g_top, GFX_TOP, GFX_LEFT, flags);
<<<<<<< HEAD
=======
  if (g_topR) { C3D_RenderTargetSetOutput(g_topR, GFX_TOP, GFX_RIGHT, flags); gfxSet3D(true); gles_stereo_set_mode(GLES_STEREO_NATIVE); }
>>>>>>> deec5fe (commit)
  C3D_RenderTargetSetOutput(g_bot, GFX_BOTTOM, GFX_LEFT, flags);
  g_dvlb = DVLB_ParseFile((u32 *)vshader_shbin, vshader_shbin_size);
  if (!g_dvlb) return false;
  shaderProgramInit(&g_prog); shaderProgramSetVsh(&g_prog, &g_dvlb->DVLE[0]); C3D_BindProgram(&g_prog);
  g_uProj = shaderInstanceGetUniformLocation(g_prog.vertexShader, "projection");
  AttrInfo_Init(&g_attr);
  AttrInfo_AddLoader(&g_attr, 0, GPU_FLOAT, 3);            /* v0 = posicao */
  AttrInfo_AddLoader(&g_attr, 1, GPU_FLOAT, 2);            /* v1 = textura */
  AttrInfo_AddLoader(&g_attr, 2, GPU_UNSIGNED_BYTE, 4);    /* v2 = cor (RGBA normalizada) */
  C3D_SetAttrInfo(&g_attr);
<<<<<<< HEAD
  g_vbo = (GLVertex *)linearAlloc(sizeof(GLVertex) * MAX_VERTS);
  if (!g_vbo) return false;
  BufInfo_Init(&g_buf);
  BufInfo_Add(&g_buf, g_vbo, sizeof(GLVertex), 3, 0x021);  /* ordem no buffer: textura(attr1), cor(attr2), posicao(attr0) */
  C3D_SetBufInfo(&g_buf);
=======
  for (int i = 0; i < 2; i++) if (!(g_vbos[i] = (GLVertex *)linearAlloc(sizeof(GLVertex) * MAX_VERTS))) return false;
  g_vbo = g_vbos[0];
>>>>>>> deec5fe (commit)
  C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
  C3D_CullFace(GPU_CULL_NONE);
  return true;
}
static void b_shutdown(void) {
<<<<<<< HEAD
  if (g_vbo) { linearFree(g_vbo); g_vbo = NULL; }
=======
  for (int i = 0; i < 2; i++) if (g_vbos[i]) { linearFree(g_vbos[i]); g_vbos[i] = NULL; }
  g_vbo = NULL;
>>>>>>> deec5fe (commit)
  if (g_dvlb) { shaderProgramFree(&g_prog); DVLB_Free(g_dvlb); g_dvlb = NULL; }
  C3D_Fini();
}
static void b_begin(void) { g_nv = 0; g_nc = 0; g_curTex = NULL; }

/* ---------- reproducao ---------- */
static GPU_BLENDFACTOR bf(GLenum f) {
  switch (f) {
    case GL_ZERO: return GPU_ZERO; case GL_ONE: return GPU_ONE;
    case GL_SRC_COLOR: return GPU_SRC_COLOR; case GL_ONE_MINUS_SRC_COLOR: return GPU_ONE_MINUS_SRC_COLOR;
    case GL_SRC_ALPHA: return GPU_SRC_ALPHA; case GL_ONE_MINUS_SRC_ALPHA: return GPU_ONE_MINUS_SRC_ALPHA;
    case GL_DST_ALPHA: return GPU_DST_ALPHA; case GL_ONE_MINUS_DST_ALPHA: return GPU_ONE_MINUS_DST_ALPHA;
    case GL_DST_COLOR: return GPU_DST_COLOR; case GL_ONE_MINUS_DST_COLOR: return GPU_ONE_MINUS_DST_COLOR;
    default: return GPU_ONE;
  }
}
/* Projecao: o quadro 480x272 centralizado (com barras) na tela tw x th; OrthoTilt ja gira para o framebuffer do 3DS. */
<<<<<<< HEAD
static void set_proj(int tw, int th) {
  float s = fminf((float)tw / GAME_W, (float)th / GAME_H), vw = (float)tw / s, vh = (float)th / s;
  float ox = (vw - GAME_W) * 0.5f, oy = (vh - GAME_H) * 0.5f; C3D_Mtx m;
  Mtx_OrthoTilt(&m, -ox, GAME_W + ox, GAME_H + oy, -oy, -1.f, 1.f, true);
  C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, g_uProj, &m);
}
static void replay(C3D_RenderTarget *t, int tw, int th) {
  C3D_RenderTargetClear(t, C3D_CLEAR_ALL, 0x000000FF, 0);
  C3D_FrameDrawOn(t);
  set_proj(tw, th);
  C3D_CullFace(GPU_CULL_NONE); C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
  int lastKind = -1;                                          /* 0 = textura, 1 = so cor */
  bool lastBlend = false; GLenum lbs = 0, lbd = 0;
  for (int i = 0; i < g_nc; i++) {
    const Cmd *c = &g_cmd[i];
=======
/* eye: -1 esquerdo, +1 direito, 0 sem 3D. A camada com profundidade (cenario > 0, HUD < 0) anda para o lado do olho; o fundo cresce um pouco
 * para nao abrir faixa vazia na borda (mesma conta do gles_stereo.c). */
static void set_proj(int tw, int th, float depth, float eye) {
  float s = fminf((float)tw / GAME_W, (float)th / GAME_H), vw = (float)tw / s, vh = (float)th / s;
  float ox = (vw - GAME_W) * 0.5f, oy = (vh - GAME_H) * 0.5f; C3D_Mtx m;
  float l = -ox, r = GAME_W + ox, b = GAME_H + oy, t = -oy;
  if (eye != 0.f && depth != 0.f) {
    float px = gles_stereo_strength() * fabsf(eye), z = depth > 0.f ? 1.f + depth * px / 480.f : 1.f, sh = px * 0.5f * depth * (eye > 0.f ? 1.f : -1.f);
    float cx = GAME_W * 0.5f, cy = GAME_H * 0.5f;
    l = cx + (l - cx - sh) / z; r = cx + (r - cx - sh) / z; b = cy + (b - cy) / z; t = cy + (t - cy) / z;
  }
  Mtx_OrthoTilt(&m, l, r, b, t, -1.f, 1.f, true);
  C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, g_uProj, &m);
}
static void replay(C3D_RenderTarget *t, int tw, int th, float eye) {
  C3D_RenderTargetClear(t, C3D_CLEAR_ALL, 0x000000FF, 0);
  C3D_FrameDrawOn(t);
  float lastD = 0.f; set_proj(tw, th, 0.f, eye);
  C3D_CullFace(GPU_CULL_NONE); C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
  bool first = true; int lastKind = -1;                                          /* 0 = textura, 1 = so cor */
  bool lastBlend = false; GLenum lbs = 0, lbd = 0;
  for (int i = 0; i < g_nc; i++) {
    const Cmd *c = &g_cmd[i]; if (!c->count) continue;
    if (eye != 0.f && c->depth != lastD) { lastD = c->depth; set_proj(tw, th, lastD, eye); }
>>>>>>> deec5fe (commit)
    int kind = c->tex ? 0 : 1;
    if (kind != lastKind) {
      C3D_TexEnv *e = C3D_GetTexEnv(0); C3D_TexEnvInit(e);
      if (kind == 0) { C3D_TexEnvSrc(e, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0); C3D_TexEnvFunc(e, C3D_Both, GPU_MODULATE); }
      else { C3D_TexEnvSrc(e, C3D_Both, GPU_PRIMARY_COLOR, 0, 0); C3D_TexEnvFunc(e, C3D_Both, GPU_REPLACE); }
      lastKind = kind;
    }
<<<<<<< HEAD
    if (i == 0 || c->blend != lastBlend || (c->blend && (c->bs != lbs || c->bd != lbd))) {
      if (c->blend) C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, bf(c->bs), bf(c->bd), bf(c->bs), bf(c->bd));
      else C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
      lastBlend = c->blend; lbs = c->bs; lbd = c->bd;
=======
    if (first || c->blend != lastBlend || (c->blend && (c->bs != lbs || c->bd != lbd))) {
      if (c->blend) C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, bf(c->bs), bf(c->bd), bf(c->bs), bf(c->bd));
      else C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
      first = false; lastBlend = c->blend; lbs = c->bs; lbd = c->bd;
>>>>>>> deec5fe (commit)
    }
    if (c->tex) {
      C3D_TexSetFilter(&c->tex->tex, c->lin ? GPU_LINEAR : GPU_NEAREST, c->lin ? GPU_LINEAR : GPU_NEAREST);
      C3D_TexSetWrap(&c->tex->tex, c->rep ? GPU_REPEAT : GPU_CLAMP_TO_EDGE, c->rep ? GPU_REPEAT : GPU_CLAMP_TO_EDGE);
      C3D_TexBind(0, &c->tex->tex);
    }
    C3D_DrawArrays(GPU_TRIANGLES, c->first, c->count);
  }
<<<<<<< HEAD
=======
  C3D_TexBind(0, NULL);                                       /* o citro3d guarda o ponteiro: nao pode sobrar um de textura apagada */
}
static void tex_release(C3Tex *t) { C3D_TexDelete(&t->tex); free(t); }
/* Libera as apagadas que a GPU ja terminou de ler. all = falta memoria: solta tambem as do quadro em gravacao (os comandos delas somem). */
static void dead_sweep(bool all) {
  for (C3Tex **pp = &g_dead; *pp; ) {
    C3Tex *t = *pp; if (!all && t->used == g_serial) { pp = &t->next; continue; }
    if (all) for (int i = 0; i < g_nc; i++) if (g_cmd[i].tex == t) { g_cmd[i].tex = NULL; g_cmd[i].count = 0; }
    *pp = t->next; tex_release(t);
  }
>>>>>>> deec5fe (commit)
}
static void b_end(void) {
  static unsigned frames; if (++frames % 600 == 0 && (g_dropV || g_dropC)) { Log_wf("C3D", "descartados: %u vertices, %u comandos", g_dropV, g_dropC); g_dropV = g_dropC = 0; }
  if (g_nv > 0) GSPGPU_FlushDataCache(g_vbo, (u32)(sizeof(GLVertex) * (size_t)g_nv));
<<<<<<< HEAD
  C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
  replay(g_top, 400, 240);
  if (g_botOn) { replay(g_bot, 320, 240); g_botDirty = true; }
  else if (g_botDirty) { C3D_RenderTargetClear(g_bot, C3D_CLEAR_ALL, 0x000000FF, 0); C3D_FrameDrawOn(g_bot); g_botDirty = false; }   /* apaga uma vez ao sair do menu */
  C3D_FrameEnd(0);
}
static void b_clear(uint32_t abgr, bool color, bool depth) { (void)abgr; (void)color; (void)depth; }   /* cada alvo e limpo (preto) ao reproduzir */
=======
  static bool fmt;                                             /* consoleInit ("Carregando...") deixa a tela de baixo em RGB565 sem buffer duplo; a copia da GPU e RGB8 */
  if (!fmt) { fmt = true; gfxSetScreenFormat(GFX_BOTTOM, GSP_BGR8_OES); gfxSetDoubleBuffering(GFX_BOTTOM, true); }
  C3D_FrameBegin(C3D_FRAME_SYNCDRAW);                          /* espera a GPU terminar o quadro anterior */
  dead_sweep(false);
  BufInfo_Init(&g_buf);
  BufInfo_Add(&g_buf, g_vbo, sizeof(GLVertex), 3, 0x021);      /* ordem no buffer: textura(attr1), cor(attr2), posicao(attr0) */
  C3D_SetBufInfo(&g_buf);
  float s3d = g_topR ? osGet3DSliderState() : 0.f;             /* controle deslizante do aparelho: em zero, um desenho so */
  replay(g_top, 400, 240, -s3d);
  if (s3d > 0.f) replay(g_topR, 400, 240, s3d);
  if (g_botOn) { replay(g_bot, 320, 240, 0.f); g_botDirty = true; }
  else if (g_botDirty) { C3D_RenderTargetClear(g_bot, C3D_CLEAR_ALL, 0x000000FF, 0); C3D_FrameDrawOn(g_bot); g_botDirty = false; }   /* apaga uma vez ao sair do menu */
  C3D_FrameEnd(0);
  g_serial++; g_vbi ^= 1; g_vbo = g_vbos[g_vbi]; g_nv = 0; g_nc = 0;
}
static void emit(C3Tex *tex, const GLVertex *a, const GLVertex *b, const GLVertex *c);
/* Cada alvo ja comeca preto: limpar = descartar o que foi gravado e, se a cor nao for preta, pintar a area do jogo (sem as barras). */
static void b_clear(uint32_t abgr, bool color, bool depth) {
  (void)depth; if (!color) return;
  g_nv = 0; g_nc = 0; if (!(abgr & 0xFFFFFFu)) return;
  GLVertex v[4]; memset(v, 0, sizeof v);
  for (int i = 0; i < 4; i++) { v[i].color = abgr | 0xFF000000u; v[i].x = (i & 1) ? GAME_W : 0; v[i].y = (i & 2) ? GAME_H : 0; }
  bool bl = g_blend; g_blend = false; emit(NULL, &v[0], &v[1], &v[2]); emit(NULL, &v[2], &v[1], &v[3]); g_blend = bl;
}
>>>>>>> deec5fe (commit)
static void b_scissor(bool en, int x, int y, int w, int h) { g_scOn = en; g_scx = x; g_scy = y; g_scw = w; g_sch = h; }
static void b_blend(bool en, GLenum s, GLenum d) { g_blend = en; g_bs = s; g_bd = d; }

/* ---------- texturas ---------- */
static inline u32 morton(u32 x, u32 y) { return (x & 1) | ((y & 1) << 1) | ((x & 2) << 1) | ((y & 2) << 2) | ((x & 4) << 2) | ((y & 4) << 3); }
static int pow2(int v) { int p = 8; while (p < v) p <<= 1; return p; }
static void *b_tex_create(const GLTexImage *img) {
  if (!img || (!img->data && !(img->idx && img->clut))) return NULL;   /* ABGR8888 ou CLUT8 (idx + paleta ABGR, gles_core compact) */
  int pw = pow2(img->pw), ph = pow2(img->ph);
  if (pw > 1024 || ph > 1024) return NULL;
  C3Tex *t = (C3Tex *)calloc(1, sizeof *t); if (!t) return NULL;
<<<<<<< HEAD
  if (!C3D_TexInit(&t->tex, (u16)pw, (u16)ph, GPU_RGBA4)) { free(t); return NULL; }
=======
  if (!C3D_TexInit(&t->tex, (u16)pw, (u16)ph, GPU_RGBA4)) { dead_sweep(true); if (!C3D_TexInit(&t->tex, (u16)pw, (u16)ph, GPU_RGBA4)) { free(t); return NULL; } }
>>>>>>> deec5fe (commit)
  u16 *tmp = (u16 *)malloc((size_t)pw * ph * 2);
  if (!tmp) { C3D_TexDelete(&t->tex); free(t); return NULL; }
  memset(tmp, 0, (size_t)pw * ph * 2);
  for (int ty = 0; ty < ph / 8; ty++) for (int tx = 0; tx < pw / 8; tx++) {
    u16 *tile = tmp + ((size_t)ty * (pw / 8) + tx) * 64;
    for (int py = 0; py < 8; py++) { int y = ty * 8 + py; if (y >= img->ph) break;
      for (int px = 0; px < 8; px++) { int x = tx * 8 + px; if (x >= img->pw) break;
        u32 c = img->data ? img->data[(size_t)y * img->pw + x] : img->clut[img->idx[(size_t)y * img->pw + x]];   /* ABGR8888 (R no byte baixo) */
        tile[morton((u32)px, (u32)py)] = (u16)(((c & 0xF0u) << 8) | ((c & 0xF000u) >> 4) | ((c & 0xF00000u) >> 16) | ((c >> 28) & 0xFu));   /* RGBA4444: R<<12 | G<<8 | B<<4 | A */
      } }
  }
  C3D_TexLoadImage(&t->tex, tmp, GPU_TEXFACE_2D, 0);
  free(tmp);
<<<<<<< HEAD
  return t;
}
static void b_tex_destroy(void *h) { C3Tex *t = (C3Tex *)h; if (!t) return; if (t == g_curTex) g_curTex = NULL; C3D_TexDelete(&t->tex); free(t); }
=======
  t->su = (float)img->pw / (float)pw; t->sv = (float)img->ph / (float)ph;
  return t;
}
static void b_tex_destroy(void *h) { C3Tex *t = (C3Tex *)h; if (!t) return; if (t == g_curTex) g_curTex = NULL;
  if (g_serial - t->used >= 2) tex_release(t); else { t->next = g_dead; g_dead = t; } }   /* usada neste quadro ou no que a GPU ainda desenha: espera */
>>>>>>> deec5fe (commit)
static void b_tex_bind(void *h, bool linear, bool repeat) { g_curTex = (C3Tex *)h; g_lin = linear; g_rep = repeat; }

/* ---------- desenho: tudo vira lista de triangulos, recortada pelo scissor ---------- */
static void emit(C3Tex *tex, const GLVertex *a, const GLVertex *b, const GLVertex *c) {
  if (g_nv + 3 > MAX_VERTS) { g_dropV += 3; return; }
  Cmd *last = g_nc ? &g_cmd[g_nc - 1] : NULL;
<<<<<<< HEAD
  if (!last || last->tex != tex || last->lin != g_lin || last->rep != g_rep || last->blend != g_blend || (g_blend && (last->bs != g_bs || last->bd != g_bd)) || last->first + last->count != g_nv) {
    if (g_nc >= MAX_CMDS) { g_dropC++; return; }
    last = &g_cmd[g_nc++]; last->tex = tex; last->lin = g_lin; last->rep = g_rep; last->blend = g_blend; last->bs = g_bs; last->bd = g_bd; last->first = g_nv; last->count = 0;
  }
  g_vbo[g_nv++] = *a; g_vbo[g_nv++] = *b; g_vbo[g_nv++] = *c; last->count += 3;
=======
  if (!last || last->tex != tex || last->lin != g_lin || last->rep != g_rep || last->blend != g_blend || (g_blend && (last->bs != g_bs || last->bd != g_bd)) || last->first + last->count != g_nv || last->depth != gles_stereo_depth()) {
    if (g_nc >= MAX_CMDS) { g_dropC++; return; }
    last = &g_cmd[g_nc++]; last->tex = tex; last->lin = g_lin; last->rep = g_rep; last->blend = g_blend; last->bs = g_bs; last->bd = g_bd; last->first = g_nv; last->count = 0; last->depth = gles_stereo_depth();
  }
  g_vbo[g_nv++] = *a; g_vbo[g_nv++] = *b; g_vbo[g_nv++] = *c; last->count += 3;
  /* No PICA200 a 1a linha da textura fica em v = 1 (no GU/GL do jogo, em v = 0): sem inverter, cada sprite sai de ponta-cabeca. */
  if (tex) { tex->used = g_serial; for (int k = 1; k <= 3; k++) { g_vbo[g_nv - k].u *= tex->su; g_vbo[g_nv - k].v = 1.f - g_vbo[g_nv - k].v * tex->sv; } }
>>>>>>> deec5fe (commit)
}
static GLVertex lerp(const GLVertex *a, const GLVertex *b, float t) {
  GLVertex o; o.x = a->x + (b->x - a->x) * t; o.y = a->y + (b->y - a->y) * t; o.z = a->z + (b->z - a->z) * t; o.u = a->u + (b->u - a->u) * t; o.v = a->v + (b->v - a->v) * t;
  uint32_t c = 0; for (int s = 0; s < 32; s += 8) { float ca = (float)((a->color >> s) & 0xFF), cb = (float)((b->color >> s) & 0xFF); c |= (uint32_t)(ca + (cb - ca) * t + .5f) << s; }
  o.color = c; return o;
}
/* Sutherland-Hodgman contra um semiplano: eixo 0 = x, 1 = y; sinal +1 mantem v >= lim, -1 mantem v <= lim. */
static int clip_plane(const GLVertex *in, int n, GLVertex *out, int axis, float lim, int sign) {
  int m = 0;
  for (int i = 0; i < n; i++) {
    const GLVertex *p = &in[i], *q = &in[(i + 1) % n];
    float dp = ((axis ? p->y : p->x) - lim) * (float)sign, dq = ((axis ? q->y : q->x) - lim) * (float)sign;
    if (dp >= 0) out[m++] = *p;
    if ((dp >= 0) != (dq >= 0)) out[m++] = lerp(p, q, dp / (dp - dq));
  }
  return m;
}
static void tri(C3Tex *tex, const GLVertex *a, const GLVertex *b, const GLVertex *c) {
  if (!g_scOn || (g_scx <= 0 && g_scy <= 0 && g_scw >= GAME_W && g_sch >= GAME_H)) { emit(tex, a, b, c); return; }
  GLVertex p0[3] = { *a, *b, *c }, p1[12], p2[12];
  int n = clip_plane(p0, 3, p1, 0, (float)g_scx, 1);
  n = clip_plane(p1, n, p2, 0, (float)(g_scx + g_scw), -1);
  n = clip_plane(p2, n, p1, 1, (float)g_scy, 1);
  n = clip_plane(p1, n, p2, 1, (float)(g_scy + g_sch), -1);
  for (int i = 1; i + 1 < n; i++) emit(tex, &p2[0], &p2[i], &p2[i + 1]);
}
static void b_draw(GLenum mode, const GLVertex *v, int n, bool textured) {
  if (!v || n < 3) return;                                    /* pontos e linhas: a GPU do 3DS nao tem; o jogo quase nao usa */
  C3Tex *tex = textured ? g_curTex : NULL;
  if (textured && !tex) return;
  switch (mode) {
    case GL_TRIANGLES: for (int i = 0; i + 2 < n; i += 3) tri(tex, &v[i], &v[i + 1], &v[i + 2]); break;
    case GL_TRIANGLE_STRIP: for (int i = 0; i + 2 < n; i++) tri(tex, &v[i], &v[i + 1 + (i & 1)], &v[i + 2 - (i & 1)]); break;
    case GL_TRIANGLE_FAN: for (int i = 1; i + 1 < n; i++) tri(tex, &v[0], &v[i], &v[i + 1]); break;
    default: break;
  }
}
/* compact = true: o gles_core recorta e quantiza (CLUT8); aqui a paleta vira RGBA4444 na criacao (o PICA200 nao tem textura com paleta).
 * Com isso o cache de texturas (TCB_TEXCACHE_KB) guarda as paginas de sprite comprimidas e so as recentes ocupam memoria linear. */
static const GLBackend B = { b_init, b_shutdown, b_begin, b_end, b_clear, b_scissor, b_blend, b_tex_create, b_tex_destroy, b_tex_bind, b_draw, true, NULL };
const GLBackend *gles_backend_c3d(void) { return &B; }
#else
const GLBackend *gles_backend_c3d(void) { return NULL; }
void gles_c3d_set_bottom(bool on) { (void)on; }
#endif
