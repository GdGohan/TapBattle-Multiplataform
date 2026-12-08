#!/usr/bin/env python3
"""Regressões isoladas do port C: descoberta de ANO e escrita textual DAC."""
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
    assert 'Str_eqIC(packName, "gamedata.pac")' in (PORT / "PacExtractor.c").read_text(encoding="utf-8")
    assert 'Str_startsWith(line, "\\xEF\\xBB\\xBF")' in (PORT / "DacParser.c").read_text(encoding="utf-8")


def main() -> None:
    test_ano_count()
    test_printer_and_dac_path()
    print("PC DAC dump regressions: PASS ($ANO_ detection, formatted text writing, .dac.txt path)")


if __name__ == "__main__":
    main()
