/* java_lang.h - constantes e funcoes estaticas de java.lang que o jogo usa.
 *
 * O j2c.py indexa os `#define Classe_NOME` deste header: `Integer.MAX_VALUE` vira
 * `Integer_MAX_VALUE`, `Math.PI` vira `Math_PI`. O tipo Java da constante e deduzido do valor
 * (sufixo f = float, ponto decimal = double, INT64 = long, senao int).
 */
#ifndef JAVA_LANG_H
#define JAVA_LANG_H
#include <stdint.h>
#include <float.h>
#include <math.h>

/* ---- java.lang.Integer / Long / Short / Byte / Character ---- */
#define Integer_MAX_VALUE   ((int32_t)0x7FFFFFFF)
#define Integer_MIN_VALUE   ((int32_t)(-0x7FFFFFFF - 1))
#define Integer_SIZE        32
#define Integer_BYTES       4
#define Long_MAX_VALUE      INT64_MAX
#define Long_MIN_VALUE      INT64_MIN
#define Long_SIZE           64
#define Short_MAX_VALUE     32767
#define Short_MIN_VALUE     (-32768)
#define Byte_MAX_VALUE      127
#define Byte_MIN_VALUE      (-128)
#define Character_MAX_VALUE 0xFFFF
#define Character_MIN_VALUE 0

/* ---- java.lang.Float / Double ---- */
#define Float_MAX_VALUE     FLT_MAX
#define Float_MIN_VALUE     1.40129846e-45f      /* menor positivo (subnormal), como no Java */
#define Float_POSITIVE_INFINITY (1.0f / 0.0f)
#define Float_NEGATIVE_INFINITY (-1.0f / 0.0f)
#define Float_NaN           (0.0f / 0.0f)
#define Double_MAX_VALUE    DBL_MAX
#define Double_MIN_VALUE    4.9e-324
#define Double_POSITIVE_INFINITY (1.0 / 0.0)
#define Double_NEGATIVE_INFINITY (-1.0 / 0.0)
#define Double_NaN          (0.0 / 0.0)

/* ---- java.lang.Math ---- */
#define Math_PI 3.14159265358979323846
#define Math_E  2.7182818284590452354

/* ---- java.lang.Boolean ---- */
#define Boolean_TRUE  true
#define Boolean_FALSE false

/* Float.intBitsToFloat / floatToIntBits / Double.longBitsToDouble / doubleToLongBits:
 * reinterpretacao de bits (sem conversao numerica), via union. */
static inline float   Float_intBitsToFloat(int32_t b)    { union { int32_t i; float f; } u; u.i = b; return u.f; }
static inline int32_t Float_floatToIntBits(float f)      { union { int32_t i; float f; } u; u.f = f; return f != f ? 0x7fc00000 : u.i; }
static inline int32_t Float_floatToRawIntBits(float f)   { union { int32_t i; float f; } u; u.f = f; return u.i; }
static inline double  Double_longBitsToDouble(int64_t b) { union { int64_t i; double d; } u; u.i = b; return u.d; }
static inline int64_t Double_doubleToLongBits(double d)  { union { int64_t i; double d; } u; u.d = d; return d != d ? 0x7ff8000000000000LL : u.i; }

/* Math.toDegrees / toRadians / hypot / signum (as demais vem de <math.h> pelo tradutor). */
static inline double Math_toDegrees(double r) { return r * (180.0 / Math_PI); }
static inline double Math_toRadians(double d) { return d * (Math_PI / 180.0); }
static inline double Math_hypot(double x, double y) { return hypot(x, y); }
static inline double Math_signum(double v) { return v > 0 ? 1.0 : v < 0 ? -1.0 : v; }

/* Character.isWhitespace/isDigit/isLetter/isLetterOrDigit/isUpperCase/isLowerCase/toUpperCase/toLowerCase
 * para o subconjunto ASCII/Latin-1 (os textos do jogo sao Shift_JIS convertidos; a comparacao e por codigo). */
static inline int Character_isWhitespace(int c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' || c == 0x0B || (c >= 0x1C && c <= 0x1F); }
static inline int Character_isDigit(int c)      { return c >= '0' && c <= '9'; }
static inline int Character_isUpperCase(int c)  { return (c >= 'A' && c <= 'Z') || (c >= 0xC0 && c <= 0xDE && c != 0xD7); }
static inline int Character_isLowerCase(int c)  { return (c >= 'a' && c <= 'z') || (c >= 0xDF && c <= 0xFF && c != 0xF7); }
static inline int Character_isLetter(int c)     { return Character_isUpperCase(c) || Character_isLowerCase(c) || c >= 0x100; }
static inline int Character_isLetterOrDigit(int c) { return Character_isLetter(c) || Character_isDigit(c); }
static inline int Character_toUpperCase(int c)  { return (c >= 'a' && c <= 'z') ? c - 32 : (c >= 0xE0 && c <= 0xFE && c != 0xF7) ? c - 32 : c; }
static inline int Character_toLowerCase(int c)  { return (c >= 'A' && c <= 'Z') ? c + 32 : (c >= 0xC0 && c <= 0xDE && c != 0xD7) ? c + 32 : c; }
static inline int Character_digit(int c, int radix) {
  int v = (c >= '0' && c <= '9') ? c - '0' : (c >= 'a' && c <= 'z') ? c - 'a' + 10 : (c >= 'A' && c <= 'Z') ? c - 'A' + 10 : -1;
  return (v >= 0 && v < radix) ? v : -1;
}
#endif
