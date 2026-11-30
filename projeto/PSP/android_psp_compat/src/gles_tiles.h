#ifndef GLES_TILES_H
#define GLES_TILES_H
/* Texturas maiores que 512x512 (limite do GU): divididas em tiles internos, transparentes para o jogo.
 * Cada tile: regiao "dona" OWN texels + 1 texel de borda de cada lado (filtro linear nao vaza entre tiles).
 * Os triangulos sao recortados (Sutherland-Hodgman em UV) para cada tile antes do desenho. */
#include "android_psp.h"
#include "android_gles.h"

#define TILE_MAX     512      /* limite do GU */
#define TILE_OWN     510      /* texels donos por tile (510 + 2 de borda = 512) */
#define TILE_MAX_N   64       /* ate 8x8 tiles */

typedef struct {
  int x0, y0, x1, y1;         /* regiao dona, em texels da imagem (x1/y1 exclusivo) */
  int sx, sy;                 /* origem dos texels armazenados (inclui borda) */
  GLTexImage img;             /* tile armazenado, potencia de 2 (pw/ph) */
  void *h;                    /* handle do backend (preenchido pelo chamador) */
} TexTile;

typedef struct {
  int w, h, nx, ny;           /* tamanho da imagem original e grade de tiles */
  TexTile tiles[TILE_MAX_N];  /* indice = iy * nx + ix */
} TileGrid;

/* Cria a grade a partir de pixels crus (sem reduzir resolucao). false = formato/tamanho invalido. */
bool TileGrid_build(TileGrid *g, const void *pixels, int w, int h, GLenum fmt);
void TileGrid_free(TileGrid *g);    /* libera os dados; handles de backend ficam com o chamador */

/* Recebe um lote de triangulos (3 vertices cada) com UV normalizado da imagem inteira.
 * Para cada tile, recorta os triangulos e chama flush(user, tile, verts, n) com UV local
 * (pronto para desenhar com a textura do tile). 'scratch' tem 'cap' vertices (cap >= 3). */
typedef void (*TileFlush)(void *user, const TexTile *t, const GLVertex *tri, int n);
void TileGrid_draw(const TileGrid *g, const GLVertex *tris, int ntri,
                   GLVertex *scratch, int cap, TileFlush flush, void *user);

/* Converte TRIANGLES / STRIP / FAN em lista de triangulos. Retorna o numero de vertices gerados. */
int TileGrid_expand(GLenum mode, const GLVertex *src, int n, GLVertex *dst);

/* Recorta um triangulo (coords de tela) contra [x0,x1]x[y0,y1]: a parte fora nao e enviada a GU.
 * out tem 15 vertices. Retorna o numero de vertices (multiplo de 3, 0 = triangulo totalmente fora). */
int TileClip_triangle(const GLVertex t[3], float x0, float y0, float x1, float y1, GLVertex out[15]);

#endif
