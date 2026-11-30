/* Teste PC: a leitura por pack (vc_read_packs) entrega exatamente os bytes do arquivo.
 * Uso: test_pmf_stream [arquivo.pmf]  (sem argumento: usa um PMF sintetico de 4 packs) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "video_core.h"

static int fails = 0, checks = 0;
#define CHECK(c) do { checks++; if (!(c)) { fails++; printf("FALHOU %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static long fsize(FILE *f) { fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET); return n; }

int main(int argc, char **argv) {
  const char *tmp = "/tmp/_pmf_stream_test.pmf";
  if (argc < 2) {                                   /* PMF sintetico: cabecalho + 3 packs com bytes distintos */
    FILE *w = fopen(tmp, "wb"); CHECK(w != NULL); if (!w) return 1;
    uint8_t pk[VC_PACK_SIZE];
    for (int k = 0; k < 4; k++) {
      memset(pk, 0, sizeof pk); memcpy(pk, "PSMF", 4); pk[VC_PACK_SIZE - 1] = (uint8_t)(0x30 + k);
      fwrite(pk, 1, sizeof pk, w);
    }
    fclose(w);
  }
  const char *path = argc >= 2 ? argv[1] : tmp;
  FILE *f = fopen(path, "rb"); CHECK(f != NULL); if (!f) return 1;
  long n = fsize(f);
  CHECK(n >= VC_PACK_SIZE && n % VC_PACK_SIZE == 0);
  uint8_t *all = malloc((size_t)n); CHECK(all != NULL);
  CHECK(fread(all, 1, (size_t)n, f) == (size_t)n);

  /* leitura em lotes de 3 packs (como o ring faria) comparada com o arquivo inteiro */
  uint64_t pos = 0; uint8_t *got = malloc((size_t)n); CHECK(got != NULL);
  size_t total = 0, r;
  while ((r = vc_read_packs(f, &pos, (uint64_t)n, got + total, 3)) > 0) total += r * VC_PACK_SIZE;
  CHECK(total == (size_t)n);
  CHECK(memcmp(got, all, (size_t)n) == 0);
  CHECK(pos == (uint64_t)n);
  CHECK(vc_read_packs(f, &pos, (uint64_t)n, got, 2) == 0);      /* no fim: nada mais */

  /* posicao no meio do arquivo: le o pack 1 */
  uint64_t p1 = VC_PACK_SIZE;
  CHECK(vc_read_packs(f, &p1, (uint64_t)n, got, 1) == 1 && memcmp(got, all + VC_PACK_SIZE, VC_PACK_SIZE) == 0);
  CHECK(vc_read_packs(NULL, &p1, (uint64_t)n, got, 1) == 0);

  printf("%d verificacoes, %d falhas\n", checks, fails);
  free(all); free(got); fclose(f);
  return fails ? 1 : 0;
}
