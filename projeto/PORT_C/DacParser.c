/* j2c v4: DacParser */
#include "j2c_all.h"

const char * * DacParser_KNOWN_MPT_TAGS;
const char * * DacParser_KNOWN_ANO_TAGS;
const char * * DacParser_KNOWN_ALL_TAGS;
void DacParser___init__0(DacParser *self, InputStream * is, int32_t anoCount) {
    if (!self) return;
    J2C_TODO("this(...)");
}

DacParser *DacParser_new__0(InputStream * is, int32_t anoCount) {
    DacParser *self = (DacParser *)J2C_OBJECT_CALLOC(1, sizeof(DacParser));
    if (!self) return NULL;
    self->__cls = DacParser_CLSID;
    DacParser___init__0(self, is, anoCount);
    return self;
}

void DacParser___init__1(DacParser *self, InputStream * is, int32_t anoCount, ErrorReporter * reporter, const char * fileName, const char * pacFolder) {
    if (!self) return;
    (self->br = BufferedReader_new(InputStreamReader_new(is, NULL)));
    (self->rebuilder = DacRebuilder_new(anoCount));
    (self->reporter = reporter);
    (self->fileName = J2C_strkeep(fileName));
    (self->pacFolder = J2C_strkeep(pacFolder));
}

DacParser *DacParser_new__1(InputStream * is, int32_t anoCount, ErrorReporter * reporter, const char * fileName, const char * pacFolder) {
    DacParser *self = (DacParser *)J2C_OBJECT_CALLOC(1, sizeof(DacParser));
    if (!self) return NULL;
    self->__cls = DacParser_CLSID;
    DacParser___init__1(self, is, anoCount, reporter, fileName, pacFolder);
    return self;
}

/* completo: 0 TODO */
const char * DacParser_extractLeadingTag(const char * t) {
    Matcher * m = Pattern_matcher(Pattern_compile("^(\\$[A-Za-z_]+[:_])"), t);
    return (Matcher_find(m) ? Matcher_group(m, 1) : NULL);
}

/* completo: 0 TODO */
bool DacParser_looksLikeRootBlockHeader(const char * t) {
    return Matcher_find(Pattern_matcher(Pattern_compile("^\\$[A-Za-z]+_\\d+\\s*:\\s*\\{"), t));
}

/* completo: 0 TODO */
DacRebuilder * DacParser_parse(DacParser *self) {
    (self->currentAno = NULL);
    (self->currentMpt = NULL);
    (self->inOpt = false);
    (self->inRaz = false);
    (self->lineNumber = 0);
    ExtrasParser_reset();
    while (DacParser_readLine(self)) {
        {
        const char * t = Str_trim(self->line);
        if ((Str_len(t) == 0)) {
            continue;
        }
        if (ExtrasParser_isExtrasLine(t)) {
            {
            ExtrasParser_handleLine(t, self->currentMpt);
            continue;
            }
        }
        if ((((Str_eq(t, "}") || Str_eq(t, "},")) || Str_eq(t, "{")) || Str_eq(t, "{,"))) {
            {
            continue;
            }
        }
        if (Str_startsWith(t, "$ANO_")) {
            {
            DacParser_handleAnoHeader(self, t);
            (self->currentMpt = NULL);
            (self->inOpt = false);
            (self->inRaz = false);
            continue;
            }
        }
        if ((((DacParser_looksLikeRootBlockHeader(t) && (!Str_startsWith(t, "$MPT_"))) && (!Str_startsWith(t, "$LINK_"))) && (!Str_startsWith(t, "$HT_")))) {
            {
            const char * tag = DacParser_extractLeadingTag(t);
            if ((tag != NULL)) {
                {
                if ((self->currentAno == NULL)) {
                    {
                    DacParser_reportUnknownTag(self, tag, J2C_ARRLIT(const char *, 1, "$ANO_"), J2C_concat("Linha parece um cabeçalho de bloco no nível raiz, mas não é $ANO_ — ", "se a intenção era iniciar um novo ANO, este bloco inteiro será perdido"));
                    }
                } else {
                    {
                    DacParser_reportUnknownTag(self, tag, J2C_ARRLIT(const char *, 2, "$ANO_", "$MPT_"), J2C_concat("Linha parece um cabeçalho de bloco numerado, mas não é $ANO_ nem $MPT_ — ", "se a intenção era um novo $ANO_ ou $MPT_N, este bloco inteiro será perdido"));
                    }
                }
                }
            }
            continue;
            }
        }
        if ((self->currentAno == NULL)) {
            {
            continue;
            }
        }
        if (Str_contains(t, "$PRIO:")) {
            {
            DacParser_handlePrio(self, t);
            continue;
            }
        }
        if (Str_startsWith(t, "$LNKS:{")) {
            {
            continue;
            }
        }
        if (Str_startsWith(t, "$LINK_")) {
            {
            DacParser_handleLink(self, t);
            continue;
            }
        }
        if (Str_startsWith(t, "$MPTS:{")) {
            {
            (self->currentAno->used = true);
            continue;
            }
        }
        if (Str_startsWith(t, "$MPT_")) {
            {
            DacParser_handleMptHeader(self, t);
            (self->inOpt = false);
            (self->inRaz = false);
            continue;
            }
        }
        if ((self->currentMpt == NULL)) {
            {
            if (Str_startsWith(t, "$")) {
                {
                const char * tag = DacParser_extractLeadingTag(t);
                if (((tag != NULL) && (!DacParser_matchesAny(tag, DacParser_KNOWN_ANO_TAGS)))) {
                    {
                    DacParser_reportUnknownTag(self, tag, DacParser_KNOWN_MPT_TAGS, J2C_concat(J2C_concat(J2C_concat("Linha com tag \"", tag), "\" encontrada dentro de um $ANO_ mas fora de qualquer $MPT_ — "), "verifique se falta um cabeçalho $MPT_N antes desta linha"));
                    }
                }
                }
            }
            continue;
            }
        }
        if (Str_contains(t, "$TIME:")) {
            {
            void * v = DacParser_extractAfterChecked(self, t, "$TIME:", 0, 16383);
            if ((v != NULL)) {
                MptInstance_setTime(self->currentMpt, v);
            }
            }
        }
        if (Str_contains(t, "$IMG:")) {
            {
            void * v = DacParser_extractAfterChecked(self, t, "$IMG:", (-32768), 65535);
            if ((v != NULL)) {
                MptInstance_setImg(self->currentMpt, v);
            }
            }
        }
        if (Str_contains(t, "$MID:[")) {
            {
            DacParser_handleMid(self, t);
            }
        }
        if (Str_contains(t, "$WACTFLAG:")) {
            {
            void * v = DacParser_extractAfterChecked(self, t, "$WACTFLAG:", (-32768), 65535);
            if ((v != NULL)) {
                MptInstance_setWactFlag(self->currentMpt, v);
            }
            }
        }
        if (Str_contains(t, "$SE:")) {
            {
            void * v = DacParser_extractAfterChecked(self, t, "$SE:", 0, 16383);
            if ((v != NULL)) {
                MptInstance_setSe(self->currentMpt, v);
            }
            }
        }
        if (Str_contains(t, "$XSPEED:")) {
            {
            int32_t v = DacParser_pixelsToInternal(self, t, "$XSPEED:");
            MptInstance_setMoveXSpeed(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$YSPEED:")) {
            {
            int32_t v = DacParser_pixelsToInternal(self, t, "$YSPEED:");
            MptInstance_setMoveYSpeed(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$XACCEL:")) {
            {
            int32_t v = DacParser_pixelsToInternal(self, t, "$XACCEL:");
            MptInstance_setMoveXAccel(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$YACCEL:")) {
            {
            int32_t v = DacParser_pixelsToInternal(self, t, "$YACCEL:");
            MptInstance_setMoveYAccel(self->currentMpt, v);
            }
        }
        if (Str_startsWith(t, "$HT_")) {
            {
            DacParser_handleHit(self, t);
            }
        }
        if (Str_contains(t, "$OPT:{")) {
            {
            (self->inOpt = true);
            DacParser_handleOptLine(self, t);
            }
        } else if ((self->inOpt && (Str_contains(t, "$FLAG:") || Str_contains(t, "B[")))) {
            {
            DacParser_handleOptLine(self, t);
            }
        }
        if (Str_contains(t, "$RAZ:{")) {
            {
            (self->inRaz = true);
            DacParser_handleRazLine(self, t);
            }
        } else if ((self->inRaz && (((Str_contains(t, "$ROT:") || Str_contains(t, "$ALPHA:")) || Str_contains(t, "$XZOOM:")) || Str_contains(t, "$YZOOM:")))) {
            {
            DacParser_handleRazLine(self, t);
            }
        }
        if (Str_startsWith(t, "$")) {
            {
            if (((DacParser_looksLikeRootBlockHeader(t) && (!Str_startsWith(t, "$MPT_"))) && (!Str_startsWith(t, "$HT_")))) {
                {
                const char * tag = DacParser_extractLeadingTag(t);
                if ((tag != NULL)) {
                    {
                    DacParser_reportUnknownTag(self, tag, J2C_ARRLIT(const char *, 2, "$ANO_", "$MPT_"), J2C_concat(J2C_concat("Cabeçalho de bloco numerado desconhecido dentro de $MPT_", Str_valueOfI((int32_t)(self->currentMpt->index))), " — se a intenção era um novo $ANO_ ou $MPT_, este bloco será perdido"));
                    }
                }
                }
            } else {
                {
                DacParser_checkAllTagsInLine(self, t);
                }
            }
            }
        }
        }
    }
    return self->rebuilder;
}

/* completo: 0 TODO */
bool DacParser_readLine(DacParser * self) {
    const char * line = BufferedReader_readLine(self->br);
    if (line != NULL && Str_startsWith(line, "\xEF\xBB\xBF")) line = Str_sub(line, 3);
    self->line = J2C_strkeep(line);
    if (self->line != NULL) self->lineNumber++;
    return self->line != NULL;
}

/* completo: 0 TODO */
void DacParser_reportError__0(DacParser *self, const char * fieldTag, const char * message) {
    DacParser_reportError__1(self, fieldTag, message, NULL);
}

/* completo: 0 TODO */
void DacParser_reportError__1(DacParser *self, const char * fieldTag, const char * message, const char * suggestion) {
    if ((self->reporter == NULL)) {
        return;
    }
    ErrorReporter_report__1(self->reporter, Builder_suggestion(Builder_message(Builder_mptIndex(Builder_anoIndex(Builder_fieldTag(Builder_rawLine(Builder_lineNumber(Builder_pacFolder(Builder_fileName(Builder_fileKind(CompileError_builder(), "dac"), self->fileName), self->pacFolder), self->lineNumber), ((self->line != NULL) ? Str_trim(self->line) : NULL)), fieldTag), ((self->currentAno != NULL) ? self->currentAno->index : NULL)), ((self->currentMpt != NULL) ? self->currentMpt->index : NULL)), message), suggestion));
}

/* completo: 0 TODO */
void DacParser_checkAllTagsInLine(DacParser *self, const char * t) {
    Matcher * m = Pattern_matcher(Pattern_compile("\\$[A-Za-z_]+[:_]?"), t);
    while (Matcher_find(m)) {
        {
        const char * candidate = Matcher_group(m, NULL);
        if (((!Str_endsWith(candidate, ":")) && (!Str_endsWith(candidate, "_")))) {
            (candidate = J2C_concat(candidate, ":"));
        }
        if ((!DacParser_matchesAny(candidate, DacParser_KNOWN_ALL_TAGS))) {
            {
            DacParser_reportUnknownTag(self, candidate, DacParser_KNOWN_ALL_TAGS, ((self->currentMpt != NULL) ? J2C_concat("Tag desconhecida dentro de $MPT_", Str_valueOfI((int32_t)(self->currentMpt->index))) : J2C_concat("Tag desconhecida dentro de $ANO_", Str_valueOfI((int32_t)(((self->currentAno != NULL) ? self->currentAno->index : "?"))))));
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool DacParser_matchesAny(const char * tag, const char * * known) {
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(known); j2c_iNone++) {
        const char * k = known[j2c_iNone];
        {
        if (Str_eq(tag, k)) {
            return true;
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
void DacParser_reportUnknownTag(DacParser *self, const char * tag, const char * * known, const char * context) {
    if ((self->reporter == NULL)) {
        return;
    }
    const char * suggestion = TagSuggester_suggest(Str_replaceAll(tag, "[:_]$", ""), DacParser_stripSuffixes(known));
    DacParser_reportError__1(self, tag, J2C_concat(J2C_concat(J2C_concat("Tag desconhecida: \"", tag), "\". "), context), suggestion);
}

/* completo: 0 TODO */
const char * * DacParser_stripSuffixes(const char * * tags) {
    const char * * out = J2C_NEWARR(const char *, J2C_ALEN(tags));
    for (int32_t i = 0; (i < J2C_ALEN(tags)); (i++)) {
        (out[i] = Str_replaceAll(tags[i], "[:_]$", ""));
    }
    return out;
}

/* completo: 0 TODO */
void * DacParser_extractAfterChecked(DacParser *self, const char * s, const char * tag, int32_t min, int32_t max) {
    const char * raw = DacParser_rawValueAfter(self, s, tag);
    if ((raw == NULL)) {
        return NULL;
    }
    if (Str_contains(raw, ".")) {
        {
        DacParser_reportError__0(self, tag, J2C_concat(J2C_concat(J2C_concat(tag, " espera um inteiro, mas recebeu \""), raw), "\" (valor decimal)"));
        }
    }
    int32_t volatile value;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (value = ((int32_t)(((double)(J2C_parseDouble((const char *)(raw)))))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                void * e = j2c_te1;
                (void)e;
                DacParser_reportError__0(self, tag, J2C_concat(J2C_concat(J2C_concat(tag, " espera um valor numérico, mas recebeu \""), raw), "\""));
                return NULL;
            }
        }
    }
    if (((value < min) || (value > max))) {
        {
        DacParser_reportError__0(self, tag, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(tag, " = "), Str_valueOfI((int32_t)(value))), " está fora do range esperado ["), Str_valueOfI((int32_t)(min))), ".."), Str_valueOfI((int32_t)(max))), "] — será truncado ao gravar no binário"));
        }
    }
    return value;
}

/* completo: 0 TODO */
const char * DacParser_rawValueAfter(DacParser *self, const char * s, const char * tag) {
    int32_t p = Str_indexOf(s, tag);
    if ((p < 0)) {
        return NULL;
    }
    (p += Str_len(tag));
    int32_t n = Str_len(s);
    while (((p < n) && J2C_isWhitespace(Str_charAt(s, p)))) {
        (p++);
    }
    int32_t start = p;
    if (((p < n) && ((Str_charAt(s, p) == '-') || (Str_charAt(s, p) == '+')))) {
        (p++);
    }
    while (((p < n) && (J2C_isDigit(Str_charAt(s, p)) || (Str_charAt(s, p) == '.')))) {
        (p++);
    }
    if ((p == start)) {
        return NULL;
    }
    return Str_sub2(s, start, p);
}

/* completo: 0 TODO */
int32_t DacParser_extractInt(DacParser *self, const char * s) {
    if ((s == NULL)) {
        return 0;
    }
    int32_t n = Str_len(s);
    int32_t i = 0;
    while ((i < n)) {
        {
        uint16_t c = Str_charAt(s, i);
        if ((((c >= '0') && (c <= '9')) || (c == '-'))) {
            break;
        }
        (i++);
        }
    }
    if ((i >= n)) {
        return 0;
    }
    int32_t start = i;
    (i++);
    while ((i < n)) {
        {
        uint16_t c = Str_charAt(s, i);
        if (((c < '0') || (c > '9'))) {
            break;
        }
        (i++);
        }
    }
    const char * num = Str_sub2(s, start, i);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(num), (int32_t)(10))));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t DacParser_extractAfter(DacParser *self, const char * s, const char * tag) {
    int32_t p = Str_indexOf(s, tag);
    if ((p < 0)) {
        return 0;
    }
    (p += Str_len(tag));
    int32_t n = Str_len(s);
    while (((p < n) && J2C_isWhitespace(Str_charAt(s, p)))) {
        (p++);
    }
    J2CSB * sb = J2CSB_new();
    if (((p < n) && ((Str_charAt(s, p) == '-') || (Str_charAt(s, p) == '+')))) {
        {
        J2CSB_appendI(sb, Str_charAt(s, p));
        (p++);
        }
    }
    while ((p < n)) {
        {
        uint16_t c = Str_charAt(s, p);
        if (((c >= '0') && (c <= '9'))) {
            {
            J2CSB_appendC(sb, c);
            (p++);
            }
        } else {
            {
            break;
            }
        }
        }
    }
    if ((J2CSB_len(sb) == 0)) {
        return 0;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(J2CSB_str(sb)), (int32_t)(10))));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t DacParser_extractYesNot(DacParser *self, const char * s, const char * tag) {
    int32_t p = Str_indexOf(s, tag);
    if ((p < 0)) {
        return 0;
    }
    (p += Str_len(tag));
    int32_t n = Str_len(s);
    while (((p < n) && J2C_isWhitespace(Str_charAt(s, p)))) {
        (p++);
    }
    J2CSB * sb = J2CSB_new();
    while (((p < n) && J2C_isLetter(Str_charAt(s, p)))) {
        {
        J2CSB_appendI(sb, Str_charAt(s, p));
        (p++);
        }
    }
    return (Str_eqIC(J2CSB_str(sb), "YES") ? 1 : 0);
}

/* completo: 0 TODO */
int32_t DacParser_pixelsToInternal(DacParser *self, const char * s, const char * tag) {
    int32_t p = Str_indexOf(s, tag);
    if ((p < 0)) {
        return 0;
    }
    (p += Str_len(tag));
    int32_t n = Str_len(s);
    while (((p < n) && J2C_isWhitespace(Str_charAt(s, p)))) {
        (p++);
    }
    J2CSB * sb = J2CSB_new();
    if (((p < n) && ((Str_charAt(s, p) == '-') || (Str_charAt(s, p) == '+')))) {
        {
        J2CSB_appendI(sb, Str_charAt(s, (p++)));
        }
    }
    bool hasDecimal = false;
    while ((p < n)) {
        {
        uint16_t c = Str_charAt(s, p);
        if (((c >= '0') && (c <= '9'))) {
            {
            J2CSB_appendC(sb, c);
            (p++);
            }
        } else if (((c == '.') && (!hasDecimal))) {
            {
            (hasDecimal = true);
            J2CSB_appendC(sb, c);
            (p++);
            }
        } else {
            break;
        }
        }
    }
    if ((J2CSB_len(sb) == 0)) {
        return 0;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (hasDecimal) {
                {
                int32_t j2c_return_2 = ((int32_t)((((double)(J2C_parseDouble((const char *)(J2CSB_str(sb))))) * 65536.0)));
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            } else {
                {
                int32_t raw = ((int32_t)(J2C_parseIntRadix((const char *)(J2CSB_str(sb)), (int32_t)(10))));
                if (((raw >= (-65536)) && (raw <= 65536))) {
                    {
                    int32_t j2c_return_3 = ((int32_t)((((double)(raw)) * 65536.0)));
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_3;
                    }
                }
                int32_t j2c_return_4 = raw;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_4;
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
void DacParser_handleAnoHeader(DacParser * self, const char * t) {
    if (self == NULL || self->rebuilder == NULL || t == NULL) return;
    const char * p = strstr(t, "$ANO_");
    if (p == NULL) return;
    p += 5;
    while ((*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == '\f' || *p == '\v')) p++;
    if (*p < '0' || *p > '9') return;
    int64_t value = 0;
    while (*p >= '0' && *p <= '9') {
        int32_t digit = *p - '0';
        if (value > (32766 - digit) / 10) return;
        value = value * 10 + digit;
        p++;
    }
    if (value >= DacRebuilder_getAnoCount(self->rebuilder)) return;
    self->currentAno = DacRebuilder_getAno(self->rebuilder, (int32_t)value);
}

/* completo: 0 TODO */
void DacParser_handlePrio(DacParser *self, const char * t) {
    int32_t v = DacParser_extractAfter(self, t, "$PRIO:");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IllegalArgumentException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            AnoInstance_setPriority(self->currentAno, v);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IllegalArgumentException)) {
                void * e = j2c_te1;
                (void)e;
                DacParser_reportError__0(self, "$PRIO", J2C_ex_getMessage(e));
            }
        }
    }
}

/* completo: 0 TODO */
void DacParser_handleLink(DacParser *self, const char * t) {
    if ((self->currentAno == NULL)) {
        return;
    }
    int32_t bx = DacParser_extractAfter(self, t, "$BX:");
    int32_t by = DacParser_extractAfter(self, t, "$BY:");
    int32_t spawnPos = DacParser_extractYesNot(self, t, "SPAWN_POS:");
    int32_t xy = DacParser_extractYesNot(self, t, "XY:");
    int32_t mpt = DacParser_extractYesNot(self, t, "MPT:");
    int32_t ano12 = DacParser_extractAfter(self, t, "$ANO:");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IllegalArgumentException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            AnoInstance_addLink(self->currentAno, bx, by, spawnPos, xy, mpt, ano12);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IllegalArgumentException)) {
                void * e = j2c_te1;
                (void)e;
                DacParser_reportError__0(self, "$LINK", J2C_ex_getMessage(e));
            }
        }
    }
}

/* completo: 0 TODO */
void DacParser_handleMptHeader(DacParser * self, const char * t) {
    if (self == NULL || self->currentAno == NULL || t == NULL) return;
    const char * p = strstr(t, "$MPT_");
    if (p == NULL) return;
    p += 5;
    while ((*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n' || *p == '\f' || *p == '\v')) p++;
    if (*p < '0' || *p > '9') return;
    int64_t value = 0;
    while (*p >= '0' && *p <= '9') {
        int32_t digit = *p - '0';
        if (value > (32767 - digit) / 10) return;
        value = value * 10 + digit;
        p++;
    }
    self->currentMpt = AnoInstance_getOrCreateMpt(self->currentAno, (int32_t)value);
}

/* completo: 0 TODO */
void DacParser_handleMid(DacParser *self, const char * t) {
    if ((self->currentMpt == NULL)) {
        return;
    }
    int32_t start = Str_indexOf(t, "$MID:[");
    if ((start < 0)) {
        return;
    }
    (start += Str_len("$MID:["));
    int32_t end = Str_indexOfCharFrom(t, ']', start);
    if ((end <= start)) {
        return;
    }
    const char * inside = Str_replace(Str_sub2(t, start, end), " ", "");
    const char * * parts = Str_split(inside, ",");
    if ((J2C_ALEN(parts) < 2)) {
        return;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int32_t x = ((int32_t)(J2C_parseIntRadix((const char *)(parts[0]), (int32_t)(10))));
            int32_t y = ((int32_t)(J2C_parseIntRadix((const char *)(parts[1]), (int32_t)(10))));
            MptInstance_setMid(self->currentMpt, x, y);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
}

/* completo: 0 TODO */
void DacParser_handleHit(DacParser *self, const char * t) {
    if ((self->currentMpt == NULL)) {
        return;
    }
    int32_t flagBase = DacParser_extractAfter(self, t, "$FLAG:");
    int32_t posCoords = Str_indexOf(t, "$COORDS:");
    if ((posCoords < 0)) {
        {
        DacParser_reportError__0(self, J2C_concat("$HT_", Str_valueOfI((int32_t)(J2CList_size(self->currentMpt->hits)))), "$HT_N sem $COORDS: — hit ignorado");
        return;
        }
    }
    int32_t b1 = Str_indexOfCharFrom(t, '[', posCoords);
    int32_t b2 = Str_indexOfCharFrom(t, ']', (b1 + 1));
    if (((b1 < 0) || (b2 < 0))) {
        {
        DacParser_reportError__0(self, "$COORDS", "$COORDS malformado (colchetes ausentes) — hit ignorado");
        return;
        }
    }
    const char * inside = Str_replace(Str_sub2(t, (b1 + 1), b2), " ", "");
    const char * * parts = Str_split(inside, ",");
    if ((J2C_ALEN(parts) < 4)) {
        {
        DacParser_reportError__0(self, "$COORDS", J2C_concat(J2C_concat("$COORDS espera 4 valores [x, y, w, h], mas encontrou ", Str_valueOfI((int32_t)(J2C_ALEN(parts)))), " — hit ignorado"));
        return;
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(parts); j2c_iNone++) {
        const char * p = parts[j2c_iNone];
        {
        if (Str_contains(p, ".")) {
            {
            DacParser_reportError__0(self, "$COORDS", J2C_concat(J2C_concat("$COORDS espera inteiros, mas encontrou \"", p), "\" (valor decimal)"));
            break;
            }
        }
        }
    }
    int32_t volatile x;
    int32_t volatile y;
    int32_t volatile w;
    int32_t volatile h;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (x = ((int32_t)(J2C_parseIntRadix((const char *)(parts[0]), (int32_t)(10)))));
            (y = ((int32_t)(J2C_parseIntRadix((const char *)(parts[1]), (int32_t)(10)))));
            (w = ((int32_t)(J2C_parseIntRadix((const char *)(parts[2]), (int32_t)(10)))));
            (h = ((int32_t)(J2C_parseIntRadix((const char *)(parts[3]), (int32_t)(10)))));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                DacParser_reportError__0(self, "$COORDS", "$COORDS contém valor não-numérico — hit ignorado");
                return;
            }
        }
    }
    bool longMode = false;
    if (((x < (-128)) || (x > 127))) {
        (longMode = true);
    }
    if (((y < (-128)) || (y > 127))) {
        (longMode = true);
    }
    if (((w < 0) || (w > 255))) {
        (longMode = true);
    }
    if (((h < 0) || (h > 255))) {
        (longMode = true);
    }
    MptInstance_addHit(self->currentMpt, flagBase, x, y, w, h, longMode);
}

/* completo: 0 TODO */
void DacParser_handleOptLine(DacParser *self, const char * t) {
    if ((self->currentMpt == NULL)) {
        return;
    }
    int32_t flag = (self->currentMpt->opt->used ? self->currentMpt->opt->flag : 0);
    int32_t * volatile data = J2C_NEWARR(int32_t, 4);
    if (self->currentMpt->opt->used) {
        {
        (data[0] = self->currentMpt->opt->data[0]);
        (data[1] = self->currentMpt->opt->data[1]);
        (data[2] = self->currentMpt->opt->data[2]);
        (data[3] = self->currentMpt->opt->data[3]);
        }
    }
    if (Str_contains(t, "$FLAG")) {
        {
        (flag = DacParser_extractAfter(self, t, "$FLAG:"));
        }
    }
    int32_t b1 = Str_indexOf(t, "B[");
    if ((b1 >= 0)) {
        {
        int32_t b2 = Str_indexOfCharFrom(t, ']', (b1 + 2));
        if ((b2 > b1)) {
            {
            const char * inside = Str_replace(Str_sub2(t, (b1 + 2), b2), " ", "");
            const char * * parts = Str_split(inside, ",");
            for (int32_t i = 0; ((i < 4) && (i < J2C_ALEN(parts))); (i++)) {
                {
                {
                    J2CExFrame j2c_tf1;
                    static const int32_t j2c_tc1[] = { J2C_EX_Exception };
                    J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                    if (setjmp(j2c_tf1.jb) == 0) {
                        (data[i] = ((int32_t)(J2C_parseIntRadix((const char *)(parts[i]), (int32_t)(10)))));
                        J2C_ex_pop(&j2c_tf1);
                    } else {
                        void *j2c_te1 = j2c_tf1.exc;
                        if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                            void * ignored = j2c_te1;
                            (void)ignored;
                        }
                    }
                }
                }
            }
            }
        }
        }
    }
    MptInstance_setOpt(self->currentMpt, flag, data[0], data[1], data[2], data[3]);
}

/* completo: 0 TODO */
void DacParser_handleRazLine(DacParser *self, const char * t) {
    if ((self->currentMpt == NULL)) {
        return;
    }
    int32_t rot = (self->currentMpt->raz->used ? self->currentMpt->raz->rot : 0);
    int32_t alpha = (self->currentMpt->raz->used ? self->currentMpt->raz->alpha : 256);
    int32_t xz = (self->currentMpt->raz->used ? self->currentMpt->raz->xzoom : 100);
    int32_t yz = (self->currentMpt->raz->used ? self->currentMpt->raz->yzoom : 100);
    if (Str_contains(t, "$ROT:")) {
        {
        (rot = DacParser_extractAfter(self, t, "$ROT:"));
        }
    }
    if (Str_contains(t, "$ALPHA:")) {
        {
        (alpha = DacParser_extractAfter(self, t, "$ALPHA:"));
        }
    }
    if (Str_contains(t, "$XZOOM:")) {
        {
        (xz = DacParser_extractAfter(self, t, "$XZOOM:"));
        }
    }
    if (Str_contains(t, "$YZOOM:")) {
        {
        (yz = DacParser_extractAfter(self, t, "$YZOOM:"));
        }
    }
    MptInstance_setRaz(self->currentMpt, rot, alpha, xz, yz);
}

void DacParser__clinit(void) {
    DacParser_KNOWN_MPT_TAGS = J2C_ARRLIT(const char *, 19, "$TIME:", "$IMG:", "$MID:", "$WACTFLAG:", "$SE:", "$MOVE:", "$XSPEED:", "$YSPEED:", "$XACCEL:", "$YACCEL:", "$HT_", "$OPT:", "$DATA:", "$RAZ:", "$FLAG:", "$ROT:", "$ALPHA:", "$XZOOM:", "$YZOOM:");
    DacParser_KNOWN_ANO_TAGS = J2C_ARRLIT(const char *, 5, "$PRIO:", "$LNKS:", "$LINK_", "$MPTS:", "$MPT_");
    DacParser_KNOWN_ALL_TAGS = J2C_ARRLIT(const char *, 30, "$ANO_", "$PRIO:", "$LNKS:", "$LINK_", "$MPTS:", "$MPT_", "$BX:", "$BY:", "$ANO:", "$TIME:", "$IMG:", "$MID:", "$WACTFLAG:", "$SE:", "$MOVE:", "$XSPEED:", "$YSPEED:", "$XACCEL:", "$YACCEL:", "$HITS:", "$HT_", "$FLAG:", "$COORDS:", "$OPT:", "$DATA:", "$RAZ:", "$ROT:", "$ALPHA:", "$XZOOM:", "$YZOOM:");
}

