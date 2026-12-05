/* Som do 3DS: a libctru le o firmware do DSP em sdmc:/3ds/dspfirm.cdc. Sem ele o jogo fica mudo.
 * No console o arquivo vem do app DSP1. No emulador (Citra, Azahar) o conteudo nao importa: criamos um provisorio so enquanto o audio abre. */
#include <3ds.h>
#include <stdio.h>

static const char *FIRM = "sdmc:/3ds/dspfirm.cdc";
static int g_temp;

void ctr_dsp_begin(void) {
  FILE *f = fopen(FIRM, "rb");
  if (f) { fclose(f); return; }
  s64 emu = 0;
  if (R_FAILED(svcGetSystemInfo(&emu, 0x20000, 0)) || emu != 1) {   /* 0x20000 so existe no emulador */
    fprintf(stderr, "[audio] falta sdmc:/3ds/dspfirm.cdc (rode o app DSP1): sem som\n"); return;
  }
  f = fopen(FIRM, "wb"); if (!f) return;
  static const char zero[512]; for (int i = 0; i < 96; i++) fwrite(zero, 1, sizeof zero, f);
  fclose(f); g_temp = 1;
}
void ctr_dsp_end(void) { if (g_temp) remove(FIRM); g_temp = 0; }
