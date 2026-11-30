/* AudioTrack com a semantica do Android que SoundEffect.playVoice usa (play -> write -> flush -> stop).
 * Tambem cobre a reamostragem 22050 -> 44100 em ponto fixo e as constantes de AudioFormat. */
#include "android_psp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static int bad;
#define CHECK(c, ...) do { if (c) printf("ok: " __VA_ARGS__); else { printf("FALHOU: " __VA_ARGS__); bad++; } printf("\n"); } while (0)

static long energy(int frames) {
  static int16_t buf[4096 * 2]; long e = 0;
  for (int done = 0; done < frames; ) { int n = frames - done > 4096 ? 4096 : frames - done; Audio_render(buf, n); for (int i = 0; i < n * 2; i++) e += labs(buf[i]); done += n; }
  return e;
}

int main(void) {
  AndroidPSP_init();
  /* Constantes e canais */
  CHECK(AudioFormat_channelCount(AudioFormat_CHANNEL_OUT_MONO) == 1, "CHANNEL_OUT_MONO -> 1 canal");
  CHECK(AudioFormat_channelCount(AudioFormat_CHANNEL_OUT_STEREO) == 2, "CHANNEL_OUT_STEREO -> 2 canais");
  CHECK(AudioFormat_channelCount(AudioFormat_CHANNEL_CONFIGURATION_MONO) == 1, "CHANNEL_CONFIGURATION_MONO (2) -> 1 canal");
  CHECK(AudioFormat_channelCount(0) == 0, "configuracao 0 e invalida");
  CHECK(AudioTrack_newCompat(3, 22050, 0, AudioFormat_ENCODING_PCM_16BIT, 4096, 1) == NULL, "newCompat com canais invalidos -> NULL");
  CHECK(AudioTrack_getState(NULL) == AudioTrack_STATE_UNINITIALIZED, "getState(NULL) nao derruba");
  int minb = AudioTrack_getMinBufferSizeCompat(22050, AudioFormat_CHANNEL_OUT_MONO, AudioFormat_ENCODING_PCM_16BIT);
  CHECK(minb > 0, "getMinBufferSizeCompat(22050, MONO) = %d", minb);

  /* Faixa mono 22050 Hz, 0,5 s de seno 440 Hz como byte[] PCM16LE (formato de SoundEffect.toPcm16). */
  AudioTrack *t = AudioTrack_newCompat(3, 22050, AudioFormat_CHANNEL_OUT_MONO, AudioFormat_ENCODING_PCM_16BIT, minb, 1);
  CHECK(t && AudioTrack_getState(t) == AudioTrack_STATE_INITIALIZED, "newCompat(22050, MONO) inicializado");
  int frames = 11025; int8_t *pcm = malloc((size_t)frames * 2);
  for (int i = 0; i < frames; i++) { int16_t s = (int16_t)(12000 * sin(2 * 3.14159265 * 440 * i / 22050.0)); pcm[i * 2] = (int8_t)(s & 0xFF); pcm[i * 2 + 1] = (int8_t)(s >> 8); }
  AudioTrack_play(t);
  CHECK(AudioTrack_getPlayState(t) == AudioTrack_PLAYSTATE_PLAYING, "play -> PLAYING");
  /* O anel minimo tem 2048 quadros; o resto so cabe enquanto o mixer consome: escreve numa thread. */
  int written = 0;
  /* Escreve em partes e mistura entre elas (simula a thread de audio consumindo). */
  long e1 = 0; int off = 0;
  while (off < frames * 2) {
    int chunk = frames * 2 - off; if (chunk > 2048) chunk = 2048;
    int w = AudioTrack_writeCompat(t, pcm, off, chunk);       /* _Generic: int8_t* -> bytes */
    if (w <= 0) break; written += w; off += w;
    if (off < frames * 2) e1 += energy(2048);           /* o ultimo pedaco fica no anel ate o stop() */
  }
  CHECK(written == frames * 2, "writeCompat(byte[]) conta bytes: %d de %d", written, frames * 2);
  AudioTrack_flush(t);                                   /* tocando: no Android e no-op */
  AudioTrack_stop(t);                                    /* STREAM: termina o que ja foi escrito */
  CHECK(AudioTrack_getPlayState(t) == AudioTrack_PLAYSTATE_STOPPED, "stop -> STOPPED imediatamente");
  long tail = energy(4096);
  CHECK(tail > 0, "depois de flush+stop o final ainda toca (energia %ld)", tail);
  long after = energy(4096);
  CHECK(after == 0, "depois de drenar, silencio (energia %ld)", after);
  CHECK(e1 > 0, "a voz soou durante a escrita");

  /* Parada com a faixa parada: flush descarta. */
  AudioTrack_writeCompat(t, pcm, 0, 1000);
  AudioTrack_flush(t);
  AudioTrack_play(t);
  CHECK(energy(2048) == 0, "flush com a faixa parada descarta os dados");
  AudioTrack_release(t);
  free(pcm);
  printf("%s\n", bad ? "RESULTADO: FALHAS" : "RESULTADO: OK");
  return bad;
}
