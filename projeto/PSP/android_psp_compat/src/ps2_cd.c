/* PS2, jogo lido do disco: o leitor de CD do sistema so entende "cdrom0:\PASTA\NOME.EXT;1" em maiusculas.
 * O link usa -Wl,--wrap=fopen (platforms/ps2/CMakeLists.txt). Nao validado em emulador nem no console. */
#ifdef TCB_PS2
#include <stdio.h>
#include <string.h>
#include <ctype.h>
FILE *__real_fopen(const char *path, const char *mode);
FILE *__wrap_fopen(const char *path, const char *mode) {
  if (!path || strncmp(path, "cdrom0:", 7) || strchr(path, ';')) return __real_fopen(path, mode);
  char p[300]; size_t n = 7; memcpy(p, path, 7);
  p[n++] = '\\';
  const char *s = path + 7; while (*s == '/' || *s == '\\') s++;
  for (; *s && n + 3 < sizeof p; s++) {
    char c = *s == '/' ? '\\' : (char)toupper((unsigned char)*s);
    if (c == '\\' && p[n - 1] == '\\') continue;
    p[n++] = c;
  }
  memcpy(p + n, ";1", 3);
  return __real_fopen(p, mode);
}
#endif
