/* Vozes dos personagens, ponta a ponta com o codigo TRADUZIDO do jogo:
 *   SoundEffect_loadAudioTrack (WAV do .pac) -> SoundEffect_playAudio -> threads audioThread_run ->
 *   SoundEffect_playVoice -> AudioTrack -> mixer.
 * Com assets: usa uma voz real de char00.pac (primeiro WAV encontrado). Sem assets: WAV sintetico.
 *
 *   test_voice [pasta_assets]
 */
#include "j2c_all.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static int8_t *wav_synth(int rate, int frames) {
  int data = frames * 2, total = 44 + data;
  int8_t *b = J2C_NEWARR(int8_t, total); uint8_t *u = (uint8_t *)b;
  memcpy(u, "RIFF", 4); u[4] = (uint8_t)(total - 8); u[5] = (uint8_t)((total - 8) >> 8); u[6] = (uint8_t)((total - 8) >> 16); u[7] = 0;
  memcpy(u + 8, "WAVEfmt ", 8); u[16] = 16; u[20] = 1; u[22] = 1;
  u[24] = (uint8_t)rate; u[25] = (uint8_t)(rate >> 8); u[26] = (uint8_t)(rate >> 16);
  int br = rate * 2; u[28] = (uint8_t)br; u[29] = (uint8_t)(br >> 8); u[30] = (uint8_t)(br >> 16); u[32] = 2; u[34] = 16;
  memcpy(u + 36, "data", 4); u[40] = (uint8_t)data; u[41] = (uint8_t)(data >> 8); u[42] = (uint8_t)(data >> 16);
  for (int i = 0; i < frames; i++) { int16_t s = (int16_t)(10000 * sin(2 * 3.14159265 * 330 * i / (double)rate)); u[44 + i * 2] = (uint8_t)s; u[45 + i * 2] = (uint8_t)(s >> 8); }
  return b;
}

/* Primeiro WAV PCM de um .pac (as vozes ficam soltas, com cabecalho RIFF valido). */
static int8_t *wav_from_pac(const char *dir) {
  char path[600]; snprintf(path, sizeof path, "%s/char00.pac", dir);
  FILE *f = fopen(path, "rb"); if (!f) return NULL;
  fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
  uint8_t *buf = malloc((size_t)n); if (!buf || fread(buf, 1, (size_t)n, f) != (size_t)n) { fclose(f); free(buf); return NULL; } fclose(f);
  for (long i = 0; i + 44 < n; i++) {
    if (memcmp(buf + i, "RIFF", 4) || memcmp(buf + i + 8, "WAVEfmt ", 8)) continue;
    uint32_t sz = buf[i + 4] | buf[i + 5] << 8 | buf[i + 6] << 16 | (uint32_t)buf[i + 7] << 24;
    if (sz < 36 || i + 8 + (long)sz > n) continue;
    int8_t *w = J2C_NEWARR(int8_t, sz + 8); memcpy(w, buf + i, sz + 8); free(buf);
    printf("voz real de char00.pac: %u bytes\n", sz + 8); return w;
  }
  free(buf); return NULL;
}

int main(int argc, char **argv) {
  AndroidPSP_init();
  j2c_clinit_all();
  int bad = 0;
  int8_t *wav = argc > 1 ? wav_from_pac(argv[1]) : NULL;
  if (!wav) { printf("usando WAV sintetico (22050 Hz mono, 0,4 s)\n"); wav = wav_synth(22050, 8820); }
  SoundEffect *se = SoundEffect_getInstance();
  int n = SoundEffect_loadAudioTrack(se, NULL, wav);
  printf("loadAudioTrack -> %d (taxa %d, canais %d, %d bytes PCM)\n", n, se->waveRate[0], se->waveCh[0], (int)J2C_ALEN(se->wave[0]));
  if (n != 1 || se->waveRate[0] <= 0 || J2C_ALEN(se->wave[0]) <= 0) { printf("FALHOU: o clipe nao foi carregado\n"); bad++; }
  SoundEffect_playAudio(se, 0, 1.0f);                  /* como TCBManajer_PlaySE2Impl (var2 - 80) */
  if (se->audio_status[0] != 1 && se->audio_status[1] != 1 && se->audio_status[2] != 1) { printf("FALHOU: playAudio nao marcou nenhuma voz\n"); bad++; }
  /* A thread da voz acorda a cada 10 ms; o mixer precisa consumir para o write() nao bloquear. */
  static int16_t buf[2048 * 2]; long energy = 0; int64_t t0 = ap_plat_ticks_ms();
  while (ap_plat_ticks_ms() - t0 < 2500) {
    Audio_render(buf, 1024); for (int i = 0; i < 2048; i++) energy += labs(buf[i]);
    ap_plat_sleep_ms(8);
  }
  int pending = se->audio_status[0] + se->audio_status[1] + se->audio_status[2];
  printf("energia da voz no mixer: %ld; vozes pendentes: %d\n", energy, pending);
  if (energy <= 0) { printf("FALHOU: a voz nao soou\n"); bad++; }
  if (pending != 0) { printf("FALHOU: audio_status nao voltou a 0 (a thread nao terminou playVoice)\n"); bad++; }
  printf("%s\n", bad ? "RESULTADO: FALHAS" : "RESULTADO: OK");
  fflush(stdout);
  _Exit(bad);                                          /* as 3 threads de voz rodam para sempre, como no Java */
}
