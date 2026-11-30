#include "android_psp.h"
#include "video_core.h"
#include "video_player.h"
#include "android_media.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int fails, checks;
#define CHECK(c) do { checks++; if (!(c)) { fails++; fprintf(stderr, "FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

/* ---- sistema de arquivos falso: lista de caminhos existentes e cabecalho por caminho ---- */
typedef struct { const char *path; const char *head; } FakeFile;
static FakeFile fakes[8]; static int nfakes;
static const FakeFile *find(const char *p) { for (int i = 0; i < nfakes; i++) if (!strcmp(fakes[i].path, p)) return &fakes[i]; return NULL; }
static bool f_exists(void *c, const char *p) { (void)c; return find(p) != NULL; }
static bool f_head(void *c, const char *p, uint8_t o[4]) { (void)c; const FakeFile *f = find(p); if (!f) return false; memcpy(o, f->head, 4); return true; }
static VcFs fakefs(void) { VcFs f = { NULL, f_exists, f_head }; return f; }
static void reset(void) { nfakes = 0; }
static void add(const char *p, const char *head) { fakes[nfakes].path = p; fakes[nfakes].head = head; nfakes++; }

static uint8_t *readf(const char *p, size_t *n) {
  FILE *f = fopen(p, "rb"); if (!f) return NULL;
  fseek(f, 0, SEEK_END); long s = ftell(f); fseek(f, 0, SEEK_SET);
  uint8_t *b = malloc(s); if (fread(b, 1, s, f) != (size_t)s) { free(b); fclose(f); return NULL; }
  fclose(f); *n = (size_t)s; return b;
}

static void test_resolve(void) {
  VcFs fs = fakefs(); VcFiles f;
  /* troca direta: fhgb.mp4 nao existe, fhgb.pmf existe */
  reset(); add("Story/fhgb.pmf", "PSMF"); add("Story/fhgb.mask", "\0\0\0\0"); add("Story/fhgb.ogg", "OggS");
  CHECK(vc_resolve("Story/fhgb.mp4", &fs, &f) == VC_OK && !strcmp(f.pmf, "Story/fhgb.pmf") && !strcmp(f.mask, "Story/fhgb.mask") && !strcmp(f.ogg, "Story/fhgb.ogg"));
  /* pedido direto .pmf */
  reset(); add("Story/fhgb.pmf", "PSMF");
  CHECK(vc_resolve("Story/fhgb.pmf", &fs, &f) == VC_OK && !strcmp(f.pmf, "Story/fhgb.pmf") && !f.mask[0] && !f.ogg[0]);
  /* validacao por conteudo: .mp4 que na verdade e PSMF, sem .pmf ao lado */
  reset(); add("Story/x.mp4", "PSMF");
  CHECK(vc_resolve("Story/x.mp4", &fs, &f) == VC_OK && !strcmp(f.pmf, "Story/x.mp4"));
  /* .mp4 real (nao PSMF) sem PMF: nao existe video para o PSP */
  reset(); add("Story/y.mp4", "\0\0\0\x18");
  CHECK(vc_resolve("Story/y.mp4", &fs, &f) == VC_ERR_NOTFOUND);
  /* nada existe */
  reset();
  CHECK(vc_resolve("Story/z.mp4", &fs, &f) == VC_ERR_NOTFOUND);
  /* mascara ausente nao impede o video (tela cheia) */
  reset(); add("a/b.pmf", "PSMF");
  CHECK(vc_resolve("a/b.mp4", &fs, &f) == VC_OK && !f.mask[0]);
  /* arquivo PMF no mesmo caminho tem prioridade sobre a troca */
  reset(); add("a/c.mp4", "PSMF"); add("a/c.pmf", "PSMF");
  CHECK(vc_resolve("a/c.mp4", &fs, &f) == VC_OK && !strcmp(f.pmf, "a/c.mp4"));
}

int main(int argc, char **argv) {
  test_resolve();

  /* PMF sintetico */
  size_t L = VC_PACK_SIZE * 4; uint8_t *p = calloc(1, L);
  memcpy(p, "PSMF0012", 8);
  for (int k = 1; k < 4; k++) { uint8_t *q = p + k * VC_PACK_SIZE; q[2] = 1; q[3] = 0xBA; }
  CHECK(vc_pmf_check(p, L) == 3);
  p[3 * VC_PACK_SIZE + 3] = 0xBB; CHECK(vc_pmf_check(p, L) == VC_ERR_PACK);
  free(p);

  char s[64];
  CHECK(vc_stem("Story/fhgb.mp4", s, sizeof s) == 0 && !strcmp(s, "Story/fhgb"));
  CHECK(vc_stem("pasta.d/arquivo", s, sizeof s) == 0 && !strcmp(s, "pasta.d/arquivo"));

  uint8_t m[8 * 3] = {0};
  for (int x = 2; x < 5; x++) m[x] = 200;
  for (int x = 0; x < 8; x++) m[8 + x] = 255;
  m[16 + 7] = 128; m[16 + 0] = 127;
  VcSpan sp[8];
  int n = vc_mask_spans(m, 8, 3, VC_MASK_THR, sp, 8);
  CHECK(n == 3 && sp[0].x0 == 2 && sp[0].x1 == 5 && sp[1].x1 == 8 && sp[2].x0 == 7);
  CHECK(vc_fullscreen_spans(sp, 2) == VC_ERR_CAP);

  CHECK(vc_frame_at(1000, 30000, 1001) == 29 && vc_frame_at(2000, 30000, 1001) == 59);

  /* arquivos reais: test_video <pasta com 005.pmf/005.mask/005.ogg> */
  if (argc >= 2) {
    char dir[200]; snprintf(dir, sizeof dir, "%s", argv[1]);
    char req[256]; snprintf(req, sizeof req, "%s/005.mp4", dir);     /* o jogo pede .mp4 */
    VcFs fs = vc_fs_stdio(); VcFiles f;
    CHECK(vc_resolve(req, &fs, &f) == VC_OK && f.pmf[0] && f.mask[0] && f.ogg[0]);
    size_t pl, ml; uint8_t *pmf = readf(f.pmf, &pl), *mk = readf(f.mask, &ml);
    CHECK(pmf && mk && pl > VC_PACK_SIZE);
    if (pmf) {
      uint32_t hs = (uint32_t)pmf[12] << 24 | (uint32_t)pmf[13] << 16 | (uint32_t)pmf[14] << 8 | pmf[15];
      CHECK(hs == pl - VC_PACK_SIZE && vc_pmf_check(pmf, pl) == (int)((pl - VC_PACK_SIZE) / VC_PACK_SIZE));
      printf("pmf real: %zu bytes, %d packs\n", pl, vc_pmf_check(pmf, pl));
    }
    if (mk && ml == VC_W * VC_H) {
      VcSpan *big = malloc(sizeof(VcSpan) * VC_W * VC_H / 2);
      int ns = vc_mask_spans(mk, VC_W, VC_H, VC_MASK_THR, big, VC_W * VC_H / 2);
      long cov = 0, ref = 0;
      for (size_t i = 0; i < ml; i++) ref += mk[i] >= VC_MASK_THR;
      for (int i = 0; i < ns; i++) cov += big[i].x1 - big[i].x0;
      CHECK(ns > 0 && cov == ref);
      printf("mascara real: %d spans, %ld pixels opacos\n", ns, ref);
      free(big);
    }
    free(pmf); free(mk);

    /* audio: MediaPlayer no mixer; duracao ~64 s */
    MediaPlayer *mp = MediaPlayer_create(NULL, f.ogg);
    CHECK(mp != NULL);
    if (mp) {
      int d = MediaPlayer_getDuration(mp);
      printf("audio real: %d ms\n", d);
      /* duracao esperada: argv[2] em ms (ex.: 64321 para 005.webm; 108088 para fhgb). Sem argumento: so > 0. */
      if (argc >= 3) { long exp_ms = atol(argv[2]); CHECK(d > 0 && labs((long)d - exp_ms) < 4000); }
      else CHECK(d > 0);
      MediaPlayer_release(mp);
    }

    /* player: abre PMF, mascara e audio; a decodificacao sceMpeg so existe no PSP */
    VideoPlayer *vp = VideoPlayer_openGame(req);
    printf("VideoPlayer_openGame no PC: %s (abre PMF, mascara e audio; sem decodificar)\n", vp ? "aberto" : "NULL");
    CHECK(vp != NULL);
    if (vp) VideoPlayer_close(vp);
  } else printf("(pasta dos arquivos reais nao informada: pulando PMF/mascara/audio)\n");

  printf("%d verificacoes, %d falhas\n", checks, fails);
  return fails ? 1 : 0;
}
