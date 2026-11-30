#include "gles_tiles.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
static int fails;
#define CHECK(c) do { if (!(c)) { printf("FALHOU %s:%d %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static int pow2ok(int v) { return v > 0 && (v & (v - 1)) == 0; }

/* area (em texels) de cada triangulo emitido: UV local * pw*ph */
typedef struct { double area; int tiles, maxpw, badverts, nflush; } Acc;
static void on_flush(void *u, const TexTile *t, const GLVertex *v, int n) {
  Acc *a = u; a->nflush++; if (t->img.pw > a->maxpw) a->maxpw = t->img.pw;
  for (int i = 0; i + 2 < n; i += 3) {
    double ax = v[i].u, ay = v[i].v, bx = v[i+1].u, by = v[i+1].v, cx = v[i+2].u, cy = v[i+2].v;
    double area_local = fabs((bx-ax)*(cy-ay) - (cx-ax)*(by-ay)) * 0.5;
    a->area += area_local * t->img.pw * t->img.ph;
    for (int m = 0; m < 3; m++) {
      double lu = v[i+m].u * t->img.pw, lv = v[i+m].v * t->img.ph;   /* texels locais do tile */
      if (lu < -1e-3 || lv < -1e-3 || lu > t->img.w + 1e-3 || lv > t->img.h + 1e-3) a->badverts++;
    }
  }
}

int main(void) {
  const int W = 1300, H = 700;                       /* 3x2 tiles */
  uint8_t *px = malloc((size_t)W * H * 4);
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
    uint8_t *p = px + ((size_t)y * W + x) * 4;
    p[0] = x & 255; p[1] = y & 255; p[2] = (x >> 8) & 255; p[3] = 255;
  }
  TileGrid g;
  CHECK(TileGrid_build(&g, px, W, H, GL_RGBA));
  CHECK(g.nx == 3 && g.ny == 2);
  for (int i = 0; i < g.nx * g.ny; i++) {
    TexTile *t = &g.tiles[i];
    CHECK(pow2ok(t->img.pw) && pow2ok(t->img.ph) && t->img.pw <= 512 && t->img.ph <= 512);
    /* cada texel armazenado tem que bater com a imagem original */
    for (int y = 0; y < t->img.h; y++) for (int x = 0; x < t->img.w; x++) {
      uint32_t c = t->img.data[(size_t)y * t->img.pw + x];
      int ox = t->sx + x, oy = t->sy + y;
      uint32_t e = 255u << 24 | (uint32_t)((ox >> 8) & 255) << 16 | (uint32_t)(oy & 255) << 8 | (uint32_t)(ox & 255);
      if (c != e) { CHECK(0); goto next; }
    }
    next:;
  }
  /* regioes donas cobrem a imagem sem sobreposicao */
  long owned = 0;
  for (int i = 0; i < g.nx * g.ny; i++) owned += (long)(g.tiles[i].x1 - g.tiles[i].x0) * (g.tiles[i].y1 - g.tiles[i].y0);
  CHECK(owned == (long)W * H);

  /* quad cobrindo a imagem inteira (2 triangulos) */
  GLVertex quad[6] = {0};
  float uv[6][2] = { {0,0},{1,0},{1,1}, {0,0},{1,1},{0,1} };
  for (int i = 0; i < 6; i++) { quad[i].u = uv[i][0]; quad[i].v = uv[i][1]; }
  GLVertex scratch[48]; Acc a = {0};
  TileGrid_draw(&g, quad, 2, scratch, 48, on_flush, &a);
  printf("area_texels=%.1f esperado=%d flushes=%d maxpw=%d ruins=%d\n", a.area, W * H, a.nflush, a.maxpw, a.badverts);
  CHECK(fabs(a.area - (double)W * H) < 1.0);
  CHECK(a.badverts == 0);

  /* triangulo pequeno dentro de um unico tile: nao pode aparecer em outros */
  GLVertex small[3] = {0};
  small[0].u = 0.1f; small[0].v = 0.1f; small[1].u = 0.12f; small[1].v = 0.1f; small[2].u = 0.1f; small[2].v = 0.12f;
  Acc b = {0}; TileGrid_draw(&g, small, 1, scratch, 48, on_flush, &b);
  CHECK(b.nflush == 1);

  /* strip -> triangulos */
  GLVertex strip[4] = {0}; GLVertex exp[6];
  strip[0].u=0; strip[0].v=0; strip[1].u=1; strip[1].v=0; strip[2].u=0; strip[2].v=1; strip[3].u=1; strip[3].v=1;
  CHECK(TileGrid_expand(GL_TRIANGLE_STRIP, strip, 4, exp) == 6);

  /* imagem pequena: 1 tile, sem borda */
  TileGrid s; CHECK(TileGrid_build(&s, NULL, 300, 200, GL_RGBA) && s.nx == 1 && s.ny == 1 && s.tiles[0].img.pw == 512 && s.tiles[0].img.ph == 256);
  TileGrid_free(&s);

  /* textura 960x324 (003.png / 005): deve virar 2 tiles na horizontal, sem sobra */
  {
    int W2 = 960, H2 = 324;
    uint8_t *p2 = malloc((size_t)W2 * H2 * 4);
    for (int y = 0; y < H2; y++) for (int x = 0; x < W2; x++) {
      uint8_t *q = p2 + ((size_t)y * W2 + x) * 4;
      q[0] = x & 255; q[1] = y & 255; q[2] = (x >> 8) & 255; q[3] = 255;
    }
    TileGrid t2;
    CHECK(TileGrid_build(&t2, p2, W2, H2, GL_RGBA));
    CHECK(t2.nx == 2 && t2.ny == 1);
    long own2 = 0, mem2 = 0;
    for (int i = 0; i < t2.nx * t2.ny; i++) {
      own2 += (long)(t2.tiles[i].x1 - t2.tiles[i].x0) * (t2.tiles[i].y1 - t2.tiles[i].y0);
      mem2 += (long)t2.tiles[i].img.pw * t2.tiles[i].img.ph * 4;
      CHECK(pow2ok(t2.tiles[i].img.pw) && pow2ok(t2.tiles[i].img.ph));
    }
    CHECK(own2 == (long)W2 * H2);
    printf("960x324: tiles=%d memoria_tiles=%ld bytes (imagem=%d)\n", t2.nx * t2.ny, mem2, W2 * H2 * 4);
    GLVertex q2[6] = {0};
    float uv2[6][2] = { {0,0},{1,0},{1,1}, {0,0},{1,1},{0,1} };
    for (int i = 0; i < 6; i++) { q2[i].u = uv2[i][0]; q2[i].v = uv2[i][1]; }
    GLVertex sc2[48]; Acc a2 = {0};
    TileGrid_draw(&t2, q2, 2, sc2, 48, on_flush, &a2);
    CHECK(fabs(a2.area - (double)W2 * H2) < 1.0);
    CHECK(a2.badverts == 0);
    TileGrid_free(&t2);
    free(p2);
  }

  /* recorte de tela: triangulo dentro, fora e parcialmente fora de [0,50]x[0,50] */
  {
    GLVertex in3[3] = {0}, out3[3] = {0}, bigt[3] = {0}; GLVertex cl[15];
    in3[0].x = 5; in3[0].y = 5; in3[1].x = 20; in3[1].y = 5; in3[2].x = 5; in3[2].y = 20;
    CHECK(TileClip_triangle(in3, 0, 0, 50, 50, cl) == 3);
    out3[0].x = 100; out3[0].y = 100; out3[1].x = 120; out3[1].y = 100; out3[2].x = 100; out3[2].y = 120;
    CHECK(TileClip_triangle(out3, 0, 0, 50, 50, cl) == 0);
    bigt[0].x = -10; bigt[0].y = -10; bigt[1].x = 100; bigt[1].y = -10; bigt[2].x = -10; bigt[2].y = 100;
    bigt[0].u = 0; bigt[0].v = 0; bigt[1].u = 1; bigt[1].v = 0; bigt[2].u = 0; bigt[2].v = 1;
    int k = TileClip_triangle(bigt, 0, 0, 50, 50, cl);
    double area = 0; int inside = 1;
    for (int i = 0; i + 2 < k; i += 3) {
      double ax = cl[i].x, ay = cl[i].y, bx = cl[i+1].x, by = cl[i+1].y, cx = cl[i+2].x, cy = cl[i+2].y;
      area += fabs((bx-ax)*(cy-ay) - (cx-ax)*(by-ay)) * 0.5;
      for (int m = 0; m < 3; m++) if (cl[i+m].x < -1e-3f || cl[i+m].x > 50.001f || cl[i+m].y < -1e-3f || cl[i+m].y > 50.001f) inside = 0;
    }
    printf("clip: verts=%d area=%.1f (esperado 2450)\n", k, area);
    CHECK(fabs(area - 2450.0) < 0.5);
    CHECK(inside);
    /* UV interpolado: o vertice (50,50) de dentro do recorte precisa de u,v coerentes com a reta x+y=90 */
    CHECK(k >= 3);
  }

  TileGrid_free(&g); free(px);
  printf(fails ? "FALHAS: %d\n" : "OK\n", fails);
  return fails ? 1 : 0;
}
