/* tcb_video.c - liga o jogo traduzido ao player de video da camada (game_video.c + video_psp.c).
 *
 * Java: Video.Video(se) / Video.VideoBG(bgm) / Video.VideoBGSE(bgm, se) abriam um VideoView por cima do jogo
 * conforme as regras de Config/Video.dac. Aqui os overrides de Video.c (Tools/overrides/Video.c) chamam
 * TCB_video_trigger*, e o laco principal chama TCB_video_frame() a cada quadro (atualiza e desenha por cima).
 *
 * Diferenca consciente: o Java bloqueava a thread do jogo (while (Video.pausegm) sleep) enquanto o video tocava na
 * thread de interface. Aqui ha uma thread so: o video avanca no proprio quadro e o jogo nao fica travado. */
#include <stdlib.h>
#include <string.h>
#include "android_psp.h"
#include "j2c_all.h"
#include "game_video.h"
#include "gles_backend.h"
<<<<<<< HEAD
=======
#include "tcb_camera.h"
>>>>>>> deec5fe (commit)
#ifndef __PSP__
#include "gles_soft.h"
#endif

static GameVideo *g_video;
static bool g_tried;

static GameVideo *video(void) {
  if (g_video || g_tried) return g_video;
  g_tried = true;
  const char *files = Context_getFilesDir(Utility_activ);
  if (!files) return NULL;
  char base[600], dac[700];
  snprintf(base, sizeof base, "%s/", files);
  snprintf(dac, sizeof dac, "%sConfig/Video.dac", base);
  g_video = GameVideo_new(base);
  if (g_video && !GameVideo_loadFile(g_video, dac)) { GameVideo_free(g_video); g_video = NULL; }   /* sem Video.dac: sem videos */
  if (g_video) Log_ef("video", "Video.dac: %d regras", GameVideo_rules(g_video));
  return g_video;
}

static GvState state(void) {
  GvState s = { -1, -1, -1 };
  if (TCBManajer_PlayerType && J2C_ALEN(TCBManajer_PlayerType) >= 2) { s.player0 = TCBManajer_PlayerType[0]; s.player1 = TCBManajer_PlayerType[1]; }
  s.backNo = TCBManajer_iBackNo;
  return s;
}

static uint32_t now_ms(void) { return (uint32_t)SystemClock_uptimeMillis(); }

void TCB_video_triggerSE(int se) { GameVideo *g = video(); if (g) { GvState s = state(); GameVideo_triggerSE(g, se, &s, now_ms()); } }
void TCB_video_triggerBG(const char *bgm) { GameVideo *g = video(); if (g && bgm) { GvState s = state(); GameVideo_triggerBG(g, bgm, &s, now_ms()); } }
void TCB_video_triggerBGSE(const char *bgm, int se) { GameVideo *g = video(); if (g && bgm) { GvState s = state(); GameVideo_triggerBGSE(g, bgm, se, &s, now_ms()); } }

#include "video_player.h"
static void draw_overlay(void) {
  if (g_video) GameVideo_draw(g_video);
  const VideoPlayer *vs[8]; int n = VideoView_players(vs, 8);          /* VideoView do Story/Extra mode */
  for (int i = 0; i < n; i++) VideoPlayer_draw(vs[i]);
}

/* Uma vez por quadro, antes de GLES_endFrame. */
void TCB_video_frame(void) {
<<<<<<< HEAD
=======
  tcb_camera_frame();                                                  /* camera no cenario e opcoes de VR */
>>>>>>> deec5fe (commit)
  VideoView_tick(now_ms());                                            /* VideoView (Story/Extra mode) */
  const VideoPlayer *vs[8]; int nvv = VideoView_players(vs, 8);
  bool gv = g_video && (GameVideo_update(g_video, now_ms()), GameVideo_active(g_video));
#ifdef __PSP__
  gles_psp_set_overlay((gv || nvv) ? draw_overlay : NULL);
#else
  /* SDL: o decodificador (FFmpeg) entrega um quadro ABGR 480x272; vai direto para o framebuffer do rasterizador */
  for (int i = 0; i < nvv; i++) {
    int w = 0, h = 0; const uint32_t *px = VideoPlayer_rgba(vs[i], &w, &h);
    if (px && g_gl_backend && g_gl_backend->blit) g_gl_backend->blit(px, w, h);          /* soft: pixels do framebuffer; GPU: textura em tela cheia */
  }
  (void)draw_overlay;
#endif
}
