#ifndef VIDEO_CORE_H
#define VIDEO_CORE_H
/* Logica de video portavel (testavel no PC): PMF (PSMF), resolucao de arquivos a partir do caminho do jogo,
 * mascara -> spans, relogio de quadros. Nada aqui depende do PSP. */
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>

#define VC_PACK_SIZE 2048          /* cabecalho PSMF e cada pack tem 2048 bytes */
#define VC_W 480
#define VC_H 272
#define VC_MASK_THR 128            /* limiar da mascara (D-016: majoritaria, ja convertida) */

enum { VC_OK = 0, VC_ERR_MAGIC = -1, VC_ERR_SIZE = -2, VC_ERR_PACK = -3, VC_ERR_ARG = -4,
       VC_ERR_CAP = -5, VC_ERR_NOTFOUND = -6 };

typedef struct { int16_t y, x0, x1; } VcSpan;   /* linha y, colunas [x0, x1) */

/* Valida o PMF inteiro na memoria. Retorna o numero de packs de dados (>= 0) ou VC_ERR_*. */
int vc_pmf_check(const uint8_t *data, size_t len);

/* "Story/fhgb.mp4" -> "Story/fhgb" (sem extensao). */
int vc_stem(const char *path, char *out, size_t cap);

/* Acesso a arquivos abstrato (stdio no PC/PSP; falso nos testes). */
typedef struct {
  void *ctx;
  bool (*exists)(void *ctx, const char *path);
  bool (*head)(void *ctx, const char *path, uint8_t out4[4]);   /* 4 primeiros bytes */
} VcFs;

/* Arquivos resolvidos. Caminhos vazios = ausente (mascara/audio sao opcionais). */
typedef struct { char pmf[256], mask[256], ogg[256]; } VcFiles;

/* Ordem (validada por conteudo, nao so por nome):
 *  1. o proprio caminho, se a extensao for .pmf e o arquivo existir;
 *  2. o proprio caminho, se existir e comecar com "PSMF" (ex.: .mp4 que na verdade e PMF);
 *  3. troca direta: <stem>.pmf, se existir.
 * Depois procura <stem>.mask e <stem>.ogg (opcionais). Sem PMF -> VC_ERR_NOTFOUND. */
int vc_resolve(const char *gamePath, const VcFs *fs, VcFiles *out);

/* Sistema de arquivos do stdio (PC e PSP). */
VcFs vc_fs_stdio(void);

/* Converte a mascara (w x h, 8 bits) em spans horizontais de pixels >= thr. Retorna quantos ou VC_ERR_CAP. */
int vc_mask_spans(const uint8_t *mask, int w, int h, uint8_t thr, VcSpan *out, int cap);

/* Spans de tela cheia (quando nao ha mascara). Retorna VC_H spans. */
int vc_fullscreen_spans(VcSpan *out, int cap);

/* Le ate n packs (2048 bytes) do arquivo PMF a partir da posicao *pos (bytes), sem carregar o arquivo inteiro.
 * 'total' = tamanho do arquivo. Avanca *pos. Retorna quantos packs foram lidos (0 no fim ou em erro). */
size_t vc_read_packs(FILE *f, uint64_t *pos, uint64_t total, uint8_t *dst, size_t n);

/* Indice do quadro que deve estar na tela em 'ms' para um video de fps = num/den. */
uint32_t vc_frame_at(uint32_t ms, uint32_t fpsNum, uint32_t fpsDen);

#endif
