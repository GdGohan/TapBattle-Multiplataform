/* j2c v4: CnvBuilder */
#include "j2c_all.h"

int32_t CnvBuilder_IO_BUFFER;
Pattern * CnvBuilder_CNV_PATTERN;
Pattern * CnvBuilder_SPR_HEADER_PATTERN;
void CnvBuilder___init(CnvBuilder *self) {
    if (!self) return;
}

CnvBuilder *CnvBuilder_new(void) {
    CnvBuilder *self = (CnvBuilder *)J2C_OBJECT_CALLOC(1, sizeof(CnvBuilder));
    if (!self) return NULL;
    self->__cls = CnvBuilder_CLSID;
    CnvBuilder___init(self);
    return self;
}

/* completo: 0 TODO */
int8_t * CnvBuilder_build__0(const char * packName, File * cnvFile) {
    return CnvBuilder_build__1(packName, cnvFile, NULL);
}

/* completo: 0 TODO */
int8_t * CnvBuilder_build__1(const char * packName, File * cnvFile, ErrorReporter * reporter) {
    return CnvBuilder_build__3(packName, CnvBuilder_readFastText(cnvFile), File_getName(cnvFile), reporter);
}

/* completo: 0 TODO */
int8_t * CnvBuilder_build__2(const char * packName, const char * content) {
    return CnvBuilder_build__3(packName, content, "(texto)", NULL);
}

/* completo: 0 TODO */
int8_t * CnvBuilder_build__3(const char * packName, const char * content, const char * fileName, ErrorReporter * reporter) {
    bool isChar = Str_matches(packName, "char\\d{2}");
    if ((reporter != NULL)) {
        {
        CnvBuilder_checkForMalformedRecords(packName, fileName, content, reporter);
        }
    }
    Matcher * m = Pattern_matcher(CnvBuilder_CNV_PATTERN, content);
    ByteArrayOutputStream * out = ByteArrayOutputStream_new();
    while (Matcher_find(m)) {
        {
        int32_t src = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        int32_t x = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 2)), (int32_t)(10))));
        int32_t y = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 3)), (int32_t)(10))));
        int32_t w = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 4)), (int32_t)(10))));
        int32_t h = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 5)), (int32_t)(10))));
        if (isChar) {
            {
            (x >>= 1);
            (y >>= 1);
            (w >>= 1);
            (h >>= 1);
            }
        }
        ByteArrayOutputStream_writeArray(out, (src & 0xFF));
        CnvBuilder_writeShortBE(out, x);
        CnvBuilder_writeShortBE(out, y);
        CnvBuilder_writeShortBE(out, w);
        CnvBuilder_writeShortBE(out, h);
        }
    }
    return ByteArrayOutputStream_toByteArray(out);
}

/* parcial: 2 TODO */
void CnvBuilder_checkForMalformedRecords(const char * packName, const char * fileName, const char * content, ErrorReporter * reporter) {
    Matcher * headers = Pattern_matcher(CnvBuilder_SPR_HEADER_PATTERN, content);
    Matcher * wellFormed = Pattern_matcher(CnvBuilder_CNV_PATTERN, content);
    J2CList * matchStarts = J2CList_new();
    while (Matcher_find(wellFormed)) {
        J2CList_add(matchStarts, J2C_box(Matcher_start(wellFormed)));
    }
    int32_t matchIdx = 0;
    int32_t lost = 0;
    while (Matcher_find(headers)) {
        {
        int32_t sprIndex = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(headers, 1)), (int32_t)(10))));
        int32_t headerEnd = Matcher_end(headers);
        bool matched = false;
        while (((matchIdx < J2CList_size(matchStarts)) && (J2C_unboxi(J2CList_get(matchStarts, matchIdx)) < headerEnd))) {
            {
            (matchIdx++);
            }
        }
        if ((matchIdx < J2CList_size(matchStarts))) {
            {
            int32_t gap = (J2C_unboxi(J2CList_get(matchStarts, matchIdx)) - headerEnd);
            if (((gap >= 0) && (gap <= 10))) {
                {
                (matched = true);
                (matchIdx++);
                }
            }
            }
        }
        if ((!matched)) {
            {
            (lost++);
            int32_t lineNumber = CnvBuilder_countLines(content, Matcher_start(headers));
            const char * rawLine = CnvBuilder_extractLineAt(content, Matcher_start(headers));
            ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_fieldTag(Builder_rawLine(Builder_lineNumber(Builder_fileKind(Builder_fileName(Builder_pacFolder(CompileError_builder(), packName), fileName), "cnv"), lineNumber), rawLine), J2C_concat("$SPR_", Str_valueOfI((int32_t)(sprIndex)))), J2C_concat(J2C_concat(J2C_concat(J2C_concat("$SPR_", Str_valueOfI((int32_t)(sprIndex))), " está malformado (campo não-inteiro, faltando, ou fora do padrão $src/$x/$y/$w/$h) "), "e será DESCARTADO do binário — isso desalinha o índice de TODOS os $SPR_N seguintes, "), "pois o compilador identifica sprites pela ordem, não pelo número do rótulo")));
            }
        }
        }
    }
    if ((lost > 0)) {
        {
        ErrorReporter_reportIfPresent__0(reporter, Builder_message(Builder_fileKind(Builder_fileName(Builder_pacFolder(Builder_severity(CompileError_builder(), J2C_TODO("campo de objeto sem tipo", "WARNING")), packName), fileName), "cnv"), J2C_concat(J2C_concat(Str_valueOfI((int32_t)(lost)), " registro(s) malformado(s) detectado(s) neste arquivo — "), "a partir do primeiro registro perdido, todo $SPR_N no jogo pode estar apontando para o sprite errado")));
        }
    }
}

/* completo: 0 TODO */
int32_t CnvBuilder_countLines(const char * content, int32_t uptoIndex) {
    int32_t line = 1;
    for (int32_t i = 0; ((i < uptoIndex) && (i < Str_len(content))); (i++)) {
        {
        if ((Str_charAt(content, i) == '\n')) {
            (line++);
        }
        }
    }
    return line;
}

/* completo: 0 TODO */
const char * CnvBuilder_extractLineAt(const char * content, int32_t index) {
    int32_t start = Str_lastIndexOfCharFrom(content, '\n', index);
    (start = ((start < 0) ? 0 : (start + 1)));
    int32_t end = Str_indexOfCharFrom(content, '\n', index);
    if ((end < 0)) {
        (end = Str_len(content));
    }
    return Str_trim(Str_sub2(content, start, end));
}

/* completo: 0 TODO */
void CnvBuilder_writeShortBE(OutputStream * os, int32_t v) {
    OutputStream_writeArray(os, (((uint32_t)(intptr_t)(v) >> (8)) & 0xFF));
    OutputStream_writeArray(os, (v & 0xFF));
}

/* parcial: 1 TODO */
const char * CnvBuilder_readFastText(File * f) {
    FileInputStream * in = FileInputStream_new(f);
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ByteArrayOutputStream * out = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, CnvBuilder_IO_BUFFER);
            int32_t volatile r;
            while (((r = InputStream_readArray(((InputStream *)(in)), buf)) != (-1))) {
                {
                ByteArrayOutputStream_write(out, buf, 0, r);
                }
            }
            const char * j2c_return_2 = J2C_TODO("new de classe externa", "String");
            J2C_ex_pop(&j2c_tf1);
            FileInputStream_close(in);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                FileInputStream_close(in);
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            FileInputStream_close(in);
        }
    }
}

void CnvBuilder__clinit(void) {
    CnvBuilder_IO_BUFFER = ((2 * 1024) * 1024);
    CnvBuilder_CNV_PATTERN = Pattern_compile("\\$src:(-?\\d+),\\s*\\$x:(-?\\d+),\\s*\\$y:(-?\\d+),\\s*\\$w:(-?\\d+),\\s*\\$h:(-?\\d+)");
    CnvBuilder_SPR_HEADER_PATTERN = Pattern_compile("\\$SPR_(\\d+):");
}

