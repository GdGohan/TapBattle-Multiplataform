#include "android_psp.h"
#include "game_video.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; fprintf(stderr, "FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static const char *DAC =
  "SEPV: 5 PLAYER: 0 CPU: 1 BACKNO: 3 VIDEO: 005.mp4 TIME: 2 PAUSE: 0\n"
  "BGPV: menu PLAYER: -1 CPU: -1 BACKNO: -1 VIDEO: 005.mp4 TIME: 3 PAUSE: 0\n"
  "BGPV: bgm1 SEPV: 7 PLAYER: 0 CPU: 1 BACKNO: -1 VIDEO: 005.mp4 TIME: 1 PAUSE: 3\n"
  "SEPV: 9 PLAYER: 0 CPU: 1 BACKNO: 3 VIDEO: naoexiste.mp4 TIME: 1 PAUSE: 1\n"
  "SEPV: 11 PLAYER: -1 CPU: -1 BACKNO: -1 VIDEO: 005.mp4 TIME: 4 PAUSE: 2\n"
  "SEPV: 12 VIDEO: 005.mp4 TIME: 1 PAUSE: 1\n"     /* sem PLAYER: a chave SE nao casa */
  "SEPV: 13 PLAYER: 0 CPU: 1 VIDEO: 005.mp4 TIME: 1 PAUSE: 0\n"  /* sem BACKNO: nao casa */
  "SEPV: 21 PLAYER: -1 CPU: -1 BACKNO: -1 VIDEO: 005.mp4 TIME: 2 PAUSE: 1\n";

static bool copyf(const char *from, const char *to) {
  FILE *a = fopen(from, "rb"), *b = fopen(to, "wb"); if (!a || !b) { if (a) fclose(a); if (b) fclose(b); return false; }
  char buf[65536]; size_t n; while ((n = fread(buf, 1, sizeof buf, a)) > 0) fwrite(buf, 1, n, b);
  fclose(a); fclose(b); return true;
}
static GameVideo *fresh(const char *base) { GameVideo *g = GameVideo_new(base); GameVideo_loadText(g, DAC); return g; }

int main(int argc, char **argv) {
  if (argc < 2) { printf("(pasta com 005.pmf/.mask/.ogg nao informada: pulando)\n"); return 0; }
  char dir[] = "/tmp/gvtest_XXXXXX";
  if (!mkdtemp(dir)) return 1;
  const char *names[] = { "005.pmf", "005.mask", "005.ogg" };
  char src[300], dst[300];
  for (int i = 0; i < 3; i++) { snprintf(src, sizeof src, "%s/%s", argv[1], names[i]); snprintf(dst, sizeof dst, "%s/%s", dir, names[i]); CHECK(copyf(src, dst)); }
  char base[300]; snprintf(base, sizeof base, "%s/", dir);
  GvState st = { 0, 1, 3 };

  /* overlay PAUSE 0: abre, prazo 2 s, nao mexe em dialogisshow */
  GameVideo *g = fresh(base);
  CHECK(GameVideo_loadText(g, DAC) && GameVideo_rules(g) == 8);
  CHECK(GameVideo_triggerSE(g, 5, &st, 0) == 1 && GameVideo_active(g) && !GameVideo_dialogIsShown(g));
  GameVideo_update(g, 1000); CHECK(GameVideo_active(g));
  GameVideo_update(g, 2000); CHECK(!GameVideo_active(g));
  GameVideo_free(g);

  /* estado que nao casa: nada abre e nada muda */
  g = fresh(base); GvState other = { 1, 1, 3 };
  CHECK(GameVideo_triggerSE(g, 5, &other, 0) == 0 && !GameVideo_active(g) && !GameVideo_dialogIsShown(g));
  GameVideo_free(g);

  /* arquivo ausente: nao abre e nao bloqueia (dialogisshow nunca sobe) */
  g = fresh(base);
  CHECK(GameVideo_triggerSE(g, 9, &st, 0) == 0 && !GameVideo_active(g) && !GameVideo_dialogIsShown(g));
  CHECK(GameVideo_beginSE(g, 9, 0) && GameVideo_canPlay(g));
  GameVideo_free(g);

  /* sem PLAYER ou sem BACKNO: nao casa */
  g = fresh(base);
  CHECK(GameVideo_triggerSE(g, 12, &st, 0) == 0 && GameVideo_triggerSE(g, 13, &st, 0) == 0);
  GameVideo_free(g);

  /* PAUSE 2: toque para o video fecha */
  g = fresh(base);
  CHECK(GameVideo_triggerSE(g, 11, &st, 0) == 1);
  GameVideo_tap(g); CHECK(!GameVideo_active(g));
  GameVideo_free(g);

  /* fundo: BGPV menu, PAUSE 0 */
  g = fresh(base);
  CHECK(GameVideo_triggerBG(g, "menu", &st, 0) == 1 && GameVideo_active(g));
  GameVideo_free(g);

  /* fundo + SE, PAUSE 3: abre com diálogo; toque fecha e limpa dialogisshow */
  g = fresh(base);
  CHECK(GameVideo_triggerBGSE(g, "bgm1", 7, &st, 0) == 1);
  CHECK(GameVideo_dialogIsShown(g) && GameVideo_active(g));
  GameVideo_tap(g);
  CHECK(!GameVideo_active(g) && !GameVideo_dialogIsShown(g));
  GameVideo_free(g);

  /* cadeia de pausa de SE (PAUSE 1 com video real, TIME 2 s):
   * 1) antes de tocar, o portao ainda deixa passar; 2) o video sobe e o portao segura; 3) VideoTimeFS libera */
  g = fresh(base);
  CHECK(GameVideo_beginSE(g, 21, 0) == true);               /* ainda sem diálogo: deixa passar */
  CHECK(GameVideo_triggerSE(g, 21, &st, 0) == 1 && GameVideo_dialogIsShown(g));
  CHECK(GameVideo_canPlay(g) == false);                    /* segurando: pausegm + dialogisshow */
  GameVideo_update(g, 1000); CHECK(GameVideo_canPlay(g) == false);
  GameVideo_update(g, 2000);                               /* prazo de VideoTimeFS (armado em t=0) */
  CHECK(!GameVideo_pauseGm(g) && !GameVideo_dialogIsShown(g));
  CHECK(GameVideo_canPlay(g) == true);
  GameVideo_free(g);

  /* PAUSE 2: nao liga pausegm (so 1 e 3 ligam) */
  g = fresh(base);
  CHECK(GameVideo_beginSE(g, 11, 0) == true && !GameVideo_pauseGm(g));
  GameVideo_free(g);

  /* PAUSE invalido nao abre */
  g = GameVideo_new(base);
  GameVideo_loadText(g, "SEPV: 20 PLAYER: 0 CPU: 1 BACKNO: 3 VIDEO: 005.mp4 TIME: 1 PAUSE: 9\n");
  CHECK(GameVideo_triggerSE(g, 20, &st, 0) == 0 && !GameVideo_active(g));
  GameVideo_free(g);

  /* composicoes: afterSE(21) abre o video do SE; afterBG("menu") abre o de fundo */
  g = fresh(base);
  CHECK(GameVideo_afterSE(g, 21, NULL, &st, 0) == 1 && GameVideo_dialogIsShown(g));
  GameVideo_free(g);
  g = fresh(base);
  CHECK(GameVideo_afterBG(g, "menu", 5, &st, 0) == 1 && GameVideo_active(g));
  GameVideo_free(g);

  for (int i = 0; i < 3; i++) { snprintf(dst, sizeof dst, "%s/%s", dir, names[i]); unlink(dst); }
  rmdir(dir);
  printf("%d verificacoes, %d falhas\n", checks, fails);
  return fails ? 1 : 0;
}
