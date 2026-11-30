/* Regressao do I/O de arquivos do shim (save.bin zerado). Compilar no PC:
 *   gcc -std=gnu99 -m32 -D_GNU_SOURCE -w -Iinclude -Ithird_party -Isrc -I../../PORT_C -I../../PORT_C/include \
 *       test/test_io.c -o /tmp/test_io && /tmp/test_io
 * Cobre: FileOutputStream grava no arquivo (fd=-1), RandomAccessFile "rw" nao trunca e cria se faltar. */
#include "android_psp.h"
#include "j2c_runtime.h"
#include "jdk_shim.h"
#include <assert.h>
#include <stdio.h>

static long fsize(const char *p) { struct stat st; return stat(p, &st) == 0 ? (long)st.st_size : -1; }

int main(void) {
  const char *path = "/tmp/tio_test.bin"; remove(path);
  uint8_t data[1000]; for (int i = 0; i < 1000; i++) data[i] = (uint8_t)i;

  File *f = File_new(path);
  FileOutputStream *fos = FileOutputStream_new(f);
  assert(fos && fos->out.fp && fos->out.fd == -1);
  OutputStream_write(&fos->out, data, 0, 1000); OutputStream_flush(&fos->out); FileOutputStream_close(fos);
  assert(fsize(path) == 1000);                                   /* antes: 0 bytes (write ia para send(fd 0)) */

  RandomAccessFile *r = RandomAccessFile_new(f, "rw");           /* nao pode truncar */
  assert(r && r->fp);
  RandomAccessFile_seek(r, 500); uint8_t patch[4] = { 9, 9, 9, 9 }; RandomAccessFile_write(r, patch, 0, 4); RandomAccessFile_close(r);
  assert(fsize(path) == 1000);                                   /* antes: 504 (abria "wb") */
  FILE *c = fopen(path, "rb"); uint8_t buf[1000]; assert(fread(buf, 1, 1000, c) == 1000); fclose(c);
  assert(buf[0] == 0 && buf[499] == (uint8_t)499 && buf[500] == 9 && buf[503] == 9 && buf[504] == (uint8_t)504);

  remove(path);
  r = RandomAccessFile_new(f, "rw");                             /* arquivo ausente: cria */
  assert(r && r->fp); RandomAccessFile_write(r, patch, 0, 4); RandomAccessFile_close(r);
  assert(fsize(path) == 4);
  remove(path);
  puts("test_io: OK"); return 0;
}
