/* ui_defaults.c - imagens da sala de musica e da loja: vao dentro do executavel e sao criadas em files/ quando faltam (o pacote de dados que o
 * jogador copia so tem assets/ e font.ttf). Quem quiser trocar uma imagem substitui o arquivo. Dados: Tools/make_ui_defaults.py. */
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#if defined(_WIN32)
#include <direct.h>
#define MKDIR(p) _mkdir(p)
#else
#define MKDIR(p) mkdir(p, 0777)
#endif
void tcb_ui_defaults(const char *files);
#ifdef TCB_LOWMEM                                     /* PS2 e Dreamcast: sem memoria de sobra; a tela usa a cor lisa */
void tcb_ui_defaults(const char *files) { (void)files; }
#else
#include "ui_defaults_data.h"
void tcb_ui_defaults(const char *files) {
  static const char *const DIRS[] = { "Config", "Config/MusicRoom", "Config/ModLoader", "Store" };
  char p[640]; int made = 0;
  for (unsigned i = 0; i < sizeof FILES / sizeof *FILES; i++) {
    snprintf(p, sizeof p, "%s/%s", files, FILES[i].path);
    FILE *f = fopen(p, "rb"); if (f) { fclose(f); continue; }
    if (!made++) for (int d = 0; d < 4; d++) { char q[640]; snprintf(q, sizeof q, "%s/%s", files, DIRS[d]); MKDIR(q); }
    if (!(f = fopen(p, "wb"))) return;                /* midia so de leitura */
    bool ok = fwrite(FILES[i].data, 1, FILES[i].size, f) == FILES[i].size;
    if (fclose(f) != 0 || !ok) { remove(p); return; }
  }
}
#endif
