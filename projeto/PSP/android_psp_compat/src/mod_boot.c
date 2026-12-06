/* mod_boot.c - tela do carregador de mods (java/ModLoader.java), mostrada antes de o jogo carregar.
 * ModLoader_show monta a tela com a mesma UI dos dialogos do jogo (UiOverlay) e levanta ModLoader_chosen quando o jogador escolhe;
 * sem a pasta Mods/ ela ja volta com ModLoader_chosen = true e nada muda. Cada plataforma chama tcb_mod_frame() ate a escolha:
 * game_boot.c (SDL e demais) por dentro do TCB_frame, game_main.c (PSP) num laco proprio. */
#include "android_psp.h"
#include "j2c_all.h"
#include "gles_soft.h"
#include "mod_boot.h"

/* Comeca o carregador. true = a escolha ja esta feita (sem mods); false = tela aberta, chame tcb_mod_frame() a cada quadro. */
bool tcb_mod_begin(Context *ctx) {
  ModLoader_show(ctx, NULL);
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
  return ModLoader_chosen;
}
