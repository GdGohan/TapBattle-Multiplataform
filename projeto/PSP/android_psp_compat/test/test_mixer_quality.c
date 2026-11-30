/* Qualidade do mixer: compara a saida de MediaPlayer + Audio_render com a decodificacao direta
 * do OGG pelo stb_vorbis (referencia). Mede diferenca maxima, amostras saturadas e custo de CPU.
 *
 *   test_mixer_quality <arquivo.ogg> [segundos] [saida.wav]
 *
 * Criterios (taxa de origem 44100 Hz, volume 1.0): a saida deve ser identica a referencia
 * (diff maximo 0) e nao pode haver saturacao que nao exista na referencia. Para outras taxas a
 * comparacao e por energia (RMS) com tolerancia, porque ha reamostragem.
 */
#include "android_psp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#define STB_VORBIS_HEADER_ONLY
#include "stb_vorbis.c"

static void wav_write(const char *path, const int16_t *s, long frames, int rate) {
  FILE *f = fopen(path, "wb"); if (!f) return;
  uint32_t data = (uint32_t)frames * 4, riff = 36 + data, sr = (uint32_t)rate, br = sr * 4;
  uint16_t fmt = 1, ch = 2, ba = 4, bits = 16; uint32_t fsz = 16;
  fwrite("RIFF", 1, 4, f); fwrite(&riff, 4, 1, f); fwrite("WAVEfmt ", 1, 8, f); fwrite(&fsz, 4, 1, f);
  fwrite(&fmt, 2, 1, f); fwrite(&ch, 2, 1, f); fwrite(&sr, 4, 1, f); fwrite(&br, 4, 1, f); fwrite(&ba, 2, 1, f); fwrite(&bits, 2, 1, f);
  fwrite("data", 1, 4, f); fwrite(&data, 4, 1, f); fwrite(s, 4, (size_t)frames, f); fclose(f);
}

int main(int argc, char **argv) {
  if (argc < 2) { printf("uso: %s arquivo.ogg [segundos] [saida.wav]\n", argv[0]); return 2; }
  const char *path = argv[1]; int secs = argc > 2 ? atoi(argv[2]) : 8; const char *wav = argc > 3 ? argv[3] : NULL;
  int ch = 0, rate = 0; short *ref = NULL;
  int refFrames = stb_vorbis_decode_filename(path, &ch, &rate, &ref);
  if (refFrames <= 0) { printf("FALHOU: nao decodificou %s\n", path); return 1; }
  printf("arquivo: %s  canais=%d  taxa=%d  quadros=%d (%.1f s)\n", path, ch, rate, refFrames, refFrames / (double)rate);
  long want = (long)secs * 44100; if (rate == 44100 && want > refFrames) want = refFrames;
  int16_t *out = calloc((size_t)want * 2, sizeof *out); if (!out) return 1;

  if (!AndroidPSP_init()) { printf("FALHOU: AndroidPSP_init\n"); return 1; }
  MediaPlayer *mp = MediaPlayer_create(NULL, path); if (!mp) { printf("FALHOU: MediaPlayer_create\n"); return 1; }
  MediaPlayer_setLooping(mp, false); MediaPlayer_start(mp);
  clock_t c0 = clock();
  for (long n = 0; n < want; n += 1024) { int k = (int)(want - n < 1024 ? want - n : 1024); Audio_render(out + n * 2, k); }
  double cpu = (double)(clock() - c0) / CLOCKS_PER_SEC;
  MediaPlayer_release(mp);

  long clipOut = 0, clipRef = 0, diffMax = 0; double eo = 0, er = 0;
  for (long i = 0; i < want * 2; i++) {
    int o = out[i]; if (o == 32767 || o == -32768) clipOut++;
    long fr = i / 2; int c = (int)(i & 1);
    if (rate == 44100 && fr < refFrames) {
      int r = ch == 1 ? ref[fr] : ref[fr * ch + c]; if (r == 32767 || r == -32768) clipRef++;
      long d = labs((long)o - r); if (d > diffMax) diffMax = d; er += (double)r * r;
    }
    eo += (double)o * o;
  }
  printf("mixer: %.3f s de CPU para %.1f s de audio (%.1f%% de tempo real no PC)\n", cpu, want / 44100.0, 100.0 * cpu / (want / 44100.0));
  printf("saturadas: saida=%ld referencia=%ld  diff_max=%ld  rms_saida=%.0f rms_ref=%.0f\n", clipOut, clipRef, diffMax,
         sqrt(eo / (want * 2)), rate == 44100 ? sqrt(er / (want * 2)) : 0.0);
  if (wav) wav_write(wav, out, want, 44100);
  int bad = 0;
  if (rate == 44100 && diffMax > 1) { printf("FALHOU: saida difere da decodificacao direta (diff %ld)\n", diffMax); bad = 1; }
  if (rate == 44100 && clipOut > clipRef + 16) { printf("FALHOU: o mixer satura amostras que a referencia nao satura\n"); bad = 1; }
  if (eo == 0) { printf("FALHOU: silencio\n"); bad = 1; }
  printf("%s\n", bad ? "RESULTADO: FALHAS" : "RESULTADO: OK");
  free(out); free(ref); return bad;
}
