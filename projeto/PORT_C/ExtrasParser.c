/* j2c v4: ExtrasParser */
#include "j2c_all.h"

J2CMap * ExtrasParser__pending;
J2CSB * ExtrasParser__accumulating;
int32_t ExtrasParser__braceDepth;
MptInstance * ExtrasParser__accumulatingMpt;
void ExtrasParser___init(ExtrasParser *self) {
    if (!self) return;
}

ExtrasParser *ExtrasParser_new(void) {
    ExtrasParser *self = (ExtrasParser *)J2C_OBJECT_CALLOC(1, sizeof(ExtrasParser));
    if (!self) return NULL;
    self->__cls = ExtrasParser_CLSID;
    ExtrasParser___init(self);
    return self;
}

/* parcial: 1 TODO */
J2CList * ExtrasParser_getFunctionsFor(MptInstance * mpt) {
    J2CList * list = ((J2CList *)(J2CMap_get(ExtrasParser__pending, ((const void *)(mpt)))));
    return ((list != NULL) ? list : J2C_TODO("metodo desconhecido", "Collections"));
}

/* completo: 0 TODO */
void ExtrasParser_reset(void) {
    J2CMap_clear(ExtrasParser__pending);
    (ExtrasParser__accumulating = NULL);
    (ExtrasParser__accumulatingMpt = NULL);
    (ExtrasParser__braceDepth = 0);
}

/* completo: 0 TODO */
bool ExtrasParser_isExtrasLine(const char * t) {
    if ((ExtrasParser__accumulating != NULL)) {
        {
        return true;
        }
    }
    return (Str_contains(t, "$VID:{") || Str_contains(t, "$GIF:{"));
}

/* completo: 0 TODO */
void ExtrasParser_handleLine(const char * t, MptInstance * currentMpt) {
    if ((currentMpt == NULL)) {
        return;
    }
    if ((ExtrasParser__accumulating == NULL)) {
        {
        (ExtrasParser__accumulating = J2CSB_new());
        (ExtrasParser__accumulatingMpt = currentMpt);
        (ExtrasParser__braceDepth = 0);
        }
    }
    J2CSB_appendC(J2CSB_append(ExtrasParser__accumulating, t), ' ');
    for (int32_t i = 0; (i < Str_len(t)); (i++)) {
        {
        uint16_t c = Str_charAt(t, i);
        if ((c == '{')) {
            (ExtrasParser__braceDepth++);
        } else if ((c == '}')) {
            (ExtrasParser__braceDepth--);
        }
        }
    }
    if ((ExtrasParser__braceDepth <= 0)) {
        {
        const char * fullBlock = J2CSB_str(ExtrasParser__accumulating);
        (ExtrasParser__accumulating = NULL);
        MptInstance * targetMpt = ExtrasParser__accumulatingMpt;
        (ExtrasParser__accumulatingMpt = NULL);
        if (Str_contains(fullBlock, "$VID:{")) {
            {
            ExtrasParser_handleVidLine(fullBlock, targetMpt);
            }
        } else if (Str_contains(fullBlock, "$GIF:{")) {
            {
            ExtrasParser_handleGifLine(fullBlock, targetMpt);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void ExtrasParser_handleVidLine(const char * t, MptInstance * currentMpt) {
    VidFunction * f = VidFunction_new();
    (f->skip = ExtrasParser_extractIntAfter(t, "$SKIP:"));
    (f->width = ExtrasParser_extractIntAfter(t, "$W:"));
    (f->height = ExtrasParser_extractIntAfter(t, "$H:"));
    (f->muteBgm = ExtrasParser_extractYesNotAfter(t, "$MUTE_BGM:"));
    (f->muteSe = ExtrasParser_extractYesNotAfter(t, "$MUTE_SE:"));
    (f->muteVideo = ExtrasParser_extractYesNotAfter(t, "$MUTE_VIDEO:"));
    (f->endAno = ExtrasParser_extractYesNotAfter(t, "$END_ANO:"));
    (f->fullscreen = ExtrasParser_extractYesNotAfter(t, "$FULLSCREEN:"));
    (f->fixo = ExtrasParser_extractYesNotAfter(t, "$FIXO:"));
    const char * newBgmRaw = ExtrasParser_extractRawValueAfter(t, "$NEW_BGM:");
    if (((newBgmRaw != NULL) && (!ExtrasParser_isNotValue(newBgmRaw)))) {
        {
        (f->hasNewBgm = true);
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                (f->newBgmId = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(newBgmRaw)), (int32_t)(10)))));
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * ignored = j2c_te1;
                    (void)ignored;
                    (f->hasNewBgm = false);
                }
            }
        }
        }
    }
    int32_t stopPos = Str_indexOf(t, "$STOP:{");
    if ((stopPos >= 0)) {
        {
        int32_t stopEnd = Str_indexOfCharFrom(t, '}', stopPos);
        if ((stopEnd > stopPos)) {
            {
            const char * stopBlock = Str_sub2(t, stopPos, (stopEnd + 1));
            (f->stopEnabled = ExtrasParser_extractLeadingYesNot(stopBlock, "$STOP:{"));
            if (f->stopEnabled) {
                {
                const char * anoRaw = ExtrasParser_extractRawValueAfter(stopBlock, "$ANO:");
                if (((anoRaw != NULL) && (!ExtrasParser_isNotValue(anoRaw)))) {
                    {
                    (f->hasStopPoint = true);
                    (f->stopAno = ExtrasParser_extractIntAfter(stopBlock, "$ANO:"));
                    (f->stopMpt = ExtrasParser_extractIntAfter(stopBlock, "$MPT:"));
                    }
                }
                }
            }
            }
        }
        }
    }
    J2CList * list = ((J2CList *)(J2CMap_get(ExtrasParser__pending, ((const void *)(currentMpt)))));
    if ((list == NULL)) {
        {
        (list = J2CList_new());
        J2CMap_putK(ExtrasParser__pending, ((const void *)((void *)(currentMpt))), (void *)((void *)(list)), J2C_K_PTR);
        }
    }
    J2CList_add(list, (void *)(f));
    (currentMpt->used = true);
}

/* completo: 0 TODO */
void ExtrasParser_handleGifLine(const char * t, MptInstance * currentMpt) {
    GifFunction * f = GifFunction_new();
    (f->gifIndex = ExtrasParser_extractIntAfter(t, "$ID:"));
    J2CList * list = ((J2CList *)(J2CMap_get(ExtrasParser__pending, ((const void *)(currentMpt)))));
    if ((list == NULL)) {
        {
        (list = J2CList_new());
        J2CMap_putK(ExtrasParser__pending, ((const void *)((void *)(currentMpt))), (void *)((void *)(list)), J2C_K_PTR);
        }
    }
    J2CList_add(list, (void *)(f));
    (currentMpt->used = true);
}

/* completo: 0 TODO */
bool ExtrasParser_extractLeadingYesNot(const char * block, const char * openTag) {
    int32_t p = Str_indexOf(block, openTag);
    if ((p < 0)) {
        return false;
    }
    (p += Str_len(openTag));
    int32_t n = Str_len(block);
    while (((p < n) && J2C_isWhitespace(Str_charAt(block, p)))) {
        (p++);
    }
    int32_t start = p;
    while ((p < n)) {
        {
        uint16_t c = Str_charAt(block, p);
        if (((c == ',') || (c == '}'))) {
            break;
        }
        (p++);
        }
    }
    const char * raw = Str_trim(Str_sub2(block, start, p));
    return Str_eqIC(raw, "yes");
}

/* completo: 0 TODO */
bool ExtrasParser_extractYesNotAfter(const char * s, const char * tag) {
    const char * raw = ExtrasParser_extractRawValueAfter(s, tag);
    return ((raw != NULL) && Str_eqIC(Str_trim(raw), "yes"));
}

/* completo: 0 TODO */
const char * ExtrasParser_extractRawValueAfter(const char * s, const char * tag) {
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
    while ((p < n)) {
        {
        uint16_t c = Str_charAt(s, p);
        if ((((c == ',') || (c == '}')) || (c == '{'))) {
            break;
        }
        (p++);
        }
    }
    return Str_sub2(s, start, p);
}

/* completo: 0 TODO */
bool ExtrasParser_isNotValue(const char * raw) {
    const char * trimmed = Str_trim(raw);
    return (Str_eqIC(trimmed, "not") || (Str_len(trimmed) == 0));
}

/* completo: 0 TODO */
int32_t ExtrasParser_extractIntAfter(const char * s, const char * tag) {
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

void ExtrasParser__clinit(void) {
    ExtrasParser__pending = J2CMap_new();
    ExtrasParser__accumulating = NULL;
    ExtrasParser__braceDepth = 0;
    ExtrasParser__accumulatingMpt = NULL;
}

