/* nds_main.c - ponto de entrada do Nintendo DS / DSi. O jogo desenha em 480x272 pelo backend do motor 3D do DS
 * (gles_nds.c + nds_hw.c): o motor escala para a tela de cima (256x145, centralizado) e as texturas ficam na VRAM.
 * Entrada: teclas e toque (tela de cima). Dados: sd:/TapBattle/assets + font.ttf (cartao DSi / flashcard;
 * no melonDS use uma pasta FAT). A tela de baixo mostra o console de diagnostico. */
#include <stdio.h>
#include "android_psp.h"
#include "game_boot.h"
#include "android_media.h"
#include "gles_backend.h"
#include "nds_glue.h"
#include "nds_hw.h"

extern unsigned g_hostPadExtra;                      /* platform_host.c: botoes do host (AP_PAD_*) somados aos do teclado */

static unsigned map_keys(unsigned k) {
  unsigned m = 0;
  if (k & 1) m |= AP_PAD_UP; if (k & 2) m |= AP_PAD_DOWN; if (k & 4) m |= AP_PAD_LEFT; if (k & 8) m |= AP_PAD_RIGHT;
  if (k & 16) m |= AP_PAD_CIRCLE; if (k & 32) m |= AP_PAD_CROSS; if (k & 64) m |= AP_PAD_TRIANGLE; if (k & 128) m |= AP_PAD_SQUARE;
  if (k & 256) m |= AP_PAD_L; if (k & 512) m |= AP_PAD_R; if (k & 1024) m |= AP_PAD_START; if (k & 2048) m |= AP_PAD_SELECT;
  return m;
}

static void fill_audio(short *dst, int frames) { Audio_render((int16_t *)dst, frames); }
static void hp(const char *w) { char b[80]; snprintf(b, sizeof b, "heap usado %s: %d KB", w, (int)(ap_plat_heap_used() >> 10)); ap_plat_log(LOG_WARN, "nds", b); }

static void dump_big(void) {
  for (int i = 0; i < nds_big_n; i++) { char b[80]; snprintf(b, sizeof b, "BIG %u KB lr=%08x", nds_big_sz[i] >> 10, nds_big_lr[i]); ap_plat_log(LOG_WARN, "nds", b); }
}

int main(void) {
  nds_video_init();
  nds_print("Tap Battle (NDS)\n");
  const char *root = "sd:/TapBattle";
  nds_fat_init(); nds_probe_fat();
  if (nds_fat_has_data()) root = "sd:/TapBattle";                /* DSi: cartao SD */
  else if (nds_nitro_init()) root = "nitro:";                                /* DS: dados dentro da ROM (make DATA=...) */
  else nds_print("sem dados em sd:/TapBattle\n");
  nds_print(root); nds_print("\ninit...\n");
  hp("antes do init");
  g_gl_backend = gles_backend_nds();
  bool ok = AndroidPSP_init(); hp("apos init"); nds_print("boot...\n");
  bool bok = ok && TCB_boot(root); dump_big();
  if (!bok) { nds_print("falha no boot (dados em sd:/TapBattle?)\n"); while (nds_running()) nds_vblank(); return 1; }
  nds_print("rodando\n");
#ifndef NDS_NOAUDIO
  nds_audio_init(16000, fill_audio);
#endif
  int fr = 0;
  while (nds_running()) {
    if ((fr & 15) == 0) { char cb[40]; snprintf(cb, sizeof cb, "[0;0Hq %d heap %dKB   ", fr, (int)(ap_plat_heap_used() >> 10)); nds_print(cb); }
    if (fr == 0 || ++fr == 300) { int big; int tot = nds_probe_heap(&big); char b[96]; snprintf(b, sizeof b, "heap livre: %d KB (64K), maior %d KB, heap=%08x..%08x blocos %08x..%08x (quadro %d)", tot, big, nds_heap_start(), nds_heap_end(), nds_first_ptr, nds_last_ptr, fr); ap_plat_log(LOG_WARN, "nds", b); fr++; }
    int ts, tx = 0, ty = 0; unsigned k = nds_keys(&ts, &tx, &ty);
    g_hostPadExtra = map_keys(k);
    if (ts == 1) TCB_touch(0, tx * 480.f / 256.f, (ty - NDS_VIEW_Y) * 272.f / NDS_VIEW_H);
    else if (ts == 2) TCB_touch(2, tx * 480.f / 256.f, (ty - NDS_VIEW_Y) * 272.f / NDS_VIEW_H);
    else if (ts == 3) TCB_touch(1, 0.f, 0.f);
    fr++;
    if (fr < 40 || (fr % 120) == 0) { char lb[96]; snprintf(lb, sizeof lb, "quadro %d, %u ms, heap %d KB, VRAM de textura %d KB", fr, (unsigned)ap_plat_ticks_ms(), (int)(ap_plat_heap_used() >> 10), nds_hw_tex_vram_bytes() >> 10); ap_plat_log(LOG_WARN, "nds", lb); }
    TCB_frame(false);
#ifndef NDS_NOAUDIO
    nds_audio_update();
#endif
    nds_vblank();
  }
  return 0;
}
