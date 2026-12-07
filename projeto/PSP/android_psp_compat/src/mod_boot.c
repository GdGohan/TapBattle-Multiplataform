/* mod_boot.c - tela do carregador de mods (java/ModLoader.java), mostrada antes de o jogo carregar.
 * ModLoader_show monta a tela com a mesma UI dos dialogos do jogo (UiOverlay) e levanta ModLoader_chosen quando o jogador escolhe;
 * sem a pasta Mods/ ela ja volta com ModLoader_chosen = true e nada muda. Cada plataforma chama tcb_mod_frame() ate a escolha:
 * game_boot.c (SDL e demais) por dentro do TCB_frame, game_main.c (PSP) num laco proprio. */
#include "android_psp.h"
#include "j2c_all.h"
#include "gles_soft.h"
#include "mod_boot.h"
#include <stdio.h>
#include <string.h>

/* Fonte do mod: font.ttf|.ttc|.otf na raiz do mod (ao lado de assets/ e mod.ini) ou dentro de assets/. Sem ela fica a do jogo. */
static void tcb_mod_font(void) {
  if (!ModLoader_dir) return;
  char d[600]; snprintf(d, sizeof d, "%s", ModLoader_dir->path);
  size_t n = strlen(d);
  if (n > 7 && !strcmp(d + n - 7, "/assets")) d[n - 7] = 0;          /* raiz do mod */
  static const char *const names[] = { "font.ttf", "font.ttc", "font.otf", "assets/font.ttf", "assets/font.ttc", "assets/font.otf" };
  for (unsigned i = 0; i < sizeof names / sizeof names[0]; i++) {
    char t[700]; snprintf(t, sizeof t, "%s/%s", d, names[i]);
    FILE *f = fopen(t, "rb"); if (!f) continue;
    fclose(f); Typeface_loadDefaultFrom(d); return;
  }
}

/* Comeca o carregador. true = a escolha ja esta feita (sem mods); false = tela aberta, chame tcb_mod_frame() a cada quadro. */
bool tcb_mod_begin(Context *ctx) {
  { const char *forced = getenv("TCB_MOD");       /* testes/atalhos: escolhe o mod pela pasta (vazio = jogo base), sem a tela */
    if (forced) { ModLoader_activate(ctx, forced); ModLoader_chosen = true; tcb_mod_font(); return true; } }
  ModLoader_show(ctx, NULL);
  if (ModLoader_chosen) tcb_mod_font();
  return ModLoader_chosen;
}

/* Um quadro so da tela de mods (entrada, UI, apresentacao). true quando o jogador escolheu. */
bool tcb_mod_frame(InputDispatcher *in, int w, int h) {
  in->touchEmulation = false;           /* tela de UI: so setas/botoes e o mouse/toque reais */
  Input_poll(in);
  Looper_loopOnce();
  GLES_beginFrame();
  UiOverlay_draw(in->cx, in->cy, (float)h / 272.f, w, h, false);
  GLES_endFrame();
  J2C_str_frame_end();
  if (ModLoader_chosen) tcb_mod_font();
  return ModLoader_chosen;
}
