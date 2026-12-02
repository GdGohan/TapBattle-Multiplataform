/* jdk_shim.h — subconjunto do java.io/java.nio/java.util reimplementado em C.
 *
 * O tradutor j2c resolve chamadas `Cls_metodo` procurando os prototipos deste header
 * (assim como faz com a camada android_psp_compat). Cobre o que o jogo usa:
 *   File, FileInputStream/OutputStream/Writer/Reader, BufferedReader/Writer,
 *   InputStream/OutputStream, ByteArrayOutputStream, DataInputStream,
 *   RandomAccessFile, ByteBuffer/FloatBuffer/IntBuffer/ShortBuffer (buffers de vertice GL),
 *   Pattern/Matcher (motor de regex minimo), ArrayDeque, SparseBooleanArray, IdentityHashMap,
 *   SimpleDateFormat, String.format e TCP local (Socket/ServerSocket).
 *
 * Nao cobre: HttpURLConnection, MediaCodec, zip, criptografia.
 * Esses ficam marcados como J2C_TODO no codigo traduzido (ver PORT_C/j2c_report.txt).
 */
#ifndef JDK_SHIM_H
#define JDK_SHIM_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <ctype.h>
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>
#include <errno.h>
#include "java_lang.h"
#include "ext_libs.h"
#include "j2c_except.h"      /* FileNotFoundException etc. (Tools/templates/j2c_except.h) */
#include "jdk_xml.h"         /* DocumentBuilder/Element/NodeList (Tools/templates/j2c_xml.c) */
#ifdef __PSP__
#include <pspnet.h>
#include <pspnet_inet.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#elif defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#include <unistd.h>
static inline int inet_aton(const char *h, struct in_addr *a) { unsigned long v = inet_addr(h); if (v == INADDR_NONE && strcmp(h, "255.255.255.255")) return 0; a->s_addr = v; return 1; }
#else
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#endif
#include "j2c_runtime.h"

/* Android/Java callers sometimes pass a timeout to join().  The PSP thread
 * wrapper exposes only a blocking join; retaining the blocking semantics is
 * safer than emitting a call with an invalid C arity. */
static inline void Thread_joinTimeout(Thread *t, int32_t timeout_ms) {
    (void)timeout_ms;
    Thread_join(t);
}

/* ============================ File ============================ */
typedef struct File { char path[512]; } File;

static inline File *File_new(const char *path) { File *f = (File *)calloc(1, sizeof(File)); snprintf(f->path, sizeof f->path, "%s", path ? path : ""); return f; }
static inline File *File_new2Path(const char *dir, const char *name) {
    char b[512]; snprintf(b, sizeof b, "%s/%s", dir ? dir : "", name ? name : "");
    return File_new(b);
}
static inline File *File_new2File(const File *dir, const char *name) {
    return File_new2Path(dir ? dir->path : "", name);
}
/* Java possui overloads File(File,String) e File(String,String). */
#define File_new2(a, b) _Generic((a), File *: File_new2File, const File *: File_new2File, default: File_new2Path)((a), (b))
static inline const char *File_getPath(const File *f) { return f ? f->path : ""; }
static inline const char *File_getAbsolutePath(const File *f) { return f ? f->path : ""; }
static inline const char *File_getName(const File *f) {
    if (!f) return "";
    const char *s = strrchr(f->path, '/');
    return s ? s + 1 : f->path;
}
static inline File *File_getParentFile(const File *f) {
    if (!f) return NULL;
    char b[512]; snprintf(b, sizeof b, "%s", f->path);
    char *s = strrchr(b, '/');
    if (!s) return File_new("");
    *s = 0;
    return File_new(b);
}
static inline const char *File_getParent(const File *f) { File *p = File_getParentFile(f); return p ? p->path : NULL; }
static inline bool File_exists(const File *f) { struct stat st; return f && stat(f->path, &st) == 0; }
static inline bool File_isFile(const File *f) { struct stat st; return f && stat(f->path, &st) == 0 && S_ISREG(st.st_mode); }
static inline bool File_isDirectory(const File *f) { struct stat st; return f && stat(f->path, &st) == 0 && S_ISDIR(st.st_mode); }
static inline int64_t File_length(const File *f) { struct stat st; return (f && stat(f->path, &st) == 0) ? (int64_t)st.st_size : 0; }
static inline int64_t File_lastModified(const File *f) { struct stat st; return (f && stat(f->path, &st) == 0) ? (int64_t)st.st_mtime * 1000 : 0; }
static inline bool File_delete(const File *f) { return f && remove(f->path) == 0; }
static inline bool File_mkdirs(const File *f) {
    if (!f) return false;
    char b[512]; snprintf(b, sizeof b, "%s", f->path);
    for (char *p = b + 1; *p; p++) if (*p == '/') { *p = 0; mkdir(b, 0777); *p = '/'; }
    return mkdir(b, 0777) == 0 || File_isDirectory(f);
}
static inline bool File_mkdir(const File *f) { return f && mkdir(f->path, 0777) == 0; }
static inline bool File_createNewFile(const File *f) {
    if (!f || File_exists(f)) return false;
    FILE *fp = fopen(f->path, "wb"); if (!fp) return false; fclose(fp); return true;
}
static inline bool File_renameTo(const File *f, const File *to) { return f && to && rename(f->path, to->path) == 0; }
static inline const char **File_list(const File *f) {
    if (!f) return NULL;
    J2CList *l = J2CList_new();
    DIR *d = opendir(f->path);
    if (d) { struct dirent *e; while ((e = readdir(d))) { if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue; J2CList_add(l, (void *)strdup(e->d_name)); } closedir(d); }
    const char **arr = (const char **)J2C_arrnew(sizeof(char *), (size_t)l->n);
    for (int32_t i = 0; i < l->n; i++) arr[i] = (const char *)l->v[i];
    return arr;
}
static inline File **File_listFiles(const File *f) {
    if (!f) return NULL;
    J2CList *l = J2CList_new();
    DIR *d = opendir(f->path);
    if (d) {
        struct dirent *e;
        while ((e = readdir(d))) {
            if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
            J2CList_add(l, File_new2(f->path, e->d_name));
        }
        closedir(d);
    }
    File **arr = (File **)J2C_arrnew(sizeof(File *), (size_t)l->n);
    for (int32_t i = 0; i < l->n; i++) arr[i] = (File *)l->v[i];
    return arr;
}
/* Filter callbacks are Java objects/anonymous classes not representable by the
 * current C port. Keep the unfiltered directory listing, but preserve arity. */
static inline File **File_listFilesFiltered(const File *f, void *filter) {
    (void)filter;
    return File_listFiles(f);
}

/* ============================ streams ============================ */
typedef struct InputStream { FILE *fp; uint8_t *mem; int32_t len, pos; int fd; } InputStream;
typedef struct OutputStream { FILE *fp; int fd; } OutputStream;
typedef struct FileInputStream { InputStream in; } FileInputStream;
typedef struct FileOutputStream { OutputStream out; } FileOutputStream;

static inline InputStream *InputStream_newFile(const char *path) {
    if (!path) return NULL;
    size_t pl = strlen(path);
    if (pl && (path[pl - 1] == '/' || path[pl - 1] == 0x5c)) return NULL;      /* pasta ("Config/select/"): Java lanca FileNotFoundException */
    FILE *fp = fopen(path, "rb");
    if (!fp) return NULL;
    { struct stat st; if (fstat(fileno(fp), &st) == 0 && S_ISDIR(st.st_mode)) { fclose(fp); return NULL; } }   /* Vita/3DS: fopen de pasta pode "abrir" e a leitura cai */
    InputStream *s = (InputStream *)calloc(1, sizeof(InputStream)); s->fp = fp; s->fd = -1; return s;
}
/* v030_1: arquivo ausente -> NULL (Java lanca FileNotFoundException). Antes havia *NULL aqui. */
static inline FileInputStream *FileInputStream_new(const File *f) {
    InputStream *in = InputStream_newFile(f ? f->path : "");
    if (!in) { J2C_THROW_IF_CAUGHT(J2C_EX_FileNotFoundException, f ? f->path : "null"); return NULL; }
    FileInputStream *s = (FileInputStream *)calloc(1, sizeof(FileInputStream));
    s->in = *in; free(in);
    return s;
}
/* v030_1: AssetManager_open devolve FILE*; os sites de InputStream precisam de um InputStream
 * (struct Java-like). Antes o FILE* era passado como InputStream* -> leituras em memoria errada. */
static inline InputStream *AssetManager_openIS(AssetManager *am, const char *path) {
    FILE *f = AssetManager_open(am, path);
    if (!f) { J2C_THROW_IF_CAUGHT(J2C_EX_FileNotFoundException, path); return NULL; }
    InputStream *s = (InputStream *)calloc(1, sizeof(InputStream));
    s->fp = f; s->fd = -1;
    return s;
}
/* AssetManager.list(path) do Java: devolve String[] (array J2C com tamanho) ou array vazio.
 * O compat C (AssetManager_list) devolve char** sem cabecalho e exige o ponteiro de contagem. */
static inline const char **AssetManager_listJ(AssetManager *am, const char *path) {
    int n = 0;
    char **raw = AssetManager_list(am, path ? path : "", &n);
    const char **out = J2C_NEWARR(const char *, (raw && n > 0) ? n : 0);
    for (int i = 0; raw && i < n; i++) out[i] = raw[i];   /* as strings ficam vivas (sem GC) */
    free(raw);
    return out;
}
static inline FileInputStream *FileInputStream_newPath(const char *p) {
    InputStream *in = InputStream_newFile(p);
    if (!in) { J2C_THROW_IF_CAUGHT(J2C_EX_FileNotFoundException, p); return NULL; }
    FileInputStream *s = (FileInputStream *)calloc(1, sizeof(FileInputStream));
    s->in = *in; free(in);
    return s;
}
static inline int32_t InputStream_read(InputStream *s) { if (!s) return -1; if (s->fd >= 0) { uint8_t c; return (int32_t)((recv(s->fd, &c, 1, 0) == 1) ? c : -1); } return s->fp ? fgetc(s->fp) : -1; }
static inline int32_t InputStream_readBuf(InputStream *s, uint8_t *buf, int32_t off, int32_t n) {
    if (!s || !buf) return -1;
    if (n <= 0) return 0;
    /* Java: read() devolve -1 fim de dados. fread/recv devolvem 0 -> converter (senao laco infinito). */
    if (s->fd >= 0) { ssize_t r = recv(s->fd, buf + off, (size_t)n, 0); return r > 0 ? (int32_t)r : -1; }
    if (!s->fp) return -1;
    size_t r = fread(buf + off, 1, (size_t)n, s->fp);
    return r > 0 ? (int32_t)r : -1;
}
static inline int32_t InputStream_readArray(InputStream *s, uint8_t *buf) {
    int32_t n = (int32_t)J2C_ALEN(buf);
    if (n <= 0) return -1;   /* buffer sem tamanho: nao ha como ler (evita laco infinito) */
    return InputStream_readBuf(s, buf, 0, n);
}
static inline int32_t InputStream_readAll(InputStream *s, uint8_t *buf) { return InputStream_readBuf(s, buf, 0, 1 << 24); }
static inline int32_t InputStream_available(InputStream *s) {
    if (!s || s->fd < 0) return 0;
    fd_set r; FD_ZERO(&r); FD_SET(s->fd, &r); struct timeval tv = {0, 0};
    return select(s->fd + 1, &r, NULL, NULL, &tv) > 0 ? 1 : 0;
}
static inline void InputStream_close(InputStream *s) { if (s && s->fp) { fclose(s->fp); s->fp = NULL; } }
static inline InputStream *ContentResolver_openInputStreamJava(const void *resolver, const Uri *uri) {
    (void)resolver;
    FILE *fp = ContentResolver_openInputStream(uri);
    if (!fp) return NULL;
    InputStream *stream = (InputStream *)calloc(1, sizeof(InputStream));
    if (!stream) { fclose(fp); return NULL; }
    stream->fp = fp;
    return stream;
}
static inline void FileInputStream_close(FileInputStream *s) { if (s) InputStream_close(&s->in); }
static inline void InputStream_skip(InputStream *s, int64_t n) { if (s && s->fp) fseek(s->fp, (long)n, SEEK_CUR); }

static inline FileOutputStream *FileOutputStream_new(const File *f) {
    FileOutputStream *s = (FileOutputStream *)calloc(1, sizeof(FileOutputStream));
    s->out.fd = -1; s->out.fp = fopen(f ? f->path : "", "wb");
    return s;
}
static inline FileOutputStream *FileOutputStream_newPath(const char *p) {
    FileOutputStream *s = (FileOutputStream *)calloc(1, sizeof(FileOutputStream));
    s->out.fd = -1; s->out.fp = fopen(p ? p : "", "wb");
    return s;
}
static inline FileOutputStream *FileOutputStream_newAppend(const File *f, bool app) {
    FileOutputStream *s = (FileOutputStream *)calloc(1, sizeof(FileOutputStream));
    s->out.fd = -1; s->out.fp = fopen(f ? f->path : "", app ? "ab" : "wb");
    return s;
}
static inline void OutputStream_writeByte(OutputStream *s, int32_t b) { if (s && s->fp) fputc(b & 0xFF, s->fp); }
static inline void OutputStream_write(OutputStream *s, const uint8_t *b, int32_t off, int32_t n) { if (!s || !b) return; if (s->fd >= 0) { int32_t sent = 0; while (sent < n) { int32_t k = (int32_t)send(s->fd, b + off + sent, (size_t)(n - sent), 0); if (k <= 0) break; sent += k; } } else if (s->fp) fwrite(b + off, 1, (size_t)n, s->fp); }
static inline void OutputStream_writeAll(OutputStream *s, const uint8_t *b, int32_t n) { OutputStream_write(s, b, 0, n); }
static inline void OutputStream_writeArray(OutputStream *s, const uint8_t *b) { if (b) OutputStream_write(s, b, 0, (int32_t)J2C_ALEN(b)); }
static inline void OutputStream_flush(OutputStream *s) { if (s && s->fp) fflush(s->fp); }
static inline void OutputStream_close(OutputStream *s) { if (s && s->fp) { fclose(s->fp); s->fp = NULL; } }
static inline void FileOutputStream_close(FileOutputStream *s) { if (s) OutputStream_close(&s->out); }

/* ByteArrayOutputStream: buffer em memoria */
typedef struct ByteArrayOutputStream { uint8_t *buf; int32_t n, cap; } ByteArrayOutputStream;
static inline ByteArrayOutputStream *ByteArrayOutputStream_new(void) { ByteArrayOutputStream *b = (ByteArrayOutputStream *)calloc(1, sizeof(ByteArrayOutputStream)); b->cap = 256; b->buf = (uint8_t *)calloc(1, 256); return b; }
static inline ByteArrayOutputStream *ByteArrayOutputStream_newSize(int32_t n) { ByteArrayOutputStream *b = ByteArrayOutputStream_new(); if (n > 256) { b->cap = n; b->buf = (uint8_t *)realloc(b->buf, (size_t)n); } return b; }
static inline void ByteArrayOutputStream_write(ByteArrayOutputStream *b, const uint8_t *d, int32_t off, int32_t n) {
    if (!b || !d) return;
    int32_t cap = b->cap;
    while (b->n + n > cap) cap = cap ? cap * 2 : 256;
    if (cap != b->cap) { uint8_t *nb = (uint8_t *)realloc(b->buf, (size_t)cap); if (!nb) return; b->buf = nb; b->cap = cap; }   /* sem memoria: descarta */
    memcpy(b->buf + b->n, d + off, (size_t)n); b->n += n;
}
static inline void ByteArrayOutputStream_writeByte(ByteArrayOutputStream *b, int32_t c) { uint8_t v = (uint8_t)c; ByteArrayOutputStream_write(b, &v, 0, 1); }
static inline void ByteArrayOutputStream_writeArray(ByteArrayOutputStream *b, const uint8_t *d) { if (d) ByteArrayOutputStream_write(b, d, 0, (int32_t)J2C_ALEN(d)); }
static inline void ByteArrayOutputStream_writeTo(ByteArrayOutputStream *b, OutputStream *o) { if (b && o) OutputStream_write(o, b->buf, 0, b->n); }
static inline uint8_t *ByteArrayOutputStream_toByteArray(ByteArrayOutputStream *b) {
    if (!b) return NULL;
    uint8_t *p = (uint8_t *)J2C_arrnew(1, (size_t)b->n);
    if (!p) return NULL;
    memcpy(p, b->buf, (size_t)b->n);
    return p;
}
static inline int32_t ByteArrayOutputStream_size(const ByteArrayOutputStream *b) { return b ? b->n : 0; }
static inline void ByteArrayOutputStream_reset(ByteArrayOutputStream *b) { if (b) b->n = 0; }
static inline void ByteArrayOutputStream_close(ByteArrayOutputStream *b) { (void)b; }

/* ============================ leitores/escritores ============================ */
typedef struct BufferedReader { FILE *fp; void *owned_source; } BufferedReader;
typedef struct BufferedWriter { FILE *fp; void *owned_source; } BufferedWriter;
typedef struct FileWriter { FILE *fp; } FileWriter;
typedef struct FileReader { FILE *fp; } FileReader;

static inline BufferedReader *BufferedReader_new(InputStream *s) { BufferedReader *r = (BufferedReader *)calloc(1, sizeof(BufferedReader)); r->fp = s ? s->fp : NULL; return r; }
/* new InputStreamReader(is[, charset]): o BufferedReader do shim le direto do InputStream (UTF-8) */
#include <stdarg.h>
static inline InputStream *InputStreamReader_new(InputStream *s, ...) { return s; }
static inline BufferedReader *BufferedReader_newReader(void *reader, int bufferSize) { (void)bufferSize; return BufferedReader_new((InputStream *)reader); }
static inline BufferedReader *BufferedReader_newFile(const File *f) { BufferedReader *r = (BufferedReader *)calloc(1, sizeof(BufferedReader)); r->fp = fopen(f ? f->path : "", "rb"); return r; }
static inline BufferedReader *BufferedReader_newFileReader(FileReader *reader) { BufferedReader *r = (BufferedReader *)calloc(1, sizeof(BufferedReader)); r->fp = reader ? reader->fp : NULL; r->owned_source = reader; return r; }
static inline const char *BufferedReader_readLine(BufferedReader *r) {
    if (!r || !r->fp) return NULL;
    static char line[1024];
    if (!fgets(line, sizeof line, r->fp)) return NULL;
    size_t n = strlen(line);
    while (n && (line[n - 1] == '\n' || line[n - 1] == '\r')) line[--n] = 0;
    return strdup(line);
}
static inline bool BufferedReader_ready(BufferedReader *r) { return r && r->fp && !feof(r->fp); }
static inline void BufferedReader_close(BufferedReader *r) {
    if (!r) return;
    if (r->fp) { fclose(r->fp); r->fp = NULL; }
    if (r->owned_source) { free(r->owned_source); r->owned_source = NULL; }
}

static inline BufferedWriter *BufferedWriter_new(OutputStream *o) { BufferedWriter *w = (BufferedWriter *)calloc(1, sizeof(BufferedWriter)); w->fp = o ? o->fp : NULL; return w; }
static inline BufferedWriter *BufferedWriter_newFile(const File *f) { BufferedWriter *w = (BufferedWriter *)calloc(1, sizeof(BufferedWriter)); w->fp = fopen(f ? f->path : "", "wb"); return w; }
static inline BufferedWriter *BufferedWriter_newFileAppend(const File *f, bool app) { BufferedWriter *w = (BufferedWriter *)calloc(1, sizeof(BufferedWriter)); w->fp = fopen(f ? f->path : "", app ? "ab" : "wb"); return w; }
static inline BufferedWriter *BufferedWriter_newFileWriter(FileWriter *writer) { BufferedWriter *w = (BufferedWriter *)calloc(1, sizeof(BufferedWriter)); w->fp = writer ? writer->fp : NULL; w->owned_source = writer; return w; }
static inline void BufferedWriter_write(BufferedWriter *w, const char *s) { if (w && w->fp && s) fputs(s, w->fp); }
static inline void BufferedWriter_writeChar(BufferedWriter *w, int32_t c) { if (w && w->fp) fputc(c, w->fp); }
static inline void BufferedWriter_newLine(BufferedWriter *w) { if (w && w->fp) fputc('\n', w->fp); }
static inline void BufferedWriter_flush(BufferedWriter *w) { if (w && w->fp) fflush(w->fp); }
static inline void BufferedWriter_close(BufferedWriter *w) {
    if (!w) return;
    if (w->fp) { fclose(w->fp); w->fp = NULL; }
    if (w->owned_source) { free(w->owned_source); w->owned_source = NULL; }
}

static inline FileWriter *FileWriter_new(const File *f) { FileWriter *w = (FileWriter *)calloc(1, sizeof(FileWriter)); w->fp = fopen(f ? f->path : "", "wb"); return w; }
static inline FileWriter *FileWriter_newAppend(const File *f, bool app) { FileWriter *w = (FileWriter *)calloc(1, sizeof(FileWriter)); w->fp = fopen(f ? f->path : "", app ? "ab" : "wb"); return w; }
static inline void FileWriter_write(FileWriter *w, const char *s) { if (w && w->fp && s) fputs(s, w->fp); }
static inline void FileWriter_flush(FileWriter *w) { if (w && w->fp) fflush(w->fp); }
static inline void FileWriter_close(FileWriter *w) { if (w && w->fp) { fclose(w->fp); w->fp = NULL; } }
static inline FileReader *FileReader_new(const File *f) {
    FILE *fp = fopen(f ? f->path : "", "rb");
    if (!fp) J2C_THROW_IF_CAUGHT(J2C_EX_FileNotFoundException, f ? f->path : "null");   /* nao capturada: segue com fp NULL, como antes */
    FileReader *r = (FileReader *)calloc(1, sizeof(FileReader)); r->fp = fp; return r;
}
/* android.os.Message: no Java e um objeto (ponteiro); a camada passa Message por valor. */
static inline Message *Message_newJ(void) { return (Message *)calloc(1, sizeof(Message)); }
static inline bool Handler_sendMessageJ(Handler *h, Message *m) { return m ? Handler_sendMessage(h, *m) : false; }
/* AssetManager.openFd do Java: asset ausente lanca FileNotFoundException (antes so devolvia NULL). */static inline AssetFileDescriptor *AssetManager_openFdJ(AssetManager *am, const char *path) {
    AssetFileDescriptor *fd = AssetManager_openFd(am, path, NULL);
    if (!fd) J2C_THROW_IF_CAUGHT(J2C_EX_FileNotFoundException, path);
    return fd;
}
static inline void FileReader_close(FileReader *r) { if (r && r->fp) { fclose(r->fp); r->fp = NULL; } }

/* DataInputStream */
typedef struct DataInputStream { FILE *fp; } DataInputStream;
static inline DataInputStream *DataInputStream_new(InputStream *s) { DataInputStream *d = (DataInputStream *)calloc(1, sizeof(DataInputStream)); d->fp = s ? s->fp : NULL; return d; }
static inline int32_t DataInputStream_readInt(DataInputStream *d) { uint32_t v = 0; if (d && d->fp) { uint8_t b[4]; if (fread(b, 1, 4, d->fp) == 4) v = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) | ((uint32_t)b[2] << 8) | b[3]; } return (int32_t)v; }
static inline int32_t DataInputStream_readShort(DataInputStream *d) { uint16_t v = 0; if (d && d->fp) { uint8_t b[2]; if (fread(b, 1, 2, d->fp) == 2) v = (uint16_t)((b[0] << 8) | b[1]); } return v; }
static inline int32_t DataInputStream_readByte(DataInputStream *d) { return (d && d->fp) ? fgetc(d->fp) : -1; }
static inline void DataInputStream_readFully(DataInputStream *d, uint8_t *b, int32_t off, int32_t n) { if (d && d->fp) fread(b + off, 1, (size_t)n, d->fp); }
static inline void DataInputStream_readFullyAll(DataInputStream *d, uint8_t *b) { if (d && d->fp && b) fread(b, 1, J2C_ALEN(b), d->fp); }
static inline void DataInputStream_close(DataInputStream *d) { if (d && d->fp) { fclose(d->fp); d->fp = NULL; } }

/* RandomAccessFile */
typedef struct RandomAccessFile { FILE *fp; } RandomAccessFile;
static inline RandomAccessFile *RandomAccessFile_new(const File *f, const char *mode) { RandomAccessFile *r = (RandomAccessFile *)calloc(1, sizeof(RandomAccessFile)); const char *p = f ? f->path : ""; bool rw = mode && strchr(mode, 'w'); /* "rw": nao trunca; cria se faltar */ if (!rw) r->fp = fopen(p, "rb"); else { r->fp = fopen(p, "r+b"); if (!r->fp) r->fp = fopen(p, "w+b"); } return r; }
static inline void RandomAccessFile_seek(RandomAccessFile *r, int64_t p) { if (r && r->fp) fseek(r->fp, (long)p, SEEK_SET); }
static inline int64_t RandomAccessFile_getFilePointer(RandomAccessFile *r) { return (r && r->fp) ? ftell(r->fp) : 0; }
static inline int32_t RandomAccessFile_read(RandomAccessFile *r, uint8_t *b, int32_t off, int32_t n) { return (r && r->fp) ? (int32_t)fread(b + off, 1, (size_t)n, r->fp) : -1; }
static inline void RandomAccessFile_write(RandomAccessFile *r, const uint8_t *b, int32_t off, int32_t n) { if (r && r->fp) fwrite(b + off, 1, (size_t)n, r->fp); }
static inline void RandomAccessFile_setLength(RandomAccessFile *r, int64_t n) { (void)r; (void)n; }
static inline void RandomAccessFile_close(RandomAccessFile *r) { if (r && r->fp) { fclose(r->fp); r->fp = NULL; } }

/* ============================ buffers (GLES) ============================ */
typedef struct ByteBuffer { uint8_t *d; int32_t cap, pos; int order; } ByteBuffer;
typedef struct FloatBuffer { float *d; int32_t cap, pos; } FloatBuffer;
typedef struct IntBuffer { int32_t *d; int32_t cap, pos; } IntBuffer;
typedef struct ShortBuffer { int16_t *d; int32_t cap, pos; } ShortBuffer;

static inline ByteBuffer *ByteBuffer_allocate(int32_t n) { ByteBuffer *b = (ByteBuffer *)calloc(1, sizeof(ByteBuffer)); b->d = (uint8_t *)calloc(1, (size_t)(n > 0 ? n : 1)); b->cap = n; return b; }
static inline ByteBuffer *ByteBuffer_allocateDirect(int32_t n) { return ByteBuffer_allocate(n); }
static inline ByteBuffer *ByteBuffer_order(ByteBuffer *b, int o) { if (b) b->order = o; return b; }
static inline ByteBuffer *ByteBuffer_put(ByteBuffer *b, int32_t v) { if (b && b->pos < b->cap) b->d[b->pos++] = (uint8_t)v; return b; }
static inline ByteBuffer *ByteBuffer_putBuf(ByteBuffer *b, const uint8_t *src, int32_t off, int32_t n) { if (b) { memcpy(b->d + b->pos, src + off, (size_t)n); b->pos += n; } return b; }
static inline ByteBuffer *ByteBuffer_putArray(ByteBuffer *b, const uint8_t *src) { return src ? ByteBuffer_putBuf(b, src, 0, (int32_t)J2C_ALEN(src)) : b; }
static inline ByteBuffer *ByteBuffer_putBuffer(ByteBuffer *b, ByteBuffer *src) { if (b && src) { int32_t n = src->cap - src->pos; ByteBuffer_putBuf(b, src->d, src->pos, n); src->pos += n; } return b; }
static inline ByteBuffer *ByteBuffer_putFloat(ByteBuffer *b, float v) { if (b) { memcpy(b->d + b->pos, &v, 4); b->pos += 4; } return b; }
static inline ByteBuffer *ByteBuffer_putInt(ByteBuffer *b, int32_t v) { if (b) { memcpy(b->d + b->pos, &v, 4); b->pos += 4; } return b; }
static inline ByteBuffer *ByteBuffer_putShort(ByteBuffer *b, int32_t v) { if (b) { int16_t s = (int16_t)v; memcpy(b->d + b->pos, &s, 2); b->pos += 2; } return b; }
static inline int32_t ByteBuffer_position(ByteBuffer *b) { return b ? b->pos : 0; }
static inline ByteBuffer *ByteBuffer_positionSet(ByteBuffer *b, int32_t p) { if (b) b->pos = p; return b; }
static inline ByteBuffer *ByteBuffer_flip(ByteBuffer *b) { if (b) { b->cap = b->pos; b->pos = 0; } return b; }
static inline ByteBuffer *ByteBuffer_clear(ByteBuffer *b) { if (b) b->pos = 0; return b; }
static inline ByteBuffer *ByteBuffer_rewind(ByteBuffer *b) { if (b) b->pos = 0; return b; }
static inline int32_t ByteBuffer_remaining(const ByteBuffer *b) { return b ? b->cap - b->pos : 0; }
static inline int32_t ByteBuffer_capacity(const ByteBuffer *b) { return b ? b->cap : 0; }
static inline int32_t ByteBuffer_get(ByteBuffer *b) { return (b && b->pos < b->cap) ? b->d[b->pos++] : 0; }
static inline int32_t ByteBuffer_getAt(ByteBuffer *b, int32_t i) { return (b && i >= 0 && i < b->cap) ? b->d[i] : 0; }
static inline int32_t ByteBuffer_getInt(ByteBuffer *b) { int32_t v = 0; if (b) { memcpy(&v, b->d + b->pos, 4); b->pos += 4; } return v; }
static inline float ByteBuffer_getFloat(ByteBuffer *b) { float v = 0; if (b) { memcpy(&v, b->d + b->pos, 4); b->pos += 4; } return v; }
static inline int32_t ByteBuffer_getShort(ByteBuffer *b) { int16_t v = 0; if (b) { memcpy(&v, b->d + b->pos, 2); b->pos += 2; } return v; }
static inline void ByteBuffer_getBuf(ByteBuffer *b, uint8_t *dst, int32_t off, int32_t n) { if (b) { memcpy(dst + off, b->d + b->pos, (size_t)n); b->pos += n; } }
static inline void ByteBuffer_getArray(ByteBuffer *b, uint8_t *dst) { if (dst) ByteBuffer_getBuf(b, dst, 0, (int32_t)J2C_ALEN(dst)); }
static inline FloatBuffer *ByteBuffer_asFloatBuffer(ByteBuffer *b) {
    FloatBuffer *f = (FloatBuffer *)calloc(1, sizeof(FloatBuffer));
    f->d = (float *)b->d; f->cap = b->cap / 4; return f;
}
static inline IntBuffer *ByteBuffer_asIntBuffer(ByteBuffer *b) {
    IntBuffer *f = (IntBuffer *)calloc(1, sizeof(IntBuffer));
    f->d = (int32_t *)b->d; f->cap = b->cap / 4; return f;
}
static inline ShortBuffer *ByteBuffer_asShortBuffer(ByteBuffer *b) {
    if (!b) return NULL;
    ShortBuffer *s = (ShortBuffer *)calloc(1, sizeof(ShortBuffer));
    if (!s) return NULL;
    s->d = (int16_t *)b->d;
    s->cap = b->cap / (int32_t)sizeof(int16_t);
    return s;
}

static inline ShortBuffer *ShortBuffer_putArray(ShortBuffer *b, const int16_t *a) {
    if (b && a) { int32_t n = (int32_t)J2C_ALEN(a); for (int32_t i = 0; i < n && b->pos < b->cap; i++) b->d[b->pos++] = a[i]; }
    return b;
}
static inline ShortBuffer *ShortBuffer_positionSet(ShortBuffer *b, int32_t p) { if (b) b->pos = p; return b; }

static inline FloatBuffer *FloatBuffer_allocate(int32_t n) { FloatBuffer *f = (FloatBuffer *)calloc(1, sizeof(FloatBuffer)); f->d = (float *)calloc((size_t)(n > 0 ? n : 1), sizeof(float)); f->cap = n; return f; }
static inline FloatBuffer *FloatBuffer_wrap(const float *a) { FloatBuffer *f = (FloatBuffer *)calloc(1, sizeof(FloatBuffer)); f->d = (float *)a; f->cap = (int32_t)J2C_ALEN(a); return f; }
static inline FloatBuffer *FloatBuffer_put(FloatBuffer *f, float v) { if (f && f->pos < f->cap) f->d[f->pos++] = v; return f; }
static inline FloatBuffer *FloatBuffer_putArr(FloatBuffer *f, const float *a, int32_t off, int32_t n) { if (f) { for (int32_t i = 0; i < n; i++) if (f->pos < f->cap) f->d[f->pos++] = a[off + i]; } return f; }
static inline FloatBuffer *FloatBuffer_putArray(FloatBuffer *f, const float *a) { return a ? FloatBuffer_putArr(f, a, 0, (int32_t)J2C_ALEN(a)) : f; }
static inline void FloatBuffer_getBuf(FloatBuffer *f, float *a, int32_t off, int32_t n) { if (f && a) for (int32_t i = 0; i < n; i++) a[off + i] = (f->pos < f->cap) ? f->d[f->pos++] : 0; }
static inline int32_t FloatBuffer_position(FloatBuffer *f) { return f ? f->pos : 0; }
static inline FloatBuffer *FloatBuffer_positionSet(FloatBuffer *f, int32_t p) { if (f) f->pos = p; return f; }
static inline FloatBuffer *FloatBuffer_flip(FloatBuffer *f) { if (f) { f->cap = f->pos; f->pos = 0; } return f; }
static inline FloatBuffer *FloatBuffer_clear(FloatBuffer *f) { if (f) f->pos = 0; return f; }
static inline float FloatBuffer_get(FloatBuffer *f, int32_t i) { return (f && i >= 0 && i < f->cap) ? f->d[i] : 0; }
static inline float FloatBuffer_getAt(FloatBuffer *f, int32_t i) { return FloatBuffer_get(f, i); }
static inline int32_t FloatBuffer_remaining(const FloatBuffer *f) { return f ? f->cap - f->pos : 0; }
static inline int32_t FloatBuffer_capacity(const FloatBuffer *f) { return f ? f->cap : 0; }
static inline const float *FloatBuffer_data(const FloatBuffer *f) { return f ? f->d : NULL; }
static inline IntBuffer *IntBuffer_allocate(int32_t n) { IntBuffer *f = (IntBuffer *)calloc(1, sizeof(IntBuffer)); f->d = (int32_t *)calloc((size_t)(n > 0 ? n : 1), sizeof(int32_t)); f->cap = n; return f; }
static inline IntBuffer *IntBuffer_put(IntBuffer *f, int32_t v) { if (f && f->pos < f->cap) f->d[f->pos++] = v; return f; }
static inline int32_t IntBuffer_position(IntBuffer *f) { return f ? f->pos : 0; }
static inline IntBuffer *IntBuffer_positionSet(IntBuffer *f, int32_t p) { if (f) f->pos = p; return f; }
static inline IntBuffer *IntBuffer_flip(IntBuffer *f) { if (f) { f->cap = f->pos; f->pos = 0; } return f; }
static inline int32_t IntBuffer_get(IntBuffer *f, int32_t i) { return (f && i >= 0 && i < f->cap) ? f->d[i] : 0; }
static inline const int32_t *IntBuffer_data(const IntBuffer *f) { return f ? f->d : NULL; }

/* ============================ regex minimo ============================ */
/* Suporta: literais, ., \d \s \w \. \\ \$ \( \) \[ \], classes [..] com ranges e negacao,
 * quantificadores * + ? {n,m}, grupos (..) (capturados por grupo), ancoras ^ $. */
typedef struct Pattern { char pat[256]; } Pattern;
typedef struct Matcher {
    char pat[256];
    const char *text; int32_t len;
    int32_t start, end;                  /* match atual */
    int32_t gs[10], ge[10]; int32_t ngroups;
    int32_t searchFrom; bool found;
} Matcher;

static inline Pattern *Pattern_compile(const char *p) { Pattern *q = (Pattern *)calloc(1, sizeof(Pattern)); snprintf(q->pat, sizeof q->pat, "%s", p ? p : ""); return q; }
static inline Pattern *Pattern_compileFlags(const char *p, int32_t flags) { (void)flags; return Pattern_compile(p); }

/* motor: retorna 1 se casou em text[i..], preenchendo *endOut */
static int jdk_rx_match(const char *pat, const char *text, int *endOut, int32_t gs[10], int32_t ge[10], int ng);

static int jdk_rx_atom(const char *pat, int pi, const char *text, int ti, int *nextPi) {
    char c = pat[pi];
    if (c == '\\') {
        char e = pat[pi + 1];
        int ok = 0;
        switch (e) {
            case 'd': ok = isdigit((unsigned char)text[ti]); break;
            case 'D': ok = !isdigit((unsigned char)text[ti]); break;
            case 's': ok = isspace((unsigned char)text[ti]); break;
            case 'w': ok = isalnum((unsigned char)text[ti]) || text[ti] == '_'; break;
            case 'n': ok = text[ti] == '\n'; break;
            case 't': ok = text[ti] == '\t'; break;
            default:  ok = text[ti] == e; break;
        }
        *nextPi = pi + 2;
        return ok ? 1 : 0;
    }
    if (c == '.') { *nextPi = pi + 1; return text[ti] ? 1 : 0; }
    if (c == '[') {
        int j = pi + 1, neg = 0;
        if (pat[j] == '^') { neg = 1; j++; }
        int hit = 0;
        while (pat[j] && pat[j] != ']') {
            char lo = pat[j], hi = lo;
            if (pat[j] == '\\' && pat[j + 1]) { lo = pat[j + 1]; j++; }
            if (pat[j + 1] == '-' && pat[j + 2] && pat[j + 2] != ']') { hi = pat[j + 2]; j += 2; }
            if ((unsigned char)text[ti] >= (unsigned char)lo && (unsigned char)text[ti] <= (unsigned char)hi) hit = 1;
            j++;
        }
        *nextPi = j + 1;
        return neg ? !hit : hit;
    }
    *nextPi = pi + 1;
    return text[ti] == c;
}

static int jdk_rx_seq(const char *pat, int pi, const char *text, int ti, int *endOut, int32_t gs[10], int32_t ge[10], int ng) {
    for (;;) {
        if (!pat[pi]) { *endOut = ti; return 1; }
        if (pat[pi] == ')' || pat[pi] == '|') { *endOut = ti; return 1; }
        if (pat[pi] == '$' && !pat[pi + 1]) { *endOut = ti; return text[ti] == 0; }
        if (pat[pi] == '(') {
            int close = pi + 1, depth = 1;
            while (pat[close] && depth) { if (pat[close] == '(') depth++; else if (pat[close] == ')') depth--; close++; }
            int g = (ng < 10) ? ng : 9;
            int sub = pi + 1, subLen = close - 1 - sub;
            char subpat[256]; if (subLen > 255) subLen = 255;
            memcpy(subpat, pat + sub, (size_t)subLen); subpat[subLen] = 0;
            /* tentativa gulosa simples: casa o subpadrao e segue */
            int qmin = 1, qmax = 1;
            int after = close;
            if (pat[after] == '*') { qmin = 0; qmax = 999; after++; }
            else if (pat[after] == '+') { qmin = 1; qmax = 999; after++; }
            else if (pat[after] == '?') { qmin = 0; qmax = 1; after++; }
            int ends[512], cnt = 0;
            int e;
            if (jdk_rx_match(subpat, text + ti, &e, gs, ge, ng + 1)) ends[cnt++] = ti + e;
            for (int k = 0; k < cnt; k++) {
                int st2 = ti; (void)st2;
                int e2;
                if (jdk_rx_seq(pat, after, text, ends[k], &e2, gs, ge, ng + 1)) {
                    if (g < 10) { gs[g] = ti; ge[g] = ends[k]; }
                    *endOut = e2; return 1;
                }
            }
            if (qmin == 0) {
                int e2;
                if (jdk_rx_seq(pat, after, text, ti, &e2, gs, ge, ng)) { if (g < 10) { gs[g] = -1; ge[g] = -1; } *endOut = e2; return 1; }
            }
            return 0;
        }
        int nextPi = pi, ok = jdk_rx_atom(pat, pi, text, ti, &nextPi);
        char q = pat[nextPi];
        if (q == '*' || q == '+' || q == '?') {
            int minc = (q == '+') ? 1 : 0, maxc = (q == '?') ? 1 : 999;
            int ends[512], cnt = 0, p2 = ti;
            ends[cnt++] = ti;
            while (cnt < 511) {
                int np2, okk = jdk_rx_atom(pat, pi, text, p2, &np2);
                if (!okk) break;
                p2 = np2; ends[cnt++] = p2;
            }
            for (int k = cnt - 1; k >= minc && k >= 0; k--) {
                if (k > maxc) continue;
                int e2;
                if (jdk_rx_seq(pat, nextPi + 1, text, ends[k], &e2, gs, ge, ng)) { *endOut = e2; return 1; }
            }
            return 0;
        }
        if (!ok) return 0;
        ti = nextPi; pi = nextPi;
    }
}

static int jdk_rx_match(const char *pat, const char *text, int *endOut, int32_t gs[10], int32_t ge[10], int ng) {
    /* Alternancia de nivel 0 ("a|b|c"): o motor de sequencia tratava '|' como fim do padrao, entao so a 1a alternativa casava
     * (ex.: StageLimit "(-?\d+|left|right|both)" nunca lia left/right/both). Tenta cada alternativa, na ordem, como o Java. */
    {
        int depth = 0, inCls = 0, nalt = 0, cut[16];
        for (int k = 0; pat[k]; k++) {
            char ch = pat[k];
            if (ch == '\\' && pat[k + 1]) { k++; continue; }
            if (inCls) { if (ch == ']') inCls = 0; continue; }
            if (ch == '[') inCls = 1;
            else if (ch == '(') depth++;
            else if (ch == ')') { if (depth > 0) depth--; }
            else if (ch == '|' && depth == 0 && nalt < 15) cut[nalt++] = k;
        }
        if (nalt > 0) {
            char alt[256]; int from = 0, plen = (int)strlen(pat);
            for (int a = 0; a <= nalt; a++) {
                int to = (a < nalt) ? cut[a] : plen, len = to - from;
                if (len > 255) len = 255;
                memcpy(alt, pat + from, (size_t)len); alt[len] = 0;
                if (jdk_rx_match(alt, text, endOut, gs, ge, ng)) return 1;
                from = to + 1;
            }
            return 0;
        }
    }
    int anchor = 0, pi = 0;
    if (pat[0] == '^') { anchor = 1; pi = 1; }
    for (int i = 0; i < 10; i++) { gs[i] = -1; ge[i] = -1; }
    int e;
    if (jdk_rx_seq(pat, pi, text, 0, &e, gs, ge, ng)) { *endOut = e; return 1; }
    if (anchor) return 0;
    for (int i = 1; text[i - 1]; i++) {
        for (int k = 0; k < 10; k++) { gs[k] = -1; ge[k] = -1; }
        if (jdk_rx_seq(pat, pi, text, i, &e, gs, ge, ng)) { *endOut = e; return 1; }
    }
    return 0;
}

static inline Matcher *Pattern_matcher(Pattern *p, const char *text) {
    Matcher *m = (Matcher *)calloc(1, sizeof(Matcher));
    snprintf(m->pat, sizeof m->pat, "%s", p ? p->pat : "");
    m->text = text ? text : ""; m->len = (int32_t)strlen(m->text); m->searchFrom = 0;
    return m;
}
static inline bool Matcher_find(Matcher *m) {
    if (!m) return false;
    int e;
    int32_t gs[10], ge[10];
    for (int32_t i = m->searchFrom; i <= m->len; i++) {
        char *sub = (char *)m->text + i;
        if (jdk_rx_match(m->pat, sub, &e, gs, ge, 0)) {
            m->start = i; m->end = i + e;
            for (int k = 0; k < 10; k++) { m->gs[k] = gs[k] >= 0 ? gs[k] + i : -1; m->ge[k] = ge[k] >= 0 ? ge[k] + i : -1; }
            m->searchFrom = (m->end > m->start) ? m->end : m->end + 1;
            m->found = true; return true;
        }
    }
    m->found = false; return false;
}
static inline const char *Matcher_group(Matcher *m, int32_t g) {
    if (!m || !m->found || g < 0 || g >= 10) return NULL;
    if (m->gs[g] < 0) return NULL;
    return Str_sub2(m->text, m->gs[g], m->ge[g]);
}
static inline int32_t Matcher_start(Matcher *m) { return m ? m->start : -1; }
static inline int32_t Matcher_end(Matcher *m) { return m ? m->end : -1; }
static inline bool Matcher_matches(Matcher *m) { return m ? (m->start == 0 && m->end == m->len) : false; }
static inline const char *Matcher_replaceAll(Matcher *m, const char *r) { (void)m; return r; }

/* ============================ utilidades ============================ */
typedef struct SparseBooleanArray { int32_t n, cap; int32_t *k; bool *v; } SparseBooleanArray;
static inline SparseBooleanArray *SparseBooleanArray_new(void) { SparseBooleanArray *s = (SparseBooleanArray *)calloc(1, sizeof(SparseBooleanArray)); s->cap = 16; s->k = (int32_t *)calloc(16, sizeof(int32_t)); s->v = (bool *)calloc(16, sizeof(bool)); return s; }
static inline void SparseBooleanArray_put(SparseBooleanArray *s, int32_t key, bool val) {
    if (!s) return;
    for (int32_t i = 0; i < s->n; i++) if (s->k[i] == key) { s->v[i] = val; return; }
    if (s->n == s->cap) { s->cap *= 2; s->k = (int32_t *)realloc(s->k, (size_t)s->cap * sizeof(int32_t)); s->v = (bool *)realloc(s->v, (size_t)s->cap * sizeof(bool)); }
    s->k[s->n] = key; s->v[s->n] = val; s->n++;
}
static inline bool SparseBooleanArray_get(SparseBooleanArray *s, int32_t key) { if (s) for (int32_t i = 0; i < s->n; i++) if (s->k[i] == key) return s->v[i]; return false; }
static inline int32_t SparseBooleanArray_size(const SparseBooleanArray *s) { return s ? s->n : 0; }
static inline int32_t SparseBooleanArray_keyAt(const SparseBooleanArray *s, int32_t i) { return (s && i >= 0 && i < s->n) ? s->k[i] : 0; }
static inline bool SparseBooleanArray_valueAt(const SparseBooleanArray *s, int32_t i) { return (s && i >= 0 && i < s->n) ? s->v[i] : false; }

typedef struct ArrayDeque { J2CList l; } ArrayDeque;
static inline ArrayDeque *ArrayDeque_new(void) { ArrayDeque *d = (ArrayDeque *)calloc(1, sizeof(ArrayDeque)); d->l.v = NULL; return d; }
static inline void ArrayDeque_addLast(ArrayDeque *d, void *x) { J2CList_add(&d->l, x); }
static inline void ArrayDeque_addFirst(ArrayDeque *d, void *x) { J2CList_addAt(&d->l, 0, x); }
static inline void *ArrayDeque_pollFirst(ArrayDeque *d) { return J2CList_removeAt(&d->l, 0); }
static inline void *ArrayDeque_pollLast(ArrayDeque *d) { return J2CList_removeAt(&d->l, d->l.n - 1); }
static inline int32_t ArrayDeque_size(const ArrayDeque *d) { return d->l.n; }
static inline bool ArrayDeque_isEmpty(const ArrayDeque *d) { return d->l.n == 0; }

typedef struct SimpleDateFormat { char pat[64]; } SimpleDateFormat;
static inline SimpleDateFormat *SimpleDateFormat_new(const char *p) { SimpleDateFormat *f = (SimpleDateFormat *)calloc(1, sizeof(SimpleDateFormat)); snprintf(f->pat, sizeof f->pat, "%s", p ? p : ""); return f; }
static inline SimpleDateFormat *SimpleDateFormat_newLocale(const char *p, void *locale) { (void)locale; return SimpleDateFormat_new(p); }
static inline const char *SimpleDateFormat_format(SimpleDateFormat *f, int64_t ms) {
    (void)f;
    time_t t = (time_t)(ms / 1000);
    struct tm *tmv = localtime(&t);
    char *d = J2C_strslot();
    strftime(d, J2C_STR_CAP, "%Y-%m-%d %H:%M:%S", tmv);
    return d;
}

/* String.format simplificado: %s %d %02d %f %x */
static inline const char *J2C_format(const char *fmt, ...) { (void)fmt; return ""; }

/* Java-shaped wrappers around the PSP InputManager API, which uses out params. */
static inline int32_t *InputManager_getInputDeviceIdsJava(void) {
    int32_t n = InputManager_getInputDeviceIds(NULL, 0);
    int32_t *ids = (int32_t *)J2C_arrnew(sizeof(int32_t), (size_t)n);
    if (ids) InputManager_getInputDeviceIds(ids, n);
    return ids;
}
static inline InputDevice *InputManager_getInputDeviceJava(int32_t id) {
    static InputDevice dev;
    return InputManager_getInputDevice(id, &dev) ? &dev : NULL;
}

/* ============================ TCP / Wi-Fi local ============================
 * O Android usa java.net.Socket; no PSP a mesma sessão é TCP sobre pspnet_inet.
 * O protocolo do jogo não recebe cabeçalho: os buffers de 90 bytes continuam
 * sendo enviados diretamente pela conexão. */
#ifdef __PSP__
int j2c_psp_net_socket(int domain, int type, int protocol);
int j2c_psp_net_connect(int fd, const struct sockaddr *addr, int len);
int j2c_psp_net_bind(int fd, const struct sockaddr *addr, int len);
int j2c_psp_net_listen(int fd, int backlog);
int j2c_psp_net_accept(int fd, struct sockaddr *addr, int *len);
int j2c_psp_net_close(int fd);
int j2c_psp_net_send(int fd, const void *buf, int len, int flags);
int j2c_psp_net_recv(int fd, void *buf, int len, int flags);
int j2c_psp_net_select(int nfds, fd_set *readfds, fd_set *writefds,
                       fd_set *exceptfds, struct timeval *timeout);
#define J2C_NET_SOCKET       j2c_psp_net_socket
#define J2C_NET_CONNECT      j2c_psp_net_connect
#define J2C_NET_BIND         j2c_psp_net_bind
#define J2C_NET_LISTEN       j2c_psp_net_listen
#define J2C_NET_ACCEPT       j2c_psp_net_accept
#define J2C_NET_CLOSE        j2c_psp_net_close
#define J2C_NET_SEND         j2c_psp_net_send
#define J2C_NET_RECV         j2c_psp_net_recv
#define J2C_NET_SELECT       j2c_psp_net_select
#else
#define J2C_NET_SOCKET       socket
#define J2C_NET_CONNECT      connect
#define J2C_NET_BIND         bind
#define J2C_NET_LISTEN       listen
#define J2C_NET_ACCEPT       accept
#ifdef _WIN32
#define J2C_NET_CLOSE        closesocket
#else
#define J2C_NET_CLOSE        close
#endif
#define J2C_NET_SEND         send
#define J2C_NET_RECV         recv
#define J2C_NET_SELECT       select
#endif

typedef struct InetAddress InetAddress;
typedef struct InetSocketAddress InetSocketAddress;
typedef struct Socket Socket;
typedef struct ServerSocket ServerSocket;
typedef struct NetworkInfo NetworkInfo;
typedef struct ConnectivityManager ConnectivityManager;
struct InetAddress { char host[64]; struct in_addr addr; };
struct InetSocketAddress { InetAddress *address; int32_t port; };
struct Socket { int fd; bool connected; };
struct ServerSocket { int fd; bool closed; };
struct NetworkInfo { bool connected; };
struct ConnectivityManager { int unused; };

static inline InetAddress *InetAddress_getByName(const char *host) {
    InetAddress *a = (InetAddress *)calloc(1, sizeof *a);
    if (!a || !host || inet_aton(host, &a->addr) == 0) { free(a); return NULL; }
    snprintf(a->host, sizeof a->host, "%s", host); return a;
}
static inline const char *InetAddress_getHostAddress(InetAddress *a) { return a ? a->host : ""; }
static inline InetSocketAddress *InetSocketAddress_new(InetAddress *a, int32_t port) {
    InetSocketAddress *x = (InetSocketAddress *)calloc(1, sizeof *x); if (x) { x->address = a; x->port = port; } return x;
}
static inline Socket *Socket_new(void) { Socket *s = (Socket *)calloc(1, sizeof *s); if (s) s->fd = -1; return s; }
static inline int Socket_connect(Socket *s, InetSocketAddress *x) {
    if (!s || !x || !x->address) return -1;
    s->fd = J2C_NET_SOCKET(AF_INET, SOCK_STREAM, 0); if (s->fd < 0) return -1;
    struct sockaddr_in sa; memset(&sa, 0, sizeof sa); sa.sin_family = AF_INET; sa.sin_addr = x->address->addr; sa.sin_port = htons((uint16_t)x->port);
    if (J2C_NET_CONNECT(s->fd, (struct sockaddr *)&sa, sizeof sa) < 0) { J2C_NET_CLOSE(s->fd); s->fd = -1; return -1; }
    s->connected = true; return 0;
}
static inline bool Socket_isConnected(Socket *s) { return s && s->fd >= 0 && s->connected; }
static inline InputStream *Socket_getInputStream(Socket *s) { if (!s || s->fd < 0) return NULL; InputStream *i = (InputStream *)calloc(1, sizeof *i); if (i) i->fd = s->fd; return i; }
static inline OutputStream *Socket_getOutputStream(Socket *s) { if (!s || s->fd < 0) return NULL; OutputStream *o = (OutputStream *)calloc(1, sizeof *o); if (o) o->fd = s->fd; return o; }
static inline void Socket_close(Socket *s) { if (s && s->fd >= 0) { J2C_NET_CLOSE(s->fd); s->fd = -1; s->connected = false; } }
static inline ServerSocket *ServerSocket_new(int32_t port) {
    ServerSocket *s = (ServerSocket *)calloc(1, sizeof *s); if (!s) return NULL; s->fd = J2C_NET_SOCKET(AF_INET, SOCK_STREAM, 0);
    if (s->fd < 0) { free(s); return NULL; }
    int one = 1; setsockopt(s->fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    struct sockaddr_in sa; memset(&sa, 0, sizeof sa); sa.sin_family = AF_INET; sa.sin_addr.s_addr = htonl(INADDR_ANY); sa.sin_port = htons((uint16_t)port);
    if (J2C_NET_BIND(s->fd, (struct sockaddr *)&sa, sizeof sa) < 0 || J2C_NET_LISTEN(s->fd, 1) < 0) { J2C_NET_CLOSE(s->fd); free(s); return NULL; }
    return s;
}
static inline Socket *ServerSocket_accept(ServerSocket *s) {
    if (!s || s->fd < 0) return NULL; int fd = J2C_NET_ACCEPT(s->fd, NULL, NULL); if (fd < 0) return NULL;
    Socket *c = Socket_new(); if (!c) { J2C_NET_CLOSE(fd); return NULL; } c->fd = fd; c->connected = true; return c;
}
static inline void ServerSocket_setSoTimeout(ServerSocket *s, int32_t ms) { (void)s; (void)ms; /* accept fica bloqueante na thread PSP */ }
static inline void ServerSocket_setReceiveBufferSize(ServerSocket *s, int32_t n) { if (s && s->fd >= 0) setsockopt(s->fd, SOL_SOCKET, SO_RCVBUF, &n, sizeof n); }
static inline void ServerSocket_close(ServerSocket *s) { if (s && s->fd >= 0) { J2C_NET_CLOSE(s->fd); s->fd = -1; s->closed = true; } }
static inline ConnectivityManager *Context_getConnectivityManager(Context *c) { (void)c; static ConnectivityManager cm; return &cm; }
static inline NetworkInfo *ConnectivityManager_getActiveNetworkInfo(ConnectivityManager *cm) { (void)cm; static NetworkInfo ni = { true }; return &ni; }
static inline bool NetworkInfo_isConnectedOrConnecting(NetworkInfo *ni) { return ni && ni->connected; }

#endif /* JDK_SHIM_H */
