#include "android_psp.h"
#include "bgm.h"
#include "game_video.h"
#include <stdio.h>
#include <string.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; fprintf(stderr, "FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)
static Bgm *g_bgm; static int hookCalls, hookSecs;
static void hook(void *ctx, int secs, uint32_t now) { (void)ctx; hookCalls++; hookSecs = secs; Bgm_stopForVideo(g_bgm, secs, now); }

int main(int argc, char **argv) {
  if (argc < 2) { printf("(arquivo de audio nao informado: pulando)\n"); return 0; }
  char path[300]; snprintf(path, sizeof path, "%s/005.ogg", argv[1]);
  g_bgm = Bgm_new();
  CHECK(Bgm_play(g_bgm, path, true) && Bgm_isPlaying(g_bgm));
  /* MPControl(2) com BGM tocando: so pausa (nada agendado, como no Java) */
  Bgm_control(g_bgm, 2, 1000);
  CHECK(!Bgm_isPlaying(g_bgm));
  Bgm_update(g_bgm, 5000); CHECK(!Bgm_isPlaying(g_bgm));
  /* MPControl(2) com BGM parado: agenda o start para 2 s depois */
  Bgm_control(g_bgm, 2, 6000);
  Bgm_update(g_bgm, 7999); CHECK(!Bgm_isPlaying(g_bgm));
  Bgm_update(g_bgm, 8000); CHECK(Bgm_isPlaying(g_bgm));
  /* video com STOPBGM:1 dispara o gancho: BGM pausa e volta em TIME s */
  GameVideo *gv = GameVideo_new("/nao/existe/");
  GameVideo_setBgmHook(gv, hook, NULL);
  GameVideo_loadText(gv, "SEPV: 30 PLAYER: -1 CPU: -1 BACKNO: -1 VIDEO: x.mp4 TIME: 4 PAUSE: 0 STOPBGM: 1\n");
  GvState st = { 0, 1, 3 };
  GameVideo_beginSE(gv, 30, 5000);
  CHECK(hookCalls == 1 && hookSecs == 4 && !Bgm_isPlaying(g_bgm));
  Bgm_update(g_bgm, 8999); CHECK(!Bgm_isPlaying(g_bgm));
  Bgm_update(g_bgm, 9000); CHECK(Bgm_isPlaying(g_bgm));
  GameVideo_free(gv);
  Bgm_free(g_bgm);
  printf("%d verificacoes, %d falhas\n", checks, fails);
  return fails ? 1 : 0;
}
