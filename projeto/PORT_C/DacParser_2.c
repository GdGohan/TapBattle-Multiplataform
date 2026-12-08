/* j2c v4: DacParser_2 */
#include "j2c_all.h"

void DacParser_2___init(DacParser_2 *self, InputStream * is, int32_t anoCount) {
    if (!self) return;
    (self->br = BufferedReader_new(InputStreamReader_new(is, NULL)));
    (self->rebuilder = DacRebuilder_new(anoCount));
}

DacParser_2 *DacParser_2_new(InputStream * is, int32_t anoCount) {
    DacParser_2 *self = (DacParser_2 *)J2C_OBJECT_CALLOC(1, sizeof(DacParser_2));
    if (!self) return NULL;
    self->__cls = DacParser_2_CLSID;
    DacParser_2___init(self, is, anoCount);
    return self;
}

/* completo: 0 TODO */
DacRebuilder * DacParser_2_parse(DacParser_2 *self) {
    (self->currentAno = NULL);
    (self->currentMpt = NULL);
    (self->inOpt = false);
    (self->inRaz = false);
    while (DacParser_2_readLine(self)) {
        {
        const char * t = Str_trim(self->line);
        if ((Str_len(t) == 0)) {
            continue;
        }
        if ((((Str_eq(t, "}") || Str_eq(t, "},")) || Str_eq(t, "{")) || Str_eq(t, "{,"))) {
            {
            continue;
            }
        }
        if (Str_startsWith(t, "$ANO_")) {
            {
            DacParser_2_handleAnoHeader(self, t);
            (self->currentMpt = NULL);
            (self->inOpt = false);
            (self->inRaz = false);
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
            DacParser_2_handlePrio(self, t);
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
            DacParser_2_handleLink(self, t);
            continue;
            }
        }
        if (Str_startsWith(t, "$MPTS:{")) {
            {
            continue;
            }
        }
        if (Str_startsWith(t, "$MPT_")) {
            {
            DacParser_2_handleMptHeader(self, t);
            (self->inOpt = false);
            (self->inRaz = false);
            continue;
            }
        }
        if ((self->currentMpt == NULL)) {
            {
            continue;
            }
        }
        if (Str_contains(t, "$TIME:")) {
            {
            int32_t v = DacParser_2_extractAfter(self, t, "$TIME:");
            MptInstance_setTime(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$IMG:")) {
            {
            int32_t v = DacParser_2_extractAfter(self, t, "$IMG:");
            MptInstance_setImg(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$MID:[")) {
            {
            DacParser_2_handleMid(self, t);
            }
        }
        if (Str_contains(t, "$WACTFLAG:")) {
            {
            int32_t v = DacParser_2_extractAfter(self, t, "$WACTFLAG:");
            MptInstance_setWactFlag(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$SE:")) {
            {
            int32_t v = DacParser_2_extractAfter(self, t, "$SE:");
            MptInstance_setSe(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$XSPEED:")) {
            {
            int32_t v = DacParser_2_extractAfter(self, t, "$XSPEED:");
            MptInstance_setMoveXSpeed(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$YSPEED:")) {
            {
            int32_t v = DacParser_2_extractAfter(self, t, "$YSPEED:");
            MptInstance_setMoveYSpeed(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$XACCEL:")) {
            {
            int32_t v = DacParser_2_extractAfter(self, t, "$XACCEL:");
            MptInstance_setMoveXAccel(self->currentMpt, v);
            }
        }
        if (Str_contains(t, "$YACCEL:")) {
            {
            int32_t v = DacParser_2_extractAfter(self, t, "$YACCEL:");
            MptInstance_setMoveYAccel(self->currentMpt, v);
            }
        }
        if (Str_startsWith(t, "$HT_")) {
            {
            DacParser_2_handleHit(self, t);
            }
        }
        if (Str_contains(t, "$OPT:{")) {
            {
            (self->inOpt = true);
            DacParser_2_handleOptLine(self, t);
            }
        } else if ((self->inOpt && (Str_contains(t, "$FLAG:") || Str_contains(t, "B[")))) {
            {
            DacParser_2_handleOptLine(self, t);
            }
        }
        if (Str_contains(t, "$RAZ:{")) {
            {
            (self->inRaz = true);
            DacParser_2_handleRazLine(self, t);
            }
        } else if ((self->inRaz && (((Str_contains(t, "$ROT:") || Str_contains(t, "$ALPHA:")) || Str_contains(t, "$XZOOM:")) || Str_contains(t, "$YZOOM:")))) {
            {
            DacParser_2_handleRazLine(self, t);
            }
        }
        }
    }
    return self->rebuilder;
}

/* completo: 0 TODO */
bool DacParser_2_readLine(DacParser_2 * self) {
    const char * line = BufferedReader_readLine(self->br);
    if (line != NULL && Str_startsWith(line, "\xEF\xBB\xBF")) line = Str_sub(line, 3);
    self->line = J2C_strkeep(line);
    return self->line != NULL;
}

/* completo: 0 TODO */
int32_t DacParser_2_extractInt(DacParser_2 *self, const char * s) {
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
int32_t DacParser_2_extractAfter(DacParser_2 *self, const char * s, const char * tag) {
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
void DacParser_2_handleAnoHeader(DacParser_2 * self, const char * t) {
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
    self->currentAno->used = true;
}

/* completo: 0 TODO */
void DacParser_2_handlePrio(DacParser_2 *self, const char * t) {
    int32_t v = DacParser_2_extractAfter(self, t, "$PRIO:");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            AnoInstance_setPriority(self->currentAno, v);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
}

/* completo: 0 TODO */
void DacParser_2_handleLink(DacParser_2 *self, const char * t) {
    if ((self->currentAno == NULL)) {
        return;
    }
    int32_t bx = DacParser_2_extractAfter(self, t, "$BX:");
    int32_t by = DacParser_2_extractAfter(self, t, "$BY:");
    int32_t flag = DacParser_2_extractAfter(self, t, "$FLAG:");
    int32_t ano12 = DacParser_2_extractAfter(self, t, "$ANO:");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            AnoInstance_addLink(self->currentAno, bx, by, 0, flag, 0, ano12);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
}

/* completo: 0 TODO */
void DacParser_2_handleMptHeader(DacParser_2 * self, const char * t) {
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
void DacParser_2_handleMid(DacParser_2 *self, const char * t) {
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
void DacParser_2_handleHit(DacParser_2 *self, const char * t) {
    if ((self->currentMpt == NULL)) {
        return;
    }
    int32_t flagBase = DacParser_2_extractAfter(self, t, "$FLAG:");
    int32_t posCoords = Str_indexOf(t, "$COORDS:");
    if ((posCoords < 0)) {
        return;
    }
    int32_t b1 = Str_indexOfCharFrom(t, '[', posCoords);
    int32_t b2 = Str_indexOfCharFrom(t, ']', (b1 + 1));
    if (((b1 < 0) || (b2 < 0))) {
        return;
    }
    const char * inside = Str_replace(Str_sub2(t, (b1 + 1), b2), " ", "");
    const char * * parts = Str_split(inside, ",");
    if ((J2C_ALEN(parts) < 4)) {
        return;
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
void DacParser_2_handleOptLine(DacParser_2 *self, const char * t) {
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
        (flag = DacParser_2_extractAfter(self, t, "$FLAG:"));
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
void DacParser_2_handleRazLine(DacParser_2 *self, const char * t) {
    if ((self->currentMpt == NULL)) {
        return;
    }
    int32_t rot = (self->currentMpt->raz->used ? self->currentMpt->raz->rot : 0);
    int32_t alpha = (self->currentMpt->raz->used ? self->currentMpt->raz->alpha : 256);
    int32_t xz = (self->currentMpt->raz->used ? self->currentMpt->raz->xzoom : 100);
    int32_t yz = (self->currentMpt->raz->used ? self->currentMpt->raz->yzoom : 100);
    if (Str_contains(t, "$ROT:")) {
        {
        (rot = DacParser_2_extractAfter(self, t, "$ROT:"));
        }
    }
    if (Str_contains(t, "$ALPHA:")) {
        {
        (alpha = DacParser_2_extractAfter(self, t, "$ALPHA:"));
        }
    }
    if (Str_contains(t, "$XZOOM:")) {
        {
        (xz = DacParser_2_extractAfter(self, t, "$XZOOM:"));
        }
    }
    if (Str_contains(t, "$YZOOM:")) {
        {
        (yz = DacParser_2_extractAfter(self, t, "$YZOOM:"));
        }
    }
    MptInstance_setRaz(self->currentMpt, rot, alpha, xz, yz);
}

