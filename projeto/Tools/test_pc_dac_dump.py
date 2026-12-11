#!/usr/bin/env python3
"""Regressões isoladas do port C: dispatch PAC e escrita textual DAC/GDT."""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
PORT = ROOT / "PORT_C"


def extract_function(source: str, signature: str) -> str:
    start = source.index(signature)
    brace = source.index("{", start)
    depth = 0
    state = "code"
    i = brace
    while i < len(source):
        ch = source[i]
        nxt = source[i + 1] if i + 1 < len(source) else ""
        if state == "code":
            if ch == '"':
                state = "string"
            elif ch == "'":
                state = "char"
            elif ch == "/" and nxt == "*":
                state = "comment"
                i += 1
            elif ch == "/" and nxt == "/":
                state = "line_comment"
                i += 1
            elif ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0:
                    return source[start : i + 1]
        elif state == "string":
            if ch == "\\":
                i += 1
            elif ch == '"':
                state = "code"
        elif state == "char":
            if ch == "\\":
                i += 1
            elif ch == "'":
                state = "code"
        elif state == "comment":
            if ch == "*" and nxt == "/":
                state = "code"
                i += 1
        elif state == "line_comment" and ch == "\n":
            state = "code"
        i += 1
    raise AssertionError(f"unclosed C function: {signature}")


def compile_and_run(source: str) -> None:
    with tempfile.TemporaryDirectory(prefix="pc-dac-regression-") as tmp:
        c_file = Path(tmp) / "test.c"
        exe = Path(tmp) / "test"
        c_file.write_text(source, encoding="utf-8")
        subprocess.run(["cc", "-std=gnu99", "-Wall", "-Werror", str(c_file), "-o", str(exe)], check=True)
        subprocess.run([str(exe)], check=True)


def test_ano_count() -> None:
    pac_builder = (PORT / "PacBuilder.c").read_text(encoding="utf-8")
    function = extract_function(
        pac_builder,
        "int32_t PacBuilder_descobrirAnoCount(int8_t * bytes) {",
    )
    source = r'''#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
static const char *Str_fromBytes(int8_t *bytes) { return (const char *)bytes; }
''' + function + r'''
int main(void) {
    char consecutive[] = "$ANO_0: {\n$ANO_3: {\n";
    char separated[] = "noise $ANO_ 5: {\n";
    char invalid[] = "$ANO_: {\n$ANO_name: {\n";
    char oversized[] = "$ANO_999999999999999999999999: {\n$ANO_2: {\n";
    char empty[] = "sem marcador";
    assert(PacBuilder_descobrirAnoCount((int8_t *)consecutive) == 4);
    assert(PacBuilder_descobrirAnoCount((int8_t *)separated) == 6);
    assert(PacBuilder_descobrirAnoCount((int8_t *)invalid) == 0);
    assert(PacBuilder_descobrirAnoCount((int8_t *)oversized) == 3);
    assert(PacBuilder_descobrirAnoCount((int8_t *)empty) == 0);
    assert(PacBuilder_descobrirAnoCount(NULL) == 0);
    return 0;
}
'''
    compile_and_run(source)


def test_printer_and_dac_path() -> None:
    printer_source = (PORT / "Printer.c").read_text(encoding="utf-8")
    signatures = [
        "static void Printer_appendFormat(Printer * self, const char * fmt) {",
        "void Printer___init(Printer * self, OutputStream * os) {",
        "Printer * Printer_new(OutputStream * os) {",
        "void Printer_indent(Printer *self, int32_t delta) {",
        "void Printer_println__0(Printer * self) {",
        "void Printer_println__1(Printer *self, const char * s) {",
        "bool Printer_hasPendingLine(Printer *self) {",
        "Printer * Printer_writef(Printer * self, const char * fmt) {",
        "void Printer_writelnf(Printer * self, const char * fmt) {",
    ]
    functions = "\n\n".join(extract_function(printer_source, s) for s in signatures)
    harness = r'''#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct J2CSB { char data[4096]; int32_t len; } J2CSB;
typedef struct Vars { void **values; int32_t pos; } Vars;
typedef struct OutputStream { char data[4096]; int32_t len; } OutputStream;
typedef struct PrintStream { int unused; } PrintStream;
typedef struct Printer { int32_t __cls; PrintStream *out; J2CSB *buf; Vars *vars; int32_t indentLevel; void **padArg; } Printer;
#define Printer_CLSID 1
#define J2C_OBJECT_CALLOC(n, s) calloc((n), (s))
static J2CSB *J2CSB_new(void) { return (J2CSB *)calloc(1, sizeof(J2CSB)); }
static int32_t J2CSB_len(J2CSB *b) { return b ? b->len : 0; }
static const char *J2CSB_str(J2CSB *b) { return b ? b->data : ""; }
static void J2CSB_setLen(J2CSB *b, int32_t n) { b->len = n; b->data[n] = 0; }
static void J2CSB_appendC(J2CSB *b, uint8_t c) { if (b->len < 4095) { b->data[b->len++] = (char)c; b->data[b->len] = 0; } }
static void J2CSB_append(J2CSB *b, const char *s) { if (s) while (*s) J2CSB_appendC(b, (uint8_t)*s++); }
static void J2CSB_appendI(J2CSB *b, int64_t n) { char x[32]; snprintf(x, sizeof(x), "%lld", (long long)n); J2CSB_append(b, x); }
static Vars *Vars_new__0(void) { Vars *v = (Vars *)calloc(1, sizeof(Vars)); v->values = (void **)calloc(255, sizeof(void *)); return v; }
static void Vars_addInt(Vars *v, int32_t n) { int32_t *boxed = (int32_t *)malloc(sizeof(int32_t)); *boxed = n; v->values[v->pos++] = boxed; }
static void Vars_add(Vars *v, void *x) { v->values[v->pos++] = x; }
static int32_t J2C_unbox_i(void *x) { return x ? *(int32_t *)x : 0; }
static void OutputStream_writeByte(OutputStream *o, int32_t c) { o->data[o->len++] = (char)c; o->data[o->len] = 0; }
static void OutputStream_write(OutputStream *o, const uint8_t *s, int32_t off, int32_t n) { memcpy(o->data + o->len, s + off, (size_t)n); o->len += n; o->data[o->len] = 0; }
static void OutputStream_flush(OutputStream *o) { (void)o; }
''' + functions + r'''
int main(void) {
    OutputStream out = {{0}, 0};
    Printer *p = Printer_new((OutputStream *)&out);
    assert(p != NULL && p->vars != NULL);
    p->vars->pos = 0;
    Vars_add(p->vars, "DAC_ACT_ {");
    Printer_writelnf(p, "%s");
    Printer_indent(p, 3);
    p->vars->pos = 0;
    Vars_addInt(p->vars, 4);
    Printer_writelnf(p, "$ANO_%d: {");
    p->vars->pos = 0;
    Vars_addInt(p->vars, 2);
    Printer_writelnf(p, "$MPT_%d:{");
    Printer_indent(p, -3);
    Printer_writelnf(p, "}");
    assert(strcmp(out.data, "DAC_ACT_ {\n   $ANO_4: {\n   $MPT_2:{\n}\n") == 0);
    return 0;
}
'''
    compile_and_run(harness)

    extractor = (PORT / "DacExtractor.c").read_text(encoding="utf-8")
    assert 'J2C_concat(index, ".dac.txt")' in extractor
    assert "DacExtractor_dumpDacBytes(src, dataPos, dataSize, dumpFile);" in extractor
    assert "FileOutputStream_new(outputFile)" in extractor
    assert 'Str_startsWith(line, "\\xEF\\xBB\\xBF")' in (PORT / "DacParser.c").read_text(encoding="utf-8")


def test_java_pac_dispatch() -> None:
    pac = (PORT / "PacExtractor.c").read_text(encoding="utf-8")
    function = extract_function(
        pac,
        "void PacExtractor_processEntryWithIndex(const char * packName, const char * idx, int8_t * src, int32_t dataPos, int32_t size, int32_t type, int32_t cnvType, File * outDir) {",
    )
    harness = r'''#include <assert.h>
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef struct File { int unused; } File;
static int bin_calls, dac_calls, gdt_calls, save_calls;
static char saved_name[64];
static const char *J2C_concat(const char *a, const char *b) { static char out[128]; snprintf(out, sizeof(out), "%s%s", a, b); return out; }
static int Str_eqIC(const char *a, const char *b) { while (*a && *b) { if (tolower((unsigned char)*a++) != tolower((unsigned char)*b++)) return 0; } return *a == *b; }
static void PacExtractor_save(File *d, const char *n, int8_t *s, int32_t p, int32_t z) { (void)d; (void)s; (void)p; (void)z; save_calls++; snprintf(saved_name, sizeof(saved_name), "%s", n); }
#define STUB6(name) static void name(const char*a,const char*b,int8_t*c,int32_t d,int32_t e,File*f) {(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;}
STUB6(ActExtractor_process)
static void GdtExtractor_process(const char*a,const char*b,int8_t*c,int32_t d,int32_t e,File*f) {(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;gdt_calls++;}
STUB6(DbExtractor_process)
static void CnvExtractor_process(const char*a,const char*b,int8_t*c,int32_t d,int32_t e,int32_t t,File*f) {(void)a;(void)b;(void)c;(void)d;(void)e;(void)t;(void)f;}
STUB6(Text00Extractor_process)
STUB6(SprExtractor_process)
static void BinExtractor_process(const char*a,const char*b,int8_t*c,int32_t d,int32_t e,int32_t t,File*f) {(void)a;(void)b;(void)c;(void)d;(void)e;(void)t;(void)f;bin_calls++;}
static void DacExtractor_process(const char*a,const char*b,int8_t*c,int32_t d,int32_t e,int32_t t,File*f) {(void)a;(void)b;(void)c;(void)d;(void)e;(void)t;(void)f;dac_calls++;}
''' + function + r'''
int main(void) {
    File out = {0}; int8_t bytes[4] = {0};
    PacExtractor_processEntryWithIndex("GaMeDaTa.PaC", "000", bytes, 0, 4, 0x64616300, 3, &out);
    assert(bin_calls == 1 && dac_calls == 0 && save_calls == 0);
    PacExtractor_processEntryWithIndex("other.pac", "002", bytes, 0, 4, 0x64616300, 2, &out);
    assert(dac_calls == 1 && bin_calls == 1);
    PacExtractor_processEntryWithIndex("gamedata.pac", "000", bytes, 0, 4, 0x67647400, 3, &out);
    assert(gdt_calls == 1 && save_calls == 1 && strcmp(saved_name, "000.gdt") == 0);
    return 0;
}
'''
    compile_and_run(harness)


def test_gdt_text_writer() -> None:
    override_dir = ROOT / "Tools/overrides/GdtExtractor.c/functions"
    process_source = (override_dir / "GdtExtractor_process.c").read_text(encoding="utf-8")
    parser_source = (override_dir / "GdtExtractor_extractGdtStream.c").read_text(encoding="utf-8")
    process = extract_function(
        process_source,
        "void GdtExtractor_process(const char * pacName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {",
    )
    parser = extract_function(
        parser_source,
        "const char * GdtExtractor_extractGdtStream(int8_t * data) {",
    )
    harness = r'''#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct File { char path[256]; } File;
typedef struct OutputStream { char data[256]; size_t len; int closed; } OutputStream;
typedef OutputStream FileOutputStream;
typedef struct J2CSB { char data[1024]; int32_t len; } J2CSB;
static File output_file;
static OutputStream stream;
static int32_t gdt_length;
#define J2C_NEWARR(type, n) ((type *)calloc((size_t)(n), sizeof(type)))
#define J2C_arraycopy(src, sp, dst, dp, n, size) memcpy((dst) + (dp), (src) + (sp), (size_t)(n) * (size))
#define J2C_ALEN(data) (gdt_length)
static const char *J2C_concat(const char *a, const char *b) { static char out[128]; snprintf(out, sizeof(out), "%s%s", a, b); return out; }
static int File_exists(File *f) { (void)f; return 1; }
static void File_mkdirs(File *f) { (void)f; }
static File *File_new2(File *dir, const char *name) { (void)dir; snprintf(output_file.path, sizeof(output_file.path), "root/%s", name); return &output_file; }
static FileOutputStream *FileOutputStream_new(File *f) { (void)f; return &stream; }
static int8_t *Str_getBytes(const char *s) { return (int8_t *)s; }
static void OutputStream_writeArray(OutputStream *o, int8_t *s) { o->len = strlen((char *)s); memcpy(o->data, s, o->len + 1); }
static void OutputStream_close(OutputStream *o) { o->closed = 1; }
static J2CSB *J2CSB_new(void) { return (J2CSB *)calloc(1, sizeof(J2CSB)); }
static J2CSB *J2CSB_append(J2CSB *b, const char *s) { size_t n = strlen(s); memcpy(b->data + b->len, s, n + 1); b->len += (int32_t)n; return b; }
static J2CSB *J2CSB_appendI(J2CSB *b, int64_t n) { char x[32]; snprintf(x, sizeof(x), "%lld", (long long)n); return J2CSB_append(b, x); }
static const char *J2CSB_str(J2CSB *b) { return b->data; }
static int32_t J2C_minI(int32_t a, int32_t b) { return a < b ? a : b; }
static const char *Str_fromBytesRange(int8_t *data, int32_t pos, int32_t len) { static char out[512]; memcpy(out, data + pos, (size_t)len); out[len] = 0; return out; }
static const char *J2C_sjisToUtf8(const int8_t *data, int32_t pos, int32_t len) { return Str_fromBytesRange((int8_t *)data, pos, len); }  /* teste so usa ASCII */
static int Str_eq(const char *a, const char *b) { return strcmp(a, b) == 0; }
static const char *Str_format(const char *fmt, int64_t value) { static char out[32]; snprintf(out, sizeof(out), fmt, (unsigned)value); return out; }
static int32_t GdtExtractor_detectSJISString(int8_t *data, int32_t pos) { (void)data; (void)pos; return 0; }
static const char *GdtExtractor_escape(const char *s) { return s; }
''' + parser + "\n" + process + r'''
int main(void) {
    File dir = {{0}}; snprintf(dir.path, sizeof(dir.path), "root");
    int8_t src[] = {'g','d','t','1','.','0','0',0,1,2,3,4};
    gdt_length = (int32_t)sizeof(src);
    GdtExtractor_process("gamedata.pac", "007", src, 0, (int32_t)sizeof(src), &dir);
    assert(strcmp(output_file.path, "root/007.gdt.txt") == 0);
    assert(strcmp(stream.data, "GDT_STREAM_ {\n   $BLK_0: { $RAW:B[&01,&02,&03,&04,] },\n}\n") == 0);
    assert(stream.closed == 1);
    return 0;
}
'''
    compile_and_run(harness)


def main() -> None:
    test_ano_count()
    test_printer_and_dac_path()
    test_java_pac_dispatch()
    test_gdt_text_writer()
    print("PC PAC dump regressions: PASS (DAC dispatch, GDT .gdt.txt, $ANO_ detection, .dac.txt writer)")


if __name__ == "__main__":
    main()
