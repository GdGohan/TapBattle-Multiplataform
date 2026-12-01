/* Memoria dos efeitos/vozes (SoundEffect) e das texturas compartilhadas (gles_core).
 *
 *  1. SoundEffect.releaseAudio libera os PCM16 (antes so zerava as referencias: no PSP cada SoundLoad vazava todas
 *     as vozes dos personagens ate o heap acabar e toPcm16 gravar num array NULL).
 *  2. Um PCM que uma voz esta tocando quando releaseAudio roda nao e liberado na hora (a thread de voz ainda o le);
 *     a propria voz o libera ao terminar.
 *  3. Texturas GL com pixels identicos usam um unico handle do backend (contagem de referencias).
 */
#include "android_psp.h"
#include "j2c_all.h"
#include "gles_backend.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int bad;
#define CHECK(c, ...) do { if (c) printf("ok: " __VA_ARGS__); else { printf("FALHOU: " __VA_ARGS__); bad++; } printf("\n"); } while (0)

static size_t cur(void) { J2CMemStats s; J2C_mem_get_stats(&s); return s.current_bytes; }

/* WAV PCM16 mono 22050 Hz com 'frames' amostras (seno simples). */
static int8_t *make_wav(int frames) {
  int data = frames * 2, total = 44 + data;
  int8_t *w = J2C_NEWARR(int8_t, total); uint8_t *p = (uint8_t *)w;
  memcpy(p, "RIFF", 4); p[4] = (uint8_t)(total - 8); p[5] = (uint8_t)((total - 8) >> 8); p[6] = (uint8_t)((total - 8) >> 16); p[7] = 0;
  memcpy(p + 8, "WAVEfmt ", 8); p[16] = 16; p[20] = 1; p[22] = 1;
  int rate = 22050, br = rate * 2;
  p[24] = rate & 255; p[25] = rate >> 8; p[28] = br & 255; p[29] = (br >> 8) & 255; p[30] = (br >> 16) & 255; p[32] = 2; p[34] = 16;
  memcpy(p + 36, "data", 4); p[40] = data & 255; p[41] = (data >> 8) & 255; p[42] = (data >> 16) & 255;
  for (int i = 0; i < frames; i++) { int16_t s = (int16_t)((i % 50) * 600 - 15000); p[44 + i * 2] = (uint8_t)s; p[45 + i * 2] = (uint8_t)(s >> 8); }
  return w;
}

/* ---- backend falso: conta criacoes/destruicoes ---- */
static int g_creates, g_destroys;
static bool f_init(int w, int h) { (void)w; (void)h; return true; }
static void f_void(void) {}
static void f_clear(uint32_t c, bool a, bool b) { (void)c; (void)a; (void)b; }
static void f_scissor(bool e, int x, int y, int w, int h) { (void)e; (void)x; (void)y; (void)w; (void)h; }
static void f_blend(bool e, GLenum s, GLenum d) { (void)e; (void)s; (void)d; }
static void *f_create(const GLTexImage *im) { (void)im; g_creates++; return malloc(1); }
static void f_destroy(void *h) { g_destroys++; free(h); }
static void f_bind(void *h, bool l, bool r) { (void)h; (void)l; (void)r; }
static void f_draw(GLenum m, const GLVertex *v, int n, bool t) { (void)m; (void)v; (void)n; (void)t; }
static const GLBackend FAKE = { f_init, f_void, f_void, f_void, f_clear, f_scissor, f_blend, f_create, f_destroy, f_bind, f_draw };

static void upload(GLuint id, uint8_t seed) {
  static uint8_t px[64 * 64 * 4]; for (int i = 0; i < (int)sizeof px; i++) px[i] = (uint8_t)(i * 7 + seed);
  glBindTexture(GL_TEXTURE_2D, id);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 64, 64, 0, GL_RGBA, GL_UNSIGNED_BYTE, px);
}

int main(void) {
  AndroidPSP_init();
  j2c_clinit_all();
  J2C_str_set_main_thread();          /* como no jogo: Strings temporarias na arena do quadro */
  SoundEffect *se = SoundEffect_getInstance();
  CHECK(se != NULL, "SoundEffect_getInstance");

  /* 1. carregar e liberar 20 vozes de 1 s */
  int8_t *wav = make_wav(22050);
  size_t base = cur();
  for (int i = 0; i < 20; i++) CHECK(SoundEffect_loadAudioTrack(se, NULL, wav) == i + 1, "loadAudioTrack %d", i);
  size_t loaded = cur();
  CHECK(loaded - base >= 20u * 44100u, "20 PCM16 alocados (%zu KB)", (loaded - base) >> 10);
  SoundEffect_releaseAudio(se);
  size_t after = cur();
  CHECK(after <= base + 1024, "releaseAudio devolveu a memoria (sobra %ld bytes)", (long)after - (long)base);
  for (int r = 0; r < 30; r++) { for (int i = 0; i < 20; i++) SoundEffect_loadAudioTrack(se, NULL, wav); SoundEffect_releaseAudio(se); J2C_str_frame_end(); }
  size_t c30 = cur();
  for (int r = 0; r < 30; r++) { for (int i = 0; i < 20; i++) SoundEffect_loadAudioTrack(se, NULL, wav); SoundEffect_releaseAudio(se); J2C_str_frame_end(); }
  size_t c60 = cur();
  printf("info: apos 30 ciclos %+ld bytes, apos 60 ciclos %+ld bytes\n", (long)c30 - (long)base, (long)c60 - (long)base);
  CHECK(c60 <= c30 + 600 * 2, "load/release repetido nao cresce por som (%+ld bytes em 600 cargas)", (long)c60 - (long)c30);

  /* 2. liberar enquanto uma voz toca: o PCM em uso so sai quando a voz termina */
  int8_t *longw = make_wav(22050 * 3);                      /* 3 s: a escrita no AudioTrack bloqueia */
  base = cur();
  SoundEffect_loadAudioTrack(se, NULL, longw);
  size_t one = cur() - base;
  SoundEffect_playAudioTrack(se, 0, 1.0f);
  int16_t buf[1024 * 2];
  for (int i = 0; i < 20; i++) { Audio_render(buf, 1024); ap_plat_sleep_ms(5); }   /* a voz comeca a escrever */
  SoundEffect_releaseAudio(se);
  CHECK(cur() >= base + one - 64, "PCM em uso nao foi liberado no releaseAudio");
  for (int i = 0; i < 400 && cur() > base + 1024; i++) { Audio_render(buf, 1024); ap_plat_sleep_ms(2); }
  CHECK(cur() <= base + 1024, "a voz liberou o PCM ao terminar (sobra %ld bytes)", (long)cur() - (long)base);

  /* 3. texturas identicas compartilham o handle do backend */
  g_gl_backend = &FAKE; GLES_init(480, 272);
  GLuint t[4]; glGenTextures(4, t);
  upload(t[0], 1); upload(t[1], 1); upload(t[2], 1); upload(t[3], 2);
  CHECK(g_creates == 2, "4 texturas, 3 iguais -> 2 criacoes no backend (%d)", g_creates);
  glDeleteTextures(1, &t[0]); glDeleteTextures(1, &t[1]);
  CHECK(g_destroys == 0, "apagar 2 das 3 iguais nao destroi o handle compartilhado");
  glDeleteTextures(1, &t[2]);
  CHECK(g_destroys == 1, "apagar a ultima destroi o handle (%d)", g_destroys);
  upload(t[3], 1);                                          /* reenvio = outra imagem: solta a antiga */
  CHECK(g_destroys == 2 && g_creates == 3, "reenviar troca o handle (criacoes %d, destruicoes %d)", g_creates, g_destroys);
  glDeleteTextures(1, &t[3]);
  CHECK(g_destroys == 3, "tudo liberado");

  printf(bad ? "RESULTADO: %d FALHAS\n" : "RESULTADO: OK\n", bad);
  return bad ? 1 : 0;
}
