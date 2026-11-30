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

static void draw_overlay(void) { if (g_video) GameVideo_draw(g_video); }

/* Uma vez por quadro, antes de GLES_endFrame. */
void TCB_video_frame(void) {
  if (!g_video) return;
  GameVideo_update(g_video, now_ms());
#ifdef __PSP__
  gles_psp_set_overlay(GameVideo_active(g_video) ? draw_overlay : NULL);
#else
  (void)draw_overlay;                    /* PC: sem decodificador de AVC (so as regras/tempos rodam) */
#endif
}
