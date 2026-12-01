/* j2c_sort.c - Collections.sort / List.sort / Arrays.sort (estaveis, como no Java) e String.format. */
#include "j2c_all.h"
#include <stdarg.h>

static int natural_cmp(const void *a, const void *b, int kind) {
    if (a == b) return 0;
    if (!a) return -1; if (!b) return 1;
    switch (kind) {
    case J2C_K_STR: return strcmp((const char *)a, (const char *)b);           /* String e File (caminho) */
    case J2C_K_INT: { int32_t x = *(const int32_t *)a, y = *(const int32_t *)b; return x < y ? -1 : x > y; }
    case J2C_K_LONG: { int64_t x = *(const int64_t *)a, y = *(const int64_t *)b; return x < y ? -1 : x > y; }
    case J2C_K_FLOAT: { float x = *(const float *)a, y = *(const float *)b; return x < y ? -1 : x > y; }
    case J2C_K_DOUBLE: { double x = *(const double *)a, y = *(const double *)b; return x < y ? -1 : x > y; }
    default: return 0;
    }
}
static void msort(void **v, void **tmp, int32_t n, J2CCmpFn f, void *obj, int kind) {
    if (n < 2) return;
    int32_t h = n / 2; msort(v, tmp, h, f, obj, kind); msort(v + h, tmp, n - h, f, obj, kind);
    int32_t i = 0, j = h, k = 0;
    while (i < h && j < n) {
        int c = f ? f(obj, v[j], v[i]) : natural_cmp(v[j], v[i], kind);
        tmp[k++] = (c < 0) ? v[j++] : v[i++];                                  /* estavel: empate fica com o da esquerda */
    }
    while (i < h) tmp[k++] = v[i++];
    while (j < n) tmp[k++] = v[j++];
    memcpy(v, tmp, (size_t)n * sizeof(void *));
}
/* Ordena n ponteiros. f != NULL: Comparator.compare(obj, a, b). f == NULL: ordem natural por `kind`. */
void J2C_sortPtrs(void **v, int32_t n, J2CCmpFn f, void *obj, int kind) {
    if (!v || n < 2) return;
    void **tmp = (void **)malloc((size_t)n * sizeof(void *)); if (!tmp) return;
    msort(v, tmp, n, f, obj, kind); free(tmp);
}
void J2CList_sortCmp(J2CList *l, J2CCmpFn f, void *obj, int kind) { if (l) J2C_sortPtrs(l->v, l->n, f, obj, kind); }

static int cmp_i32(const void *a, const void *b) { int32_t x = *(const int32_t *)a, y = *(const int32_t *)b; return x < y ? -1 : x > y; }
static int cmp_i64(const void *a, const void *b) { int64_t x = *(const int64_t *)a, y = *(const int64_t *)b; return x < y ? -1 : x > y; }
static int cmp_f32(const void *a, const void *b) { float x = *(const float *)a, y = *(const float *)b; return x < y ? -1 : x > y; }
static int cmp_i16(const void *a, const void *b) { int16_t x = *(const int16_t *)a, y = *(const int16_t *)b; return x < y ? -1 : x > y; }
static int cmp_i8(const void *a, const void *b) { int8_t x = *(const int8_t *)a, y = *(const int8_t *)b; return x < y ? -1 : x > y; }
static int cmp_f64(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return x < y ? -1 : x > y; }
/* Arrays.sort(primitivo[]): `kind` = 'i' int, 'l' long, 'f' float, 'd' double, 's' short, 'b' byte, 'c' char(uint16) */
static int cmp_u16(const void *a, const void *b) { uint16_t x = *(const uint16_t *)a, y = *(const uint16_t *)b; return x < y ? -1 : x > y; }
void J2C_sortPrim(void *arr, int kind) {
    if (!arr) return; size_t n = J2C_ALEN(arr);
    switch (kind) {
    case 'i': qsort(arr, n, 4, cmp_i32); break; case 'l': qsort(arr, n, 8, cmp_i64); break;
    case 'f': qsort(arr, n, 4, cmp_f32); break; case 'd': qsort(arr, n, 8, cmp_f64); break;
    case 's': qsort(arr, n, 2, cmp_i16); break; case 'b': qsort(arr, n, 1, cmp_i8); break;
    case 'c': qsort(arr, n, 2, cmp_u16); break;
    }
}

/* String.format: os especificadores do jogo (%d %s %f %x %c %%, com largura/zeros/precisao) coincidem com printf;
 * %n vira \n e %b vira true/false. */
const char *Str_format(const char *fmt, ...) {
    if (!fmt) return "null";
    size_t fl = strlen(fmt); char *f2 = (char *)malloc(fl * 2 + 1); if (!f2) return fmt;
    size_t o = 0;
    for (size_t i = 0; i < fl; i++) {
        if (fmt[i] == '%' && i + 1 < fl) {
            size_t j = i + 1; while (j < fl && strchr("-+ 0#,.123456789", fmt[j])) j++;
            if (j < fl && fmt[j] == 'n') { f2[o++] = '\n'; i = j; continue; }
            if (j < fl && (fmt[j] == 'b' || fmt[j] == 'B')) { memcpy(f2 + o, fmt + i, j - i); o += j - i; f2[o++] = 's'; i = j; continue; }
            if (j < fl && strchr("dxXo", fmt[j])) { memcpy(f2 + o, fmt + i, j - i); o += j - i; f2[o++] = 'l'; f2[o++] = 'l'; f2[o++] = fmt[j]; i = j; continue; }   /* int/long chegam como int64 */
            memcpy(f2 + o, fmt + i, j - i + 1); o += j - i + 1; i = j; continue;
        }
        f2[o++] = fmt[i];
    }
    f2[o] = 0;
    char *d = J2C_stralloc(512); va_list ap; va_start(ap, fmt); vsnprintf(d, 512, f2, ap); va_end(ap); free(f2);
    return d;
}
