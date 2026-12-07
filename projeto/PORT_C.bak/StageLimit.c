/* j2c v4: StageLimit */
#include "j2c_all.h"

bool StageLimit_armed;
int32_t StageLimit_STAGE_END;
int32_t StageLimit_STAGE_CENTER;
int32_t StageLimit_baseMin;
int32_t StageLimit_baseMax;
bool * StageLimit_prevWall;
J2CList * StageLimit_all;
J2CList * StageLimit_active;
int64_t StageLimit_stamp;
int32_t * StageLimit_prev;
int32_t * StageLimit_maxLife;
Pattern * StageLimit_KV;
void StageLimit___init(StageLimit *self) {
    if (!self) return;
}

StageLimit *StageLimit_new(void) {
    StageLimit *self = (StageLimit *)J2C_OBJECT_CALLOC(1, sizeof(StageLimit));
    if (!self) return NULL;
    self->__cls = StageLimit_CLSID;
    StageLimit___init(self);
    return self;
}

/* parcial: 8 TODO */
void StageLimit_load(void) {
    File * f = Utility_getFile("Config/StageLimit.dac");
    if ((!File_isFile(f))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if ((File_getParentFile(f) != NULL)) {
            File_mkdirs(File_getParentFile(f));
        }
        FileWriter * w = FileWriter_new(f);
        FileWriter_write(w, J2C_concat(J2C_concat(J2C_concat("// Stage limit: parede na borda do cenario. Tire o // da linha abaixo para ativar.\n", "// WALL BACK:-1 SIDE:both HP:30 DMG:100 EDGE:40 TILE:-1 STEP:1 MAX:1 SE:-1\n"), "// BACK cenario (-1 = qualquer) | SIDE left/right/both | HP % da barra de vida | EDGE px da borda\n"), "// TILE bloco de 512px (-1 = todos) | STEP frames de fundo a avancar | MAX quebras por round | SE efeito sonoro\n"));
        FileWriter_close(w);
        }
    }
    int64_t m = (File_isFile(f) ? File_lastModified(f) : (-1LL));
    if ((m == StageLimit_stamp)) {
        return;
    }
    (StageLimit_stamp = m);
    J2CList_clear(StageLimit_all);
    if ((m == (-1LL))) {
        return;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(f));
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                (line = Str_trim(line));
                if (((((Str_len(line) == 0) || Str_startsWith(line, "//")) || Str_startsWith(line, ";")) || Str_startsWith(line, "#"))) {
                    continue;
                }
                if ((!Str_startsWith(Str_toUpper(line), "WALL"))) {
                    continue;
                }
                Wall * w = Wall_new();
                Matcher * mt = Pattern_matcher(StageLimit_KV, Str_toLower(line));
                while (Matcher_find(mt)) {
                    {
                    const char * k = Str_toLower(Matcher_group(mt, 1));
                    const char * v = Str_toLower(Matcher_group(mt, 2));
                    {
                        J2CExFrame j2c_tf2;
                        static const int32_t j2c_tc2[] = { J2C_EX_NumberFormatException };
                        J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                        if (setjmp(j2c_tf2.jb) == 0) {
                            if (Str_eq(k, "side")) {
                                (w->side = (Str_eq(v, "left") ? 0 : (Str_eq(v, "right") ? 1 : 2)));
                            } else if (Str_eq(k, "back")) {
                                (w->back = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                            } else if (Str_eq(k, "hp")) {
                                (w->hp = J2C_maxI(1, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
                            } else if (Str_eq(k, "dmg")) {
                                (w->dmg = J2C_maxI(0, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
                            } else if (Str_eq(k, "edge")) {
                                (w->edge = J2C_maxI(1, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
                            } else if (Str_eq(k, "tile")) {
                                (w->tile = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                            } else if (Str_eq(k, "step")) {
                                (w->step = J2C_maxI(1, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
                            } else if (Str_eq(k, "max")) {
                                (w->max = J2C_maxI(1, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
                            } else if (Str_eq(k, "se")) {
                                (w->se = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                            } else if (Str_eq(k, "limit")) {
                                (w->limit = J2C_maxI(0, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
                            }
                            J2C_ex_pop(&j2c_tf2);
                        } else {
                            void *j2c_te2 = j2c_tf2.exc;
                            if (J2C_ex_is(j2c_te2, J2C_EX_NumberFormatException)) {
                                void * ignored = j2c_te2;
                                (void)ignored;
                            }
                        }
                    }
                    }
                }
                J2CList_add(StageLimit_all, (void *)(w));
                }
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* completo: 0 TODO */
void StageLimit_roundStart(int32_t backNo, int32_t * life) {
    StageLimit_load();
    J2CList_clear(StageLimit_active);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(StageLimit_all); j2c_iNone++) {
        Wall * w = (Wall *)J2CList_get(StageLimit_all, j2c_iNone);
        {
        if (((w->back == (-1)) || (w->back == backNo))) {
            {
            (w->curHp = w->hp);
            (w->breaks = 0);
            J2CList_add(StageLimit_active, (void *)(w));
            }
        }
        }
    }
    for (int32_t i = 0; (i < 2); (i++)) {
        {
        (StageLimit_prev[i] = life[i]);
        (StageLimit_maxLife[i] = J2C_maxI(1, life[i]));
        }
    }
    (StageLimit_prevWall[0] = (StageLimit_prevWall[1] = false));
    StageLimit_applyLimits();
    (StageLimit_armed = (!(J2CList_size(StageLimit_active) == 0)));
}

/* completo: 0 TODO */
void StageLimit_disarm(void) {
    (StageLimit_armed = false);
    J2CList_clear(StageLimit_active);
    (StageLimit_baseMin = 0);
    (StageLimit_baseMax = StageLimit_STAGE_END);
}

/* completo: 0 TODO */
void StageLimit_applyLimits(void) {
    int32_t lo = 0;
    int32_t hi = StageLimit_STAGE_END;
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(StageLimit_active); j2c_iNone++) {
        Wall * w = (Wall *)J2CList_get(StageLimit_active, j2c_iNone);
        {
        if (((w->limit <= 0) || (w->breaks >= w->max))) {
            continue;
        }
        int32_t d = (w->limit << 16);
        if ((w->side != 1)) {
            (lo = J2C_maxI(lo, (StageLimit_STAGE_CENTER - d)));
        }
        if ((w->side != 0)) {
            (hi = J2C_minI(hi, (StageLimit_STAGE_CENTER + d)));
        }
        }
    }
    (StageLimit_baseMin = J2C_minI(lo, StageLimit_STAGE_CENTER));
    (StageLimit_baseMax = J2C_maxI(hi, StageLimit_STAGE_CENTER));
}

/* completo: 0 TODO */
bool StageLimit_limited(Wall * w, bool left) {
    return (((w->limit > 0) && (w->breaks < w->max)) && (left ? (w->side != 1) : (w->side != 0)));
}

/* completo: 0 TODO */
Wall * StageLimit_tick(int32_t * life, int32_t * playerX, int32_t backX, int32_t baseX, bool * damageWall) {
    if ((!StageLimit_armed)) {
        return NULL;
    }
    Wall * broken = NULL;
    bool release = false;
    for (int32_t p = 0; (p < 2); (p++)) {
        {
        bool hit = (damageWall[p] && (!StageLimit_prevWall[p]));
        (StageLimit_prevWall[p] = damageWall[p]);
        if ((!hit)) {
            continue;
        }
        bool left = (((playerX[p] - backX) >> 16) < 240);
        if ((left ? (baseX > StageLimit_baseMin) : (baseX < StageLimit_baseMax))) {
            continue;
        }
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(StageLimit_active); j2c_iNone++) {
            Wall * w = (Wall *)J2CList_get(StageLimit_active, j2c_iNone);
            {
            if ((!StageLimit_limited(w, left))) {
                continue;
            }
            (w->breaks++);
            (w->curHp = w->hp);
            if ((w->breaks >= w->max)) {
                (release = true);
            }
            if ((broken == NULL)) {
                (broken = w);
            }
            }
        }
        }
    }
    for (int32_t p = 0; (p < 2); (p++)) {
        {
        int32_t dmg = (StageLimit_prev[p] - life[p]);
        (StageLimit_prev[p] = life[p]);
        if ((dmg <= 0)) {
            continue;
        }
        int32_t sx = ((playerX[p] - backX) >> 16);
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(StageLimit_active); j2c_iNone++) {
            Wall * w = (Wall *)J2CList_get(StageLimit_active, j2c_iNone);
            {
            if ((w->breaks >= w->max)) {
                continue;
            }
            bool left = (sx <= w->edge);
            bool right = (sx >= (480 - w->edge));
            if ((!((((w->side == 0) && left) || ((w->side == 1) && right)) || ((w->side == 2) && (left || right))))) {
                continue;
            }
            (w->curHp -= ((((dmg * 100) / StageLimit_maxLife[p]) * w->dmg) / 100));
            if ((w->curHp <= 0)) {
                {
                (w->breaks++);
                (w->curHp = w->hp);
                if (((w->limit > 0) && (w->breaks >= w->max))) {
                    (release = true);
                }
                if ((broken == NULL)) {
                    (broken = w);
                }
                }
            }
            }
        }
        }
    }
    if (release) {
        StageLimit_applyLimits();
    }
    return broken;
}

void StageLimit__clinit(void) {
    StageLimit_armed = false;
    StageLimit_STAGE_END = 62849024;
    StageLimit_STAGE_CENTER = 31457280;
    StageLimit_baseMin = 0;
    StageLimit_baseMax = StageLimit_STAGE_END;
    StageLimit_prevWall = J2C_ARRLIT(bool, 2, false, false);
    StageLimit_all = J2CList_new();
    StageLimit_active = J2CList_new();
    StageLimit_stamp = Long_MIN_VALUE;
    StageLimit_prev = J2C_ARRLIT(int32_t, 2, (-1), (-1));
    StageLimit_maxLife = J2C_ARRLIT(int32_t, 2, 1, 1);
    StageLimit_KV = Pattern_compile("([a-z]+):\\s*(-?\\d+|left|right|both)");
}

