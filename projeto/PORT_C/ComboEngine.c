/* j2c v4: ComboEngine */
#include "j2c_all.h"

int32_t ComboEngine_DIR_F;
int32_t ComboEngine_DIR_B;
int32_t ComboEngine_DIR_U;
int32_t ComboEngine_DIR_D;
J2CMap * ComboEngine_BUTTONS;
int32_t ComboEngine_allButtons;
int32_t ComboEngine_defWindow;
int32_t ComboEngine_defLead;
bool ComboEngine_debugInput;
J2CMap * ComboEngine_CACHE;
bool ComboEngine_loadedButtons;
bool ComboEngine_parseNoGlobals;
int32_t ComboEngine_overridden;
int32_t ComboEngine_MAXEV;
int32_t * * ComboEngine_evFrame;
int32_t * * ComboEngine_evDir;
int32_t * * ComboEngine_evPressed;
bool * * ComboEngine_evChg;
int32_t * ComboEngine_count;
int32_t * ComboEngine_head;
int32_t * ComboEngine_frame;
int32_t * ComboEngine_prevDir;
int32_t * ComboEngine_prevBtn;
int32_t * ComboEngine_prevKey;
int32_t ComboEngine_DIRBITS;
int32_t * ComboEngine_pending;
int32_t * ComboEngine_cooldown;
int32_t ComboEngine_startState;
void ComboEngine___init(ComboEngine *self) {
    if (!self) return;
}

ComboEngine *ComboEngine_new(void) {
    ComboEngine *self = (ComboEngine *)J2C_OBJECT_CALLOC(1, sizeof(ComboEngine));
    if (!self) return NULL;
    self->__cls = ComboEngine_CLSID;
    ComboEngine___init(self);
    return self;
}

/* completo: 0 TODO */
void ComboEngine_reload(void) {
    J2CMap_clear(ComboEngine_CACHE);
    (ComboEngine_loadedButtons = false);
    for (int32_t p = 0; (p < 2); (p++)) {
        {
        (ComboEngine_count[p] = 0);
        (ComboEngine_pending[p] = (-1));
        (ComboEngine_cooldown[p] = 0);
        }
    }
}

/* parcial: 2 TODO */
void ComboEngine_loadButtons(Context * ctx) {
    if (ComboEngine_loadedButtons) {
        return;
    }
    (ComboEngine_loadedButtons = true);
    J2CMap_clear(ComboEngine_BUTTONS);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("A"))), (void *)(J2C_box(16384)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("X"))), (void *)(J2C_box(256)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("B1"))), (void *)(J2C_box(1048576)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("B2"))), (void *)(J2C_box(2097152)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("B3"))), (void *)(J2C_box(4194304)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("B4"))), (void *)(J2C_box(8388608)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("R"))), (void *)(J2C_box(553648128)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("S"))), (void *)(J2C_box(8192)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("T"))), (void *)(J2C_box(65536)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("Y"))), (void *)(J2C_box(524288)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("G"))), (void *)(J2C_box(32768)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("K"))), (void *)(J2C_box(2048)), J2C_K_STR);
    J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)("Z"))), (void *)(J2C_box(1073741824)), J2C_K_STR);
    J2CList * lines = ComboEngine_readLines(AndroidData_getFile(ctx, "Config/combos/buttons.ini"));
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
        const char * raw = (const char *)J2CList_get(lines, j2c_iNone);
        {
        const char * l = ComboEngine_stripComment(raw);
        int32_t eq = Str_indexOfC(l, '=');
        if ((eq <= 0)) {
            continue;
        }
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                J2CMap_putK(ComboEngine_BUTTONS, ((const void *)((void *)(J2C_strkeep(Str_toUpper(Str_trim(Str_sub2(l, 0, eq))))))), (void *)(J2C_box(((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_sub(l, (eq + 1)))), (int32_t)(10)))))), J2C_K_STR);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                    void * e = j2c_te1;
                    (void)e;
                    LogUtil_log(J2C_concat(J2C_concat("combos/buttons.ini: valor inválido em '", raw), "'"));
                }
            }
        }
        }
    }
    (ComboEngine_allButtons = 0);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2CMap_values(ComboEngine_BUTTONS)); j2c_iNone++) {
        void * v = (void *)J2CList_get(J2CMap_values(ComboEngine_BUTTONS), j2c_iNone);
        (ComboEngine_allButtons |= J2C_unbox_i(v));
    }
}

/* completo: 0 TODO */
J2CList * ComboEngine_readLines(File * f) {
    J2CList * out = J2CList_new();
    if (((f == NULL) || (!File_isFile(f)))) {
        return out;
    }
    BufferedReader * volatile r = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (r = BufferedReader_newFileReader(FileReader_new(f)));
            const char * volatile l = NULL;
            while (((l = BufferedReader_readLine(r)) != NULL)) {
                J2CList_add(out, (void *)(J2C_strkeep(l)));
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                LogUtil_log(J2C_concat(J2C_concat(J2C_concat("combos: erro lendo ", ((const char *)(f))), ": "), J2C_ex_toString(e)));
            } else {
                if ((r != NULL)) {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    BufferedReader_close(r);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((r != NULL)) {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                BufferedReader_close(r);
            }
        }
    }
    return out;
}

/* completo: 0 TODO */
const char * ComboEngine_stripComment(const char * s) {
    const char * t = Str_trim(s);
    if (((Str_startsWith(t, ";") || Str_startsWith(t, "//")) || Str_startsWith(t, "#"))) {
        return "";
    }
    int32_t c = Str_indexOfC(t, ';');
    if ((c >= 0)) {
        (t = Str_trim(Str_sub2(t, 0, c)));
    }
    return t;
}

/* completo: 0 TODO */
void ComboEngine_preload(Context * ctx, int32_t p1, int32_t p2) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            ComboEngine_loadButtons(ctx);
            int32_t * base = J2C_ARRLIT(int32_t, 2, p1, p2);
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(base); j2c_iNone++) {
                int32_t b = base[j2c_iNone];
                {
                if ((b < 0)) {
                    continue;
                }
                ComboEngine_forChar(ctx, b);
                for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(CharT_formsFor(b)); j2c_iNone++) {
                    void * f = (void *)J2CList_get(CharT_formsFor(b), j2c_iNone);
                    ComboEngine_forChar(ctx, J2C_unbox_i(f));
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                void * e = j2c_te1;
                (void)e;
                LogUtil_log(J2C_concat("ComboEngine.preload: ", J2C_ex_toString(e)));
            }
        }
    }
}

/* parcial: 4 TODO */
J2CList * ComboEngine_forChar(Context * ctx, int32_t charId) {
    J2CList * hit = ((J2CList *)(J2CMap_get(ComboEngine_CACHE, ((const void *)(J2C_box(charId))))));
    if ((hit != NULL)) {
        return hit;
    }
    ComboEngine_loadButtons(ctx);
    J2CList * all = J2CList_new();
    (ComboEngine_parseNoGlobals = false);
    (ComboEngine_overridden = 0);
    const char * two = Str_format("%02d", (int64_t)(charId));
    File * dir = AndroidData_getFile(ctx, J2C_concat("Config/combos/char", two));
    if (File_isDirectory(dir)) {
        {
        File * * files = File_listFiles(dir);
        if ((files != NULL)) {
            {
            J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), NULL, (void *)NULL, J2C_K_STR);
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * f = files[j2c_iNone];
                if ((File_isFile(f) && Str_endsWith(Str_toLower(File_getName(f)), ".ini"))) {
                    ComboEngine_parse(f, all, true);
                }
            }
            }
        }
        }
    }
    ComboEngine_parse(AndroidData_getFile(ctx, J2C_concat(J2C_concat("Config/combos/char", two), ".ini")), all, true);
    int32_t ownCount = J2CList_size(all);
    if ((!ComboEngine_parseNoGlobals)) {
        ComboEngine_parse(AndroidData_getFile(ctx, "Config/combos/combo.ini"), all, false);
    }
    LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("combos[char ", Str_valueOfI((int32_t)(charId))), "]: "), Str_valueOfI((int32_t)(ownCount))), " do personagem + "), Str_valueOfI((int32_t)((J2CList_size(all) - ownCount)))), " globais"), ((ComboEngine_overridden > 0) ? J2C_concat(J2C_concat(" (", Str_valueOfI((int32_t)(ComboEngine_overridden))), " global(is) substituído(s) por ter o mesmo nome)") : "")), (ComboEngine_parseNoGlobals ? " [globals=off]" : "")));
    J2CList_sortCmp(all, (J2CCmpFn)ComboEngine_anon1_compare, (void *)ComboEngine_anon1_new(), J2C_K_PTR);
    J2CMap_putK(ComboEngine_CACHE, ((const void *)(J2C_box(charId))), (void *)((void *)(all)), J2C_K_INT);
    return all;
}

/* parcial: 2 TODO */
void ComboEngine_parse(File * f, J2CList * out, bool charFile) {
    if ((!File_isFile(f))) {
        return;
    }
    Combo * cur = NULL;
    const char * curName = NULL;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ComboEngine_readLines(f)); j2c_iNone++) {
        const char * raw = (const char *)J2CList_get(ComboEngine_readLines(f), j2c_iNone);
        {
        const char * l = ComboEngine_stripComment(raw);
        if (Str_isEmpty(l)) {
            continue;
        }
        if ((Str_startsWith(l, "[") && Str_endsWith(l, "]"))) {
            {
            ComboEngine_finish(cur, out);
            (curName = Str_trim(Str_sub2(l, 1, (Str_len(l) - 1))));
            if (Str_eqIC(curName, "Config")) {
                {
                (cur = NULL);
                }
            } else {
                {
                (cur = Combo_new());
                (cur->name = J2C_strkeep(curName));
                (cur->source = J2C_strkeep(File_getName(f)));
                }
            }
            continue;
            }
        }
        int32_t eq = Str_indexOfC(l, '=');
        if ((eq <= 0)) {
            continue;
        }
        const char * k = Str_toLower(Str_trim(Str_sub2(l, 0, eq)));
        const char * v = Str_trim(Str_sub(l, (eq + 1)));
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                if ((cur == NULL)) {
                    {
                    if (Str_eq(k, "window")) {
                        (ComboEngine_defWindow = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                    } else if (Str_eq(k, "lead")) {
                        (ComboEngine_defLead = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                    } else if (Str_eq(k, "debug")) {
                        (ComboEngine_debugInput = ((Str_eq(v, "1") || Str_eqIC(v, "true")) || Str_eqIC(v, "yes")));
                    } else if ((Str_eq(k, "globals") && charFile)) {
                        (ComboEngine_parseNoGlobals = ((Str_eq(v, "0") || Str_eqIC(v, "off")) || Str_eqIC(v, "no")));
                    }
                    J2C_ex_pop(&j2c_tf1);
                    continue;
                    }
                }
                if (Str_eq(k, "input")) {
                    (cur->seq = ComboEngine_parseSeq(v));
                } else if (Str_eq(k, "ano")) {
                    (cur->ano = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                } else if (Str_eq(k, "type")) {
                    (cur->type = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                } else if (Str_eq(k, "window")) {
                    (cur->window = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                } else if (Str_eq(k, "cost")) {
                    (cur->cost = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                } else if (Str_eq(k, "near")) {
                    (cur->maxDist = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                } else if (Str_eq(k, "flash")) {
                    (cur->noFlash = ((Str_eq(v, "0") || Str_eqIC(v, "no")) || Str_eqIC(v, "off")));
                } else if (Str_eq(k, "priority")) {
                    (cur->priority = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                } else if (Str_eq(k, "air")) {
                    (cur->air = (Str_eqIC(v, "ground") ? 1 : (Str_eqIC(v, "air") ? 2 : 0)));
                } else if (Str_eq(k, "when")) {
                    (cur->when = (Str_eqIC(v, "cancel") ? 1 : (Str_eqIC(v, "any") ? 2 : 0)));
                } else if (Str_eq(k, "from")) {
                    (cur->from = ComboEngine_parseRanges(v));
                } else if ((Str_eq(k, "enabled") && ((Str_eq(v, "0") || Str_eqIC(v, "no")) || Str_eqIC(v, "false")))) {
                    (cur->seq = NULL);
                } else {
                    LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("combos: chave desconhecida '", k), "' em ["), curName), "] ("), File_getName(f)), ")"));
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                    void * e = j2c_te1;
                    (void)e;
                    LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("combos: valor inválido '", Str_trim(raw)), "' em ["), curName), "] ("), File_getName(f)), "): "), J2C_ex_getMessage(e)));
                    if ((cur != NULL)) {
                        (cur->seq = NULL);
                    }
                }
            }
        }
        }
    }
    ComboEngine_finish(cur, out);
}

/* completo: 0 TODO */
void ComboEngine_finish(Combo * c, J2CList * out) {
    if ((((c == NULL) || (c->seq == NULL)) || (J2C_ALEN(c->seq) == 0))) {
        return;
    }
    if (((c->ano < 0) && (c->type < 0))) {
        {
        LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat("combos: [", c->name), "] ignorado: informe 'ano' e/ou 'type' ("), c->source), ")"));
        return;
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(out); j2c_iNone++) {
        Combo * o = (Combo *)J2CList_get(out, j2c_iNone);
        if (Str_eq(o->name, c->name)) {
            {
            (ComboEngine_overridden++);
            return;
            }
        }
    }
    J2CList_add(out, (void *)(c));
}

/* completo: 0 TODO */
int32_t * ComboEngine_parseRanges(const char * v) {
    const char * * parts = Str_split(v, ",");
    int32_t * r = J2C_NEWARR(int32_t, (J2C_ALEN(parts) * 2));
    for (int32_t i = 0; (i < J2C_ALEN(parts)); (i++)) {
        {
        const char * p = Str_trim(parts[i]);
        int32_t dash = Str_indexOfCharFrom(p, '-', 1);
        if ((dash > 0)) {
            {
            (r[(i * 2)] = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_sub2(p, 0, dash))), (int32_t)(10)))));
            (r[((i * 2) + 1)] = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_sub(p, (dash + 1)))), (int32_t)(10)))));
            }
        } else {
            {
            (r[(i * 2)] = (r[((i * 2) + 1)] = ((int32_t)(J2C_parseIntRadix((const char *)(p), (int32_t)(10))))));
            }
        }
        }
    }
    return r;
}

/* parcial: 2 TODO */
Token * * ComboEngine_parseSeq(const char * v) {
    const char * * parts = Str_split(v, ",");
    Token * * seq = J2C_NEWARR(Token *, J2C_ALEN(parts));
    for (int32_t i = 0; (i < J2C_ALEN(parts)); (i++)) {
        {
        Token * t = Token_new();
        for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(Str_split(parts[i], "\\+")); j2c_iNone++) {
            const char * raw = Str_split(parts[i], "\\+")[j2c_iNone];
            {
            const char * p = Str_toUpper(Str_trim(raw));
            if (Str_isEmpty(p)) {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)("token vazio"))))) return (Token * *)0;   /* ninguem captura: sai como o Java (sem o crash) */
            }
            if (Str_eq(p, "N")) {
                {
                (t->neutral = true);
                continue;
                }
            }
            if (Str_startsWith(p, "#")) {
                {
                (t->buttons |= ((int32_t)(J2C_parseIntRadix((const char *)(Str_sub(p, 1)), (int32_t)(10)))));
                continue;
                }
            }
            void * b = ((void *)(J2CMap_get(ComboEngine_BUTTONS, ((const void *)(p)))));
            if ((b != NULL)) {
                {
                (t->buttons |= J2C_unbox_i(b));
                continue;
                }
            }
            int32_t d = 0;
            const char * rest = p;
            if ((((Str_eq(rest, "UF") || Str_eq(rest, "UB")) || Str_eq(rest, "DF")) || Str_eq(rest, "DB"))) {
                {
                (d = (((Str_charAt(rest, 0) == 'U') ? ComboEngine_DIR_U : ComboEngine_DIR_D) | ((Str_charAt(rest, 1) == 'F') ? ComboEngine_DIR_F : ComboEngine_DIR_B)));
                }
            } else if (Str_eq(rest, "U")) {
                (d = ComboEngine_DIR_U);
            } else if (Str_eq(rest, "D")) {
                (d = ComboEngine_DIR_D);
            } else if (Str_eq(rest, "F")) {
                (d = ComboEngine_DIR_F);
            } else if (Str_eq(rest, "B")) {
                (d = ComboEngine_DIR_B);
            } else {
                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_IllegalArgumentException, (const char *)(J2C_concat(J2C_concat("token inválido '", Str_trim(raw)), "'")))))) return (Token * *)0;   /* ninguem captura: sai como o Java (sem o crash) */
            }
            (t->dir |= d);
            }
        }
        (seq[i] = t);
        }
    }
    return seq;
}

/* completo: 0 TODO */
int32_t ComboEngine_dirMask(int32_t key, bool facingLeft) {
    bool up = ((key & 1) != 0);
    bool down = ((key & 2) != 0);
    bool left = ((key & 4) != 0);
    bool right = ((key & 8) != 0);
    bool fwd = (facingLeft ? left : right);
    bool back = (facingLeft ? right : left);
    return ((((fwd ? ComboEngine_DIR_F : 0) | (back ? ComboEngine_DIR_B : 0)) | (up ? ComboEngine_DIR_U : 0)) | (down ? ComboEngine_DIR_D : 0));
}

/* completo: 0 TODO */
void ComboEngine_record(int32_t p, int32_t key, bool facingLeft) {
    if (((p < 0) || (p > 1))) {
        return;
    }
    if ((!ComboEngine_loadedButtons)) {
        ComboEngine_loadButtons(Utility_activ);
    }
    if ((ComboEngine_allButtons == 0)) {
        return;
    }
    (ComboEngine_frame[p]++);
    if ((ComboEngine_cooldown[p] > 0)) {
        (ComboEngine_cooldown[p]--);
    }
    int32_t dir = ComboEngine_dirMask(key, facingLeft);
    int32_t btn = (key & ComboEngine_allButtons);
    int32_t pressed = (btn & (~ComboEngine_prevBtn[p]));
    bool chg = (dir != ComboEngine_prevDir[p]);
    if ((chg || (pressed != 0))) {
        {
        int32_t i = ComboEngine_head[p];
        (ComboEngine_evFrame[p][i] = ComboEngine_frame[p]);
        (ComboEngine_evDir[p][i] = dir);
        (ComboEngine_evPressed[p][i] = pressed);
        (ComboEngine_evChg[p][i] = chg);
        (ComboEngine_head[p] = ((i + 1) % ComboEngine_MAXEV));
        if ((ComboEngine_count[p] < ComboEngine_MAXEV)) {
            (ComboEngine_count[p]++);
        }
        }
    }
    if (ComboEngine_debugInput) {
        {
        int32_t fresh = ((key & (~ComboEngine_prevKey[p])) & (~ComboEngine_DIRBITS));
        if ((fresh != 0)) {
            {
            int32_t unknown = (fresh & (~ComboEngine_allButtons));
            Utility_showToast__1(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("tecla: ", Str_valueOfI((int32_t)((fresh & ComboEngine_allButtons)))), " ["), ComboEngine_buttonNames((fresh & ComboEngine_allButtons))), "]"), ((unknown != 0) ? J2C_concat(" desconhecido=", Str_valueOfI((int32_t)(unknown))) : "")));
            }
        }
        }
    }
    (ComboEngine_prevKey[p] = key);
    (ComboEngine_prevDir[p] = dir);
    (ComboEngine_prevBtn[p] = btn);
}

/* parcial: 3 TODO */
const char * ComboEngine_buttonNames(int32_t mask) {
    J2CSB * sb = J2CSB_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2C_TODO("HashMap.entrySet")); j2c_iNone++) {
        Entry * e = (Entry *)J2CList_get(J2C_TODO("HashMap.entrySet"), j2c_iNone);
        {
        if ((((intptr_t)(mask) & (intptr_t)(J2C_TODO("metodo de objeto sem tipo", "intValue"))) != 0)) {
            {
            if ((J2CSB_len(sb) > 0)) {
                J2CSB_append(sb, '+');
            }
            J2CSB_append(sb, J2C_TODO("metodo inexistente", "Entry.getKey"));
            }
        }
        }
    }
    return ((J2CSB_len(sb) > 0) ? J2CSB_str(sb) : Str_valueOfI(mask));
}

/* completo: 0 TODO */
int32_t ComboEngine_evIndex(int32_t p, int32_t back) {
    return (((((ComboEngine_head[p] - 1) - back) % ComboEngine_MAXEV) + ComboEngine_MAXEV) % ComboEngine_MAXEV);
}

/* completo: 0 TODO */
bool ComboEngine_tokenMatches(Token * t, int32_t p, int32_t i) {
    int32_t dir = ComboEngine_evDir[p][i];
    if ((t->buttons != 0)) {
        {
        if (((ComboEngine_evPressed[p][i] & t->buttons) != t->buttons)) {
            return false;
        }
        if (t->neutral) {
            return (dir == 0);
        }
        if ((t->dir != 0)) {
            return ((dir & t->dir) == t->dir);
        }
        return true;
        }
    }
    if ((!ComboEngine_evChg[p][i])) {
        return false;
    }
    if (t->neutral) {
        return (dir == 0);
    }
    return (dir == t->dir);
}

/* completo: 0 TODO */
bool ComboEngine_matchSeq(Combo * c, int32_t p) {
    int32_t window = ((c->window > 0) ? c->window : ComboEngine_defWindow);
    int32_t n = J2C_ALEN(c->seq);
    int32_t back = 0;
    int32_t nextFrame = (-1);
    for (int32_t k = (n - 1); (k >= 0); (k--)) {
        {
        bool found = false;
        while ((back < ComboEngine_count[p])) {
            {
            int32_t i = ComboEngine_evIndex(p, back);
            int32_t f = ComboEngine_evFrame[p][i];
            if ((k == (n - 1))) {
                {
                if (((ComboEngine_frame[p] - f) > ComboEngine_defLead)) {
                    return false;
                }
                }
            } else if (((nextFrame - f) > window)) {
                {
                return false;
                }
            }
            (back++);
            if (ComboEngine_tokenMatches(c->seq[k], p, i)) {
                {
                (nextFrame = f);
                (found = true);
                break;
                }
            }
            }
        }
        if ((!found)) {
            return false;
        }
        }
    }
    return true;
}

/* completo: 0 TODO */
bool ComboEngine_tryStart(TCBManajer * t, GlobalWork * gw, int32_t p, bool cancelCtx) {
    if (((((p < 0) || (p > 1)) || (ComboEngine_cooldown[p] > 0)) || (ComboEngine_count[p] == 0))) {
        return false;
    }
    if (TCBManajer_AICtrl[p]) {
        return false;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            J2CList * list = ComboEngine_forChar(Utility_activ, TCBManajer_LoadData[(p + 3)]);
            if ((J2CList_size(list) == 0)) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            bool air = (TCBManajer_PlayerYPos[p] != 15728640);
            int32_t curAno = ((TCBManajer_objExec != NULL) ? TCBManajer_objExec->ano : (-1));
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
                Combo * c = (Combo *)J2CList_get(list, j2c_iNone);
                {
                if (((c->when == 0) && cancelCtx)) {
                    continue;
                }
                if (((c->when == 1) && (!cancelCtx))) {
                    continue;
                }
                if (((c->air == 1) && air)) {
                    continue;
                }
                if (((c->air == 2) && (!air))) {
                    continue;
                }
                if (((cancelCtx && (c->from != NULL)) && (!ComboEngine_inRanges(c->from, curAno)))) {
                    continue;
                }
                if (((c->cost > 0) && (TCBManajer_Synchro[p] < c->cost))) {
                    continue;
                }
                if (((c->maxDist > 0) && (J2C_absI(((TCBManajer_PlayerXPos[0] >> 16) - (TCBManajer_PlayerXPos[1] >> 16))) > c->maxDist))) {
                    continue;
                }
                if ((!ComboEngine_matchSeq(c, p))) {
                    continue;
                }
                int32_t row = ((c->type >= 0) ? c->type : (air ? (TCBManajer_PlayerAir[p] ? 6 : 3) : 0));
                (TCBManajer_SpecialType[p] = row);
                (ComboEngine_pending[p] = c->ano);
                bool superMove = ((row >= 9) && (row <= 12));
                (ComboEngine_startState = (superMove ? 923 : ((cancelCtx && (!c->noFlash)) ? 929 : 880)));
                if (((c->cost > 0) && (!superMove))) {
                    TCBManajer_SYNCHRO_DEC(t, gw, p, c->cost);
                }
                (ComboEngine_count[p] = 0);
                (ComboEngine_cooldown[p] = 6);
                if (Utility_DebugMode2()) {
                    Utility_showToast__1(J2C_concat(J2C_concat(J2C_concat(J2C_concat("combo: ", c->name), ((c->ano >= 0) ? J2C_concat(" ano=", Str_valueOfI((int32_t)(c->ano))) : "")), " type="), Str_valueOfI((int32_t)(row))));
                }
                bool j2c_return_3 = true;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                void * e = j2c_te1;
                (void)e;
                LogUtil_log(J2C_concat("ComboEngine.tryStart: ", J2C_ex_toString(e)));
            }
        }
    }
    return false;
}

/* completo: 0 TODO */
bool ComboEngine_inRanges(int32_t * r, int32_t v) {
    for (int32_t i = 0; ((i + 1) < J2C_ALEN(r)); (i += 2)) {
        if (((v >= r[i]) && (v <= r[(i + 1)]))) {
            return true;
        }
    }
    return false;
}

/* completo: 0 TODO */
int32_t ComboEngine_takeAno(int32_t p) {
    if (((p < 0) || (p > 1))) {
        return (-1);
    }
    int32_t a = ComboEngine_pending[p];
    (ComboEngine_pending[p] = (-1));
    return a;
}

void ComboEngine__clinit(void) {
    ComboEngine_DIR_F = 1;
    ComboEngine_DIR_B = 2;
    ComboEngine_DIR_U = 4;
    ComboEngine_DIR_D = 8;
    ComboEngine_BUTTONS = J2CMap_new();
    ComboEngine_defWindow = 12;
    ComboEngine_defLead = 3;
    ComboEngine_CACHE = J2CMap_new();
    ComboEngine_MAXEV = 32;
    ComboEngine_evFrame = J2C_NEWARR2(int32_t *, 2, ComboEngine_MAXEV);
    ComboEngine_evDir = J2C_NEWARR2(int32_t *, 2, ComboEngine_MAXEV);
    ComboEngine_evPressed = J2C_NEWARR2(int32_t *, 2, ComboEngine_MAXEV);
    ComboEngine_evChg = J2C_NEWARR2(bool *, 2, ComboEngine_MAXEV);
    ComboEngine_count = J2C_NEWARR(int32_t, 2);
    ComboEngine_head = J2C_NEWARR(int32_t, 2);
    ComboEngine_frame = J2C_NEWARR(int32_t, 2);
    ComboEngine_prevDir = J2C_NEWARR(int32_t, 2);
    ComboEngine_prevBtn = J2C_NEWARR(int32_t, 2);
    ComboEngine_prevKey = J2C_NEWARR(int32_t, 2);
    ComboEngine_DIRBITS = ((((((((((1 | 2) | 4) | 8) | 16) | 32) | 64) | 128) | 512) | 1024) | 4096);
    ComboEngine_pending = J2C_ARRLIT(int32_t, 2, (-1), (-1));
    ComboEngine_cooldown = J2C_NEWARR(int32_t, 2);
    ComboEngine_startState = 880;
}

