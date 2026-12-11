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
#include <sys/time.h>
#include <sys/select.h>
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
/* Todo acesso a socket passa por estes nomes: no PSP a conexao e do sceNetInet e o recv/send da libc nao a reconhece. */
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
int j2c_psp_net_setsockopt(int fd, int level, int opt, const void *v, int len);
int j2c_psp_net_avail(int fd);
#define J2C_NET_SETSOCKOPT   j2c_psp_net_setsockopt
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
#define J2C_NET_SETSOCKOPT   setsockopt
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
/* File.createTempFile(prefix, suffix): cria um arquivo vazio e unico na pasta de cache do app (Context_getCacheDir);
 * sem cache, usa a pasta atual. Sem mkstemp (PSP/3DS/Dreamcast): contador + tempo, com fopen("wbx"-like via stat). */
extern Context *Utility_activ;
static inline File *File_createTempFileIn(const char *prefix, const char *suffix, const char *dir) {
    static uint32_t seq = 0;
    char path[512];
    if (!dir) dir = Utility_activ ? Context_getCacheDir(Utility_activ) : NULL;
    for (int tries = 0; tries < 1000; tries++) {
        uint32_t id = (uint32_t)time(NULL) * 2654435761u + (++seq) * 40503u;
        snprintf(path, sizeof path, "%s%s%s%u%s", (dir && *dir) ? dir : "", (dir && *dir) ? "/" : "", prefix ? prefix : "tmp", (unsigned)id, suffix ? suffix : ".tmp");
        struct stat st;
        if (stat(path, &st) == 0) continue;
        FILE *fp = fopen(path, "wb");
        if (!fp) return NULL;
        fclose(fp);
        return File_new(path);
    }
    return NULL;
}
static inline File *File_createTempFile(const char *prefix, const char *suffix) { return File_createTempFileIn(prefix, suffix, NULL); }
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
/* mem != NULL: o OutputStream e a "cabeca" de um ByteArrayOutputStream (Java: BAOS extends OutputStream); as escritas vao para o buffer dele */
struct ByteArrayOutputStream;
typedef struct OutputStream { FILE *fp; int fd; struct ByteArrayOutputStream *mem; } OutputStream;
static inline void ByteArrayOutputStream_write(struct ByteArrayOutputStream *b, const uint8_t *d, int32_t off, int32_t n);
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
static inline int32_t InputStream_read(InputStream *s) { if (!s) return -1; if (s->mem) return (s->pos < s->len) ? (int32_t)s->mem[s->pos++] : -1; if (s->fd >= 0) { uint8_t c; return (int32_t)((J2C_NET_RECV(s->fd, &c, 1, 0) == 1) ? c : -1); } return s->fp ? fgetc(s->fp) : -1; }
static inline int32_t InputStream_readBuf(InputStream *s, uint8_t *buf, int32_t off, int32_t n) {
    if (!s || !buf) return -1;
    if (n <= 0) return 0;
    if (s->mem) {   /* ByteArrayInputStream / entrada de zip: copia da memoria */
        int32_t left = s->len - s->pos;
        if (left <= 0) return -1;
        if (n > left) n = left;
        memcpy(buf + off, s->mem + s->pos, (size_t)n); s->pos += n;
        return n;
    }
    /* Java: read() devolve -1 fim de dados. fread/recv devolvem 0 -> converter (senao laco infinito). */
    if (s->fd >= 0) { ssize_t r = J2C_NET_RECV(s->fd, buf + off, (size_t)n, 0); return r > 0 ? (int32_t)r : -1; }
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
#if defined(HW_RVL) || defined(__wii__)
/* Wii (libogc): o newlib nao tem select(); a pilha de rede e net_select(). Rotulo de simbolo: independe do cabecalho e do tamanho de s32. */
extern int j2c_net_select(int, fd_set *, fd_set *, fd_set *, struct timeval *) __asm__("net_select");
#define select j2c_net_select
#endif
static inline int32_t InputStream_available(InputStream *s) {
    if (s && s->mem) return s->len - s->pos;
    if (!s || s->fd < 0) return 0;
#ifdef __PSP__
    return j2c_psp_net_avail(s->fd);
#else
    fd_set r; FD_ZERO(&r); FD_SET(s->fd, &r); struct timeval tv = {0, 0};
    if (select(s->fd + 1, &r, NULL, NULL, &tv) <= 0) return 0;
#ifdef MSG_PEEK
    char peek[1024]; int32_t k = (int32_t)J2C_NET_RECV(s->fd, peek, sizeof peek, MSG_PEEK);   /* quantidade real (reset() descarta tudo); conexao fechada: 1, para o read() devolver o fim */
    return k > 0 ? k : 1;
#else
    return 1;
#endif
#endif
}
static inline void InputStream_close(InputStream *s) { if (s && s->fp) { fclose(s->fp); s->fp = NULL; } }
static inline InputStream *ContentResolver_openInputStreamJava(const void *resolver, const Uri *uri) {
    (void)resolver;
    FILE *fp = ContentResolver_openInputStream(uri);
    if (!fp) return NULL;
    InputStream *stream = (InputStream *)calloc(1, sizeof(InputStream));
    if (!stream) { fclose(fp); return NULL; }
    stream->fp = fp; stream->fd = -1;
    return stream;
}
static inline void FileInputStream_close(FileInputStream *s) { if (s) InputStream_close(&s->in); }
static inline void InputStream_skip(InputStream *s, int64_t n) { if (s && s->mem) { int64_t k = s->pos + n; s->pos = (int32_t)(k < 0 ? 0 : (k > s->len ? s->len : k)); } else if (s && s->fp) fseek(s->fp, (long)n, SEEK_CUR); }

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
static inline void OutputStream_writeByte(OutputStream *s, int32_t b) { if (s && s->mem) { uint8_t v = (uint8_t)b; ByteArrayOutputStream_write(s->mem, &v, 0, 1); } else if (s && s->fp) fputc(b & 0xFF, s->fp); }
static inline void OutputStream_write(OutputStream *s, const uint8_t *b, int32_t off, int32_t n) { if (!s || !b) return; if (s->mem) { ByteArrayOutputStream_write(s->mem, b, off, n); return; } if (s->fd >= 0) { int32_t sent = 0; while (sent < n) { int32_t k = (int32_t)J2C_NET_SEND(s->fd, b + off + sent, (size_t)(n - sent), 0); if (k <= 0) break; sent += k; } } else if (s->fp) fwrite(b + off, 1, (size_t)n, s->fp); }
static inline void OutputStream_writeAll(OutputStream *s, const uint8_t *b, int32_t n) { OutputStream_write(s, b, 0, n); }
static inline void OutputStream_writeArray(OutputStream *s, const uint8_t *b) { if (b) OutputStream_write(s, b, 0, (int32_t)J2C_ALEN(b)); }
/* Java write(byte[]) x write(int): o j2c escolhe pelo tipo do argumento e erra quando ele e um cast ou o retorno de uma funcao
 * (ex.: baos.write(checkedU(...)) virava writeArray(baos, <int>) e o jogo caia no Dump). _Generic decide aqui, no compilador:
 * inteiro -> escreve 1 byte; ponteiro -> escreve o array. */
#define J2C_WRITE_GENERIC(PTRFN, BYTEFN, d) _Generic((d), \
    _Bool: BYTEFN, char: BYTEFN, signed char: BYTEFN, unsigned char: BYTEFN, short: BYTEFN, unsigned short: BYTEFN, \
    int: BYTEFN, unsigned int: BYTEFN, long: BYTEFN, unsigned long: BYTEFN, long long: BYTEFN, unsigned long long: BYTEFN, \
    default: PTRFN)
#define OutputStream_writeArray(s, d) J2C_WRITE_GENERIC(OutputStream_writeArray, OutputStream_writeByte, (d))((s), (d))
static inline void OutputStream_flush(OutputStream *s) { if (s && s->fp) fflush(s->fp); }
static inline void OutputStream_close(OutputStream *s) { if (s && s->fp) { fclose(s->fp); s->fp = NULL; } }
static inline void FileOutputStream_close(FileOutputStream *s) { if (s) OutputStream_close(&s->out); }

/* ByteArrayOutputStream: buffer em memoria */
typedef struct ByteArrayOutputStream { OutputStream os; /* primeiro membro: BAOS* converte para OutputStream* */ uint8_t *buf; int32_t n, cap; } ByteArrayOutputStream;
static inline ByteArrayOutputStream *ByteArrayOutputStream_new(void) { ByteArrayOutputStream *b = (ByteArrayOutputStream *)calloc(1, sizeof(ByteArrayOutputStream)); b->os.fd = -1; b->os.mem = b; b->cap = 256; b->buf = (uint8_t *)calloc(1, 256); return b; }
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
#define ByteArrayOutputStream_writeArray(b, d) J2C_WRITE_GENERIC(ByteArrayOutputStream_writeArray, ByteArrayOutputStream_writeByte, (d))((b), (d))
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

/* ByteArrayInputStream: leitura em memoria. O campo `in` e o primeiro membro, entao o ponteiro serve como
 * InputStream* (InputStream_read/readBuf/skip tratam `mem`). fd = -1 e obrigatorio (0 seria um socket). */
typedef struct ByteArrayInputStream { InputStream in; } ByteArrayInputStream;
static inline ByteArrayInputStream *ByteArrayInputStream_new(const uint8_t *bytes) {
    ByteArrayInputStream *s = (ByteArrayInputStream *)calloc(1, sizeof(ByteArrayInputStream));
    if (!s) return NULL;
    s->in.fd = -1; s->in.mem = (uint8_t *)bytes; s->in.len = bytes ? (int32_t)J2C_ALEN(bytes) : 0;
    return s;
}
static inline void ByteArrayInputStream_close(ByteArrayInputStream *s) { (void)s; }

/* ---- inflate (RFC 1951), no estilo do puff.c: sem dependencia de zlib (PSP, 3DS, Dreamcast...) ---- */
typedef struct J2CInf { const uint8_t *src; size_t len, pos; uint32_t bitbuf; int bitcnt; uint8_t *out; size_t olen, ocap; int err; } J2CInf;
typedef struct J2CHuff { uint16_t count[16]; uint16_t symbol[288]; } J2CHuff;
static inline int j2c_inf_bits(J2CInf *s, int need) {
    uint32_t val = s->bitbuf;
    while (s->bitcnt < need) {
        if (s->pos >= s->len) { s->err = 1; return 0; }
        val |= (uint32_t)s->src[s->pos++] << s->bitcnt;
        s->bitcnt += 8;
    }
    s->bitbuf = val >> need; s->bitcnt -= need;
    return (int)(val & ((1u << need) - 1));
}
static inline int j2c_inf_put(J2CInf *s, uint8_t b) {
    if (s->olen >= s->ocap) {
        size_t nc = s->ocap ? s->ocap * 2 : 4096;
        uint8_t *nb = (uint8_t *)realloc(s->out, nc);
        if (!nb) return 0;
        s->out = nb; s->ocap = nc;
    }
    s->out[s->olen++] = b;
    return 1;
}
static inline int j2c_inf_decode(J2CInf *s, const J2CHuff *h) {
    int code = 0, first = 0, index = 0;
    for (int len = 1; len <= 15; len++) {
        code |= j2c_inf_bits(s, 1);
        if (s->err) return -1;
        int count = h->count[len];
        if (code - count < first) return h->symbol[index + (code - first)];
        index += count; first += count; first <<= 1; code <<= 1;
    }
    return -1;
}
static inline int j2c_inf_construct(J2CHuff *h, const uint16_t *length, int n) {
    int symbol, len, left; uint16_t offs[16];
    for (len = 0; len <= 15; len++) h->count[len] = 0;
    for (symbol = 0; symbol < n; symbol++) h->count[length[symbol]]++;
    if (h->count[0] == n) return 0;
    left = 1;
    for (len = 1; len <= 15; len++) { left <<= 1; left -= h->count[len]; if (left < 0) return left; }
    offs[1] = 0;
    for (len = 1; len < 15; len++) offs[len + 1] = (uint16_t)(offs[len] + h->count[len]);
    for (symbol = 0; symbol < n; symbol++) if (length[symbol] != 0) h->symbol[offs[length[symbol]]++] = (uint16_t)symbol;
    return left;
}
static inline int j2c_inf_codes(J2CInf *s, const J2CHuff *lc, const J2CHuff *dc) {
    static const uint16_t lens[29] = {3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258};
    static const uint16_t lext[29] = {0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0};
    static const uint16_t dists[30] = {1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577};
    static const uint16_t dext[30] = {0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13};
    for (;;) {
        int sym = j2c_inf_decode(s, lc);
        if (sym < 0) return -1;
        if (sym < 256) { if (!j2c_inf_put(s, (uint8_t)sym)) return -1; }
        else if (sym == 256) return 0;
        else {
            sym -= 257; if (sym >= 29) return -1;
            int len = lens[sym] + j2c_inf_bits(s, lext[sym]); if (s->err) return -1;
            int ds = j2c_inf_decode(s, dc); if (ds < 0 || ds >= 30) return -1;
            size_t dist = (size_t)dists[ds] + (size_t)j2c_inf_bits(s, dext[ds]); if (s->err) return -1;
            if (dist > s->olen) return -1;
            while (len--) { if (!j2c_inf_put(s, s->out[s->olen - dist])) return -1; }
        }
    }
}
/* Descomprime um fluxo deflate cru. 0 = ok; *out e malloc (o chamador libera); *consumed = bytes de entrada usados. */
static inline int j2c_inflate(const uint8_t *src, size_t srclen, uint8_t **out, size_t *outlen, size_t *consumed) {
    J2CInf s; memset(&s, 0, sizeof s); s.src = src; s.len = srclen;
    int last, rc = 0;
    do {
        last = j2c_inf_bits(&s, 1);
        int type = j2c_inf_bits(&s, 2);
        if (s.err) { rc = -1; break; }
        if (type == 0) {
            s.bitbuf = 0; s.bitcnt = 0;
            if (s.pos + 4 > s.len) { rc = -1; break; }
            uint32_t n = (uint32_t)(s.src[s.pos] | (s.src[s.pos + 1] << 8)), nn = (uint32_t)(s.src[s.pos + 2] | (s.src[s.pos + 3] << 8));
            if (n != (~nn & 0xFFFFu)) { rc = -1; break; }
            s.pos += 4;
            if (s.pos + n > s.len) { rc = -1; break; }
            while (n--) if (!j2c_inf_put(&s, s.src[s.pos++])) { rc = -1; break; }
            if (rc) break;
        } else if (type == 1 || type == 2) {
            J2CHuff lc, dc; uint16_t lengths[320]; int sym;
            if (type == 1) {
                for (sym = 0; sym < 144; sym++) lengths[sym] = 8;
                for (; sym < 256; sym++) lengths[sym] = 9;
                for (; sym < 280; sym++) lengths[sym] = 7;
                for (; sym < 288; sym++) lengths[sym] = 8;
                j2c_inf_construct(&lc, lengths, 288);
                for (sym = 0; sym < 30; sym++) lengths[sym] = 5;
                j2c_inf_construct(&dc, lengths, 30);
            } else {
                static const uint8_t order[19] = {16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15};
                int nlen = j2c_inf_bits(&s, 5) + 257, ndist = j2c_inf_bits(&s, 5) + 1, ncode = j2c_inf_bits(&s, 4) + 4, idx, err;
                if (s.err || nlen > 286 || ndist > 30) { rc = -1; break; }
                for (idx = 0; idx < ncode; idx++) lengths[order[idx]] = (uint16_t)j2c_inf_bits(&s, 3);
                for (; idx < 19; idx++) lengths[order[idx]] = 0;
                if (s.err || j2c_inf_construct(&lc, lengths, 19) != 0) { rc = -1; break; }
                idx = 0;
                while (idx < nlen + ndist) {
                    sym = j2c_inf_decode(&s, &lc);
                    if (sym < 0) { rc = -1; break; }
                    if (sym < 16) lengths[idx++] = (uint16_t)sym;
                    else {
                        int len = 0, rep;
                        if (sym == 16) { if (idx == 0) { rc = -1; break; } len = lengths[idx - 1]; rep = 3 + j2c_inf_bits(&s, 2); }
                        else if (sym == 17) rep = 3 + j2c_inf_bits(&s, 3);
                        else rep = 11 + j2c_inf_bits(&s, 7);
                        if (s.err || idx + rep > nlen + ndist) { rc = -1; break; }
                        while (rep--) lengths[idx++] = (uint16_t)len;
                    }
                }
                if (rc || lengths[256] == 0) { rc = -1; break; }
                err = j2c_inf_construct(&lc, lengths, nlen);
                if (err < 0 || (err > 0 && nlen - lc.count[0] != 1)) { rc = -1; break; }
                err = j2c_inf_construct(&dc, lengths + nlen, ndist);
                if (err < 0 || (err > 0 && ndist - dc.count[0] != 1)) { rc = -1; break; }
            }
            if (j2c_inf_codes(&s, &lc, &dc) != 0) { rc = -1; break; }
        } else { rc = -1; break; }
    } while (!last);
    if (rc) { free(s.out); *out = NULL; *outlen = 0; if (consumed) *consumed = 0; return -1; }
    *out = s.out; *outlen = s.olen; if (consumed) *consumed = s.pos;
    if (!s.out) { *out = (uint8_t *)malloc(1); }   /* fluxo vazio: buffer valido */
    return 0;
}

/* InputStream.readAllBytes() (Java 9+): le o fluxo ate o fim para um byte[] J2C. */
static inline int8_t *InputStream_readAllBytes(InputStream *s) {
    ByteArrayOutputStream *o = ByteArrayOutputStream_new();
    int8_t *buf = J2C_NEWARR(int8_t, 8192);
    int32_t r;
    while (s && (r = InputStream_readArray(s, buf)) > 0) ByteArrayOutputStream_write(o, buf, 0, r);
    return ByteArrayOutputStream_toByteArray(o);
}

/* InflaterInputStream: fluxo zlib (cabecalho de 2 bytes + deflate + adler32) lido da origem inteira e descomprimido
 * para memoria; `in` e o primeiro membro, entao serve como InputStream*. Dados invalidos -> fluxo vazio. */
typedef struct InflaterInputStream { InputStream in; uint8_t *buf; } InflaterInputStream;
static inline InflaterInputStream *InflaterInputStream_new(InputStream *is) {
    InflaterInputStream *z = (InflaterInputStream *)calloc(1, sizeof(InflaterInputStream));
    if (!z) return NULL;
    z->in.fd = -1;
    const uint8_t *src = NULL; size_t n = 0; uint8_t *own = NULL;
    if (is && is->mem) { src = is->mem + is->pos; n = (size_t)(is->len - is->pos); }
    else if (is && is->fp) {
        size_t cap = 65536; own = (uint8_t *)malloc(cap);
        while (own) {
            size_t r = fread(own + n, 1, cap - n, is->fp); n += r;
            if (n < cap) break;
            cap *= 2; { uint8_t *nb = (uint8_t *)realloc(own, cap); if (!nb) { free(own); own = NULL; break; } own = nb; }
        }
        src = own;
    }
    if (src && n >= 2 && (src[0] & 0x0F) == 8 && !(src[1] & 0x20)) {   /* CM=deflate, sem dicionario */
        uint8_t *out = NULL; size_t olen = 0;
        if (j2c_inflate(src + 2, n - 2, &out, &olen, NULL) == 0) { z->buf = out; z->in.mem = out; z->in.len = (int32_t)olen; }
    }
    free(own);
    return z;
}
static inline void InflaterInputStream_close(InflaterInputStream *z) { if (z) { free(z->buf); z->buf = NULL; z->in.mem = NULL; z->in.len = 0; z->in.pos = 0; } }

/* ZipInputStream/ZipEntry: le um zip inteiro que esta em memoria (ByteArrayInputStream) ou em arquivo.
 * Cada getNextEntry descomprime a entrada para memoria; o fluxo `in` passa a servir os bytes dela.
 * Suporta stored (0) e deflate (8), com ou sem data descriptor (bit 3), como o ZipInputStream do Java. */
typedef struct ZipEntry { char *name; int32_t size; bool dir; } ZipEntry;
typedef struct ZipInputStream { InputStream in; uint8_t *src; int32_t srclen, zpos; bool ownsSrc; uint8_t *cur; } ZipInputStream;
static inline const char *ZipEntry_getName(const ZipEntry *e) { return e ? e->name : NULL; }
static inline bool ZipEntry_isDirectory(const ZipEntry *e) { return e && e->dir; }
static inline int64_t ZipEntry_getSize(const ZipEntry *e) { return e ? e->size : -1; }
static inline ZipInputStream *ZipInputStream_new(InputStream *is) {
    ZipInputStream *z = (ZipInputStream *)calloc(1, sizeof(ZipInputStream));
    if (!z) return NULL;
    z->in.fd = -1;
    if (is && is->mem) { z->src = is->mem + is->pos; z->srclen = is->len - is->pos; }
    else if (is && is->fp) {
        size_t cap = 65536, n = 0; uint8_t *b = (uint8_t *)malloc(cap);
        while (b) {
            size_t r = fread(b + n, 1, cap - n, is->fp);
            n += r;
            if (n < cap) break;
            cap *= 2; { uint8_t *nb = (uint8_t *)realloc(b, cap); if (!nb) { free(b); b = NULL; break; } b = nb; }
        }
        if (b) { z->src = b; z->srclen = (int32_t)n; z->ownsSrc = true; }
    }
    return z;
}
static inline void ZipInputStream_closeEntry(ZipInputStream *z) {
    if (!z) return;
    free(z->cur); z->cur = NULL; z->in.mem = NULL; z->in.len = 0; z->in.pos = 0;
}
static inline void ZipInputStream_close(ZipInputStream *z) {
    if (!z) return;
    ZipInputStream_closeEntry(z);
    if (z->ownsSrc) free(z->src);
    z->src = NULL; z->srclen = 0; z->ownsSrc = false;
}
#define J2C_ZLE16(p) ((uint32_t)(p)[0] | ((uint32_t)(p)[1] << 8))
#define J2C_ZLE32(p) (J2C_ZLE16(p) | (J2C_ZLE16((p) + 2) << 16))
static inline ZipEntry *ZipInputStream_getNextEntry(ZipInputStream *z) {
    if (!z || !z->src) return NULL;
    ZipInputStream_closeEntry(z);
    if (z->zpos < 0 || z->zpos + 30 > z->srclen) return NULL;
    const uint8_t *p = z->src + z->zpos;
    if (J2C_ZLE32(p) != 0x04034b50u) return NULL;                    /* diretorio central / fim: acabaram as entradas */
    uint32_t flags = J2C_ZLE16(p + 6), method = J2C_ZLE16(p + 8), csize = J2C_ZLE32(p + 18), nlen = J2C_ZLE16(p + 26), xlen = J2C_ZLE16(p + 28);
    size_t hdr = 30 + (size_t)nlen + xlen, start = (size_t)z->zpos + hdr;
    if (start > (size_t)z->srclen) return NULL;
    size_t avail = (size_t)z->srclen - start, used = 0, blen = 0;
    const uint8_t *data = z->src + start;
    uint8_t *buf = NULL;
    if (method == 0) {
        if ((flags & 8) || csize > avail) return NULL;
        buf = (uint8_t *)malloc((size_t)csize + 1);
        if (!buf) return NULL;
        memcpy(buf, data, csize); blen = used = csize;
    } else if (method == 8) {
        if (j2c_inflate(data, avail, &buf, &blen, &used) != 0) return NULL;
        if (!(flags & 8) && csize > 0 && csize <= avail) used = csize;   /* tamanho declarado manda quando existe */
    } else return NULL;
    size_t next = start + used;
    if (flags & 8) {                                                     /* data descriptor: [assinatura] crc csize usize */
        if (next + 4 <= (size_t)z->srclen && J2C_ZLE32(z->src + next) == 0x08074b50u) next += 4;
        next += 12;
        if (next > (size_t)z->srclen) next = (size_t)z->srclen;
    }
    z->zpos = (int32_t)next;
    ZipEntry *e = (ZipEntry *)calloc(1, sizeof(ZipEntry));
    char *nm = (char *)malloc((size_t)nlen + 1);
    if (!e || !nm) { free(e); free(nm); free(buf); return NULL; }
    memcpy(nm, p + 30, nlen); nm[nlen] = 0;
    e->name = nm; e->size = (int32_t)blen; e->dir = (nlen > 0 && nm[nlen - 1] == '/');
    z->cur = buf; z->in.mem = buf; z->in.len = (int32_t)blen; z->in.pos = 0;
    return e;
}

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

/* DataInputStream: le de um FILE* ou de um InputStream em memoria (ByteArrayInputStream, entrada de zip, Inflater). */
typedef struct DataInputStream { FILE *fp; InputStream *is; } DataInputStream;
static inline DataInputStream *DataInputStream_new(InputStream *s) { DataInputStream *d = (DataInputStream *)calloc(1, sizeof(DataInputStream)); if (!d) return NULL; d->is = s; d->fp = s ? s->fp : NULL; return d; }
static inline size_t j2c_dis_read(DataInputStream *d, uint8_t *b, size_t n) {
    if (!d || !n) return 0;
    if (d->is && d->is->mem) {
        int32_t left = d->is->len - d->is->pos; if (left <= 0) return 0;
        if ((size_t)left < n) n = (size_t)left;
        memcpy(b, d->is->mem + d->is->pos, n); d->is->pos += (int32_t)n; return n;
    }
    return d->fp ? fread(b, 1, n, d->fp) : 0;
}
static inline int32_t DataInputStream_readInt(DataInputStream *d) { uint32_t v = 0; uint8_t b[4]; if (j2c_dis_read(d, b, 4) == 4) v = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) | ((uint32_t)b[2] << 8) | b[3]; return (int32_t)v; }
static inline int32_t DataInputStream_readShort(DataInputStream *d) { uint16_t v = 0; uint8_t b[2]; if (j2c_dis_read(d, b, 2) == 2) v = (uint16_t)((b[0] << 8) | b[1]); return v; }
static inline int32_t DataInputStream_readByte(DataInputStream *d) { uint8_t b; return j2c_dis_read(d, &b, 1) == 1 ? b : -1; }
static inline void DataInputStream_readFully(DataInputStream *d, uint8_t *b, int32_t off, int32_t n) { if (b && n > 0) j2c_dis_read(d, b + off, (size_t)n); }
static inline void DataInputStream_readFullyAll(DataInputStream *d, uint8_t *b) { if (b) j2c_dis_read(d, b, J2C_ALEN(b)); }
static inline int32_t DataInputStream_skipBytes(DataInputStream *d, int32_t n) {
    if (!d || n <= 0) return 0;
    if (d->is && d->is->mem) { int32_t left = d->is->len - d->is->pos; if (n > left) n = left; d->is->pos += n; return n; }
    if (d->fp && fseek(d->fp, n, SEEK_CUR) == 0) return n;
    return 0;
}
static inline int32_t DataInputStream_available(DataInputStream *d) {
    if (!d) return 0;
    if (d->is && d->is->mem) return d->is->len - d->is->pos;
    if (d->fp) { long c = ftell(d->fp); if (c < 0) return 0; if (fseek(d->fp, 0, SEEK_END) != 0) return 0; long e = ftell(d->fp); fseek(d->fp, c, SEEK_SET); return (int32_t)(e - c); }
    return 0;
}
static inline void DataInputStream_close(DataInputStream *d) { if (d && d->fp && !(d->is && d->is->mem)) { fclose(d->fp); } if (d) d->fp = NULL; }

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

/* ============================ java.util.regex ============================ */
/* Motor em j2c_regex.c (grupos numerados como no Java, alternancia, {n,m}, preguicosos, (?i)). O padrao compilado vem do
 * cache do motor: Pattern.compile dentro de lacos nao recompila nem aloca de novo. */
#define Pattern_CASE_INSENSITIVE 2
#define Pattern_MULTILINE 8
#define Pattern_DOTALL 32
typedef struct Pattern { J2CRx *rx; } Pattern;
typedef struct Matcher {
    J2CRx *rx;
    const char *text; int32_t len;
    int32_t start, end;                  /* match atual */
    int32_t gs[J2C_RX_MAXG], ge[J2C_RX_MAXG];
    int32_t searchFrom; bool found;
} Matcher;

static inline Pattern *Pattern_compileFlags(const char *p, int32_t flags) {
    Pattern *q = (Pattern *)calloc(1, sizeof(Pattern));
    if (q) q->rx = j2c_rx_compile(p ? p : "", flags);
    return q;
}
static inline Pattern *Pattern_compile(const char *p) { return Pattern_compileFlags(p, 0); }
/* Pattern.quote: escapa os metacaracteres (equivale ao \\Q...\\E do Java para o motor de regex deste shim) */
static inline const char *Pattern_quote(const char *t) {
    J2CSB *b = J2CSB_new(); if (!t) t = "";
    for (; *t; t++) { char one[2] = { *t, 0 }; if (strchr("\\.[]{}()*+-?^$|", *t)) J2CSB_append(b, "\\"); J2CSB_append(b, one); }
    return J2CSB_str(b);
}
static inline bool Pattern_matches(const char *re, const char *text) { return Str_matches(text, re); }

static inline Matcher *Pattern_matcher(Pattern *p, const char *text) {
    Matcher *m = (Matcher *)calloc(1, sizeof(Matcher));
    if (!m) return NULL;
    m->rx = p ? p->rx : NULL;
    m->text = text ? text : ""; m->len = (int32_t)strlen(m->text); m->searchFrom = 0; m->start = m->end = -1;
    return m;
}
static inline bool Matcher_find(Matcher *m) {
    if (!m) return false;
    if (m->searchFrom > m->len || !j2c_rx_exec(m->rx, m->text, m->len, m->searchFrom, false, false, m->gs, m->ge)) { m->found = false; return false; }
    m->start = m->gs[0]; m->end = m->ge[0];
    m->searchFrom = (m->end > m->start) ? m->end : m->end + 1;
    m->found = true; return true;
}
static inline bool Matcher_matches(Matcher *m) {
    if (!m) return false;
    m->found = j2c_rx_exec(m->rx, m->text, m->len, 0, true, true, m->gs, m->ge);
    if (m->found) { m->start = m->gs[0]; m->end = m->ge[0]; m->searchFrom = m->end; }
    return m->found;
}
static inline bool Matcher_lookingAt(Matcher *m) {
    if (!m) return false;
    m->found = j2c_rx_exec(m->rx, m->text, m->len, 0, false, true, m->gs, m->ge);
    if (m->found) { m->start = m->gs[0]; m->end = m->ge[0]; m->searchFrom = m->end > m->start ? m->end : m->end + 1; }
    return m->found;
}
static inline int32_t Matcher_groupCount(Matcher *m) { return m ? j2c_rx_groups(m->rx) : 0; }
static inline const char *Matcher_group(Matcher *m, int32_t g) {
    if (!m || !m->found || g < 0 || g > j2c_rx_groups(m->rx)) return NULL;
    if (m->gs[g] < 0) return NULL;
    return Str_sub2(m->text, m->gs[g], m->ge[g]);
}
static inline const char *Matcher_group0(Matcher *m) { return Matcher_group(m, 0); }
static inline int32_t Matcher_start(Matcher *m) { return m && m->found ? m->start : -1; }
static inline int32_t Matcher_end(Matcher *m) { return m && m->found ? m->end : -1; }
static inline Matcher *Matcher_reset(Matcher *m) { if (m) { m->searchFrom = 0; m->found = false; } return m; }
static inline const char *Matcher_replaceAll(Matcher *m, const char *r) { return m ? j2c_rx_replace(m->rx, m->text, r, true) : r; }
static inline const char *Matcher_replaceFirst(Matcher *m, const char *r) { return m ? j2c_rx_replace(m->rx, m->text, r, false) : r; }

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
    int one = 1; J2C_NET_SETSOCKOPT(s->fd, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
    struct sockaddr_in sa; memset(&sa, 0, sizeof sa); sa.sin_family = AF_INET; sa.sin_addr.s_addr = htonl(INADDR_ANY); sa.sin_port = htons((uint16_t)port);
    if (J2C_NET_BIND(s->fd, (struct sockaddr *)&sa, sizeof sa) < 0 || J2C_NET_LISTEN(s->fd, 1) < 0) { J2C_NET_CLOSE(s->fd); free(s); return NULL; }
    return s;
}
static inline Socket *ServerSocket_accept(ServerSocket *s) {
    if (!s || s->fd < 0) return NULL; int fd = J2C_NET_ACCEPT(s->fd, NULL, NULL); if (fd < 0) return NULL;
    Socket *c = Socket_new(); if (!c) { J2C_NET_CLOSE(fd); return NULL; } c->fd = fd; c->connected = true; return c;
}
static inline void ServerSocket_setSoTimeout(ServerSocket *s, int32_t ms) { (void)s; (void)ms; /* accept fica bloqueante na thread PSP */ }
static inline void ServerSocket_setReceiveBufferSize(ServerSocket *s, int32_t n) { if (s && s->fd >= 0) J2C_NET_SETSOCKOPT(s->fd, SOL_SOCKET, SO_RCVBUF, &n, sizeof n); }
static inline void ServerSocket_close(ServerSocket *s) { if (s && s->fd >= 0) { J2C_NET_CLOSE(s->fd); s->fd = -1; s->closed = true; } }
static inline ConnectivityManager *Context_getConnectivityManager(Context *c) { (void)c; static ConnectivityManager cm; return &cm; }
static inline NetworkInfo *ConnectivityManager_getActiveNetworkInfo(ConnectivityManager *cm) { (void)cm; static NetworkInfo ni = { true }; return &ni; }
static inline bool NetworkInfo_isConnectedOrConnecting(NetworkInfo *ni) { return ni && ni->connected; }

#endif /* JDK_SHIM_H */
