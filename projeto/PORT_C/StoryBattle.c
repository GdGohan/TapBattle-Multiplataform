/* j2c v4: StoryBattle */
#include "j2c_all.h"

bool StoryBattle_armed;
int32_t StoryBattle_TIME;
int32_t StoryBattle_LIFE;
int32_t StoryBattle_HIT;
int32_t StoryBattle_GE;
int32_t StoryBattle_LE;
int32_t StoryBattle_GT;
int32_t StoryBattle_LT;
J2CList * StoryBattle_trigs;
Pattern * StoryBattle_COND;
int32_t * StoryBattle_startLife;
int32_t * StoryBattle_hits;
int32_t * StoryBattle_lastCombo;
int32_t StoryBattle_timerStart;
void StoryBattle___init(StoryBattle *self) {
    if (!self) return;
}

StoryBattle *StoryBattle_new(void) {
    StoryBattle *self = (StoryBattle *)J2C_OBJECT_CALLOC(1, sizeof(StoryBattle));
    if (!self) return NULL;
    self->__cls = StoryBattle_CLSID;
    StoryBattle___init(self);
    return self;
}

/* completo: 0 TODO */
Trig * StoryBattle_parse(const char * raw) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * * p = Str_splitMax(raw, "\\|", 2);
            if ((J2C_ALEN(p) < 2)) {
                Trig * j2c_return_2 = NULL;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            Matcher * m = Pattern_matcher(StoryBattle_COND, Str_replaceAll(Str_toLower(Str_trim(p[0])), "\\s+", ""));
            if ((!Matcher_matches(m))) {
                Trig * j2c_return_3 = NULL;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
            }
            Trig * t = Trig_new();
            const char * kind = Matcher_group(m, 1);
            (t->type = (Str_eq(kind, "time") ? StoryBattle_TIME : (Str_eq(kind, "life") ? StoryBattle_LIFE : StoryBattle_HIT)));
            const char * who = Matcher_group(m, 2);
            (t->cpu = ((who != NULL) ? Str_eq(who, "cpu") : (t->type == StoryBattle_LIFE)));
            const char * op = Matcher_group(m, 3);
            if ((op == NULL)) {
                (t->op = ((t->type == StoryBattle_LIFE) ? StoryBattle_LE : StoryBattle_GE));
            } else {
                (t->op = (Str_eq(op, ">=") ? StoryBattle_GE : (Str_eq(op, "<=") ? StoryBattle_LE : (Str_eq(op, ">") ? StoryBattle_GT : StoryBattle_LT))));
            }
            (t->value = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 4)), (int32_t)(10)))));
            const char * fr = Str_replaceAll(Str_trim(p[1]), "\\s+", "");
            int32_t dash = Str_indexOfC(fr, '-');
            if ((dash > 0)) {
                {
                (t->start = ((int32_t)(J2C_parseIntRadix((const char *)(Str_sub2(fr, 0, dash)), (int32_t)(10)))));
                (t->count = J2C_maxI(1, ((((int32_t)(J2C_parseIntRadix((const char *)(Str_sub(fr, (dash + 1))), (int32_t)(10)))) - t->start) + 1)));
                }
            } else {
                {
                (t->start = ((int32_t)(J2C_parseIntRadix((const char *)(fr), (int32_t)(10)))));
                (t->count = 1);
                }
            }
            Trig * j2c_return_4 = t;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
bool StoryBattle_cmp(int32_t a, int32_t op, int32_t b) {
    switch (op) {
    case 0:
        return (a >= b);
    case 1:
        return (a <= b);
    case 2:
        return (a > b);
    default:
        return (a < b);
    }
}

/* completo: 0 TODO */
void StoryBattle_arm(void) {
    J2CList_clear(StoryBattle_trigs);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(StoryMode_collectTriggers()); j2c_iNone++) {
        const char * raw = (const char *)J2CList_get(StoryMode_collectTriggers(), j2c_iNone);
        {
        Trig * t = StoryBattle_parse(raw);
        if ((t != NULL)) {
            J2CList_add(StoryBattle_trigs, (void *)(t));
        }
        }
    }
    (StoryBattle_hits[0] = (StoryBattle_hits[1] = 0));
    (StoryBattle_armed = (!(J2CList_size(StoryBattle_trigs) == 0)));
}

/* completo: 0 TODO */
void StoryBattle_disarm(void) {
    (StoryBattle_armed = false);
    J2CList_clear(StoryBattle_trigs);
}

/* completo: 0 TODO */
void StoryBattle_roundStart(int32_t * life, int32_t * combo, int32_t timer) {
    for (int32_t i = 0; (i < 2); (i++)) {
        {
        (StoryBattle_startLife[i] = J2C_maxI(1, life[i]));
        (StoryBattle_lastCombo[i] = combo[i]);
        }
    }
    (StoryBattle_timerStart = timer);
}

/* completo: 0 TODO */
bool StoryBattle_tick(int32_t * life, int32_t * combo, int32_t timer, int32_t playerNo) {
    if (((((!StoryBattle_armed) || (life[0] <= 0)) || (life[1] <= 0)) || (timer <= 0))) {
        return false;
    }
    for (int32_t i = 0; (i < 2); (i++)) {
        {
        if ((combo[i] > StoryBattle_lastCombo[i])) {
            (StoryBattle_hits[i] += (combo[i] - StoryBattle_lastCombo[i]));
        }
        (StoryBattle_lastCombo[i] = combo[i]);
        }
    }
    int32_t pl = (playerNo & 1);
    int32_t cp = (1 - pl);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(StoryBattle_trigs); j2c_iNone++) {
        Trig * t = (Trig *)J2CList_get(StoryBattle_trigs, j2c_iNone);
        {
        if (t->fired) {
            continue;
        }
        int32_t who = (t->cpu ? cp : pl);
        bool ok;
        if ((t->type == StoryBattle_TIME)) {
            (ok = StoryBattle_cmp((StoryBattle_timerStart - timer), t->op, t->value));
        } else if ((t->type == StoryBattle_LIFE)) {
            (ok = StoryBattle_cmp(((life[who] * 100) / StoryBattle_startLife[who]), t->op, t->value));
        } else {
            (ok = StoryBattle_cmp(StoryBattle_hits[who], t->op, t->value));
        }
        if (ok) {
            {
            (t->fired = true);
            if (StoryMode_showBattleDialog(t->start, t->count)) {
                return true;
            }
            }
        }
        }
    }
    return false;
}

void StoryBattle__clinit(void) {
    StoryBattle_armed = false;
    StoryBattle_TIME = 0;
    StoryBattle_LIFE = 1;
    StoryBattle_HIT = 2;
    StoryBattle_GE = 0;
    StoryBattle_LE = 1;
    StoryBattle_GT = 2;
    StoryBattle_LT = 3;
    StoryBattle_trigs = J2CList_new();
    StoryBattle_COND = Pattern_compile("^(time|life|hit)(?::(player|cpu))?(<=|>=|<|>)?:?(\\d+)$");
    StoryBattle_startLife = J2C_ARRLIT(int32_t, 2, 1, 1);
    StoryBattle_hits = J2C_ARRLIT(int32_t, 2, 0, 0);
    StoryBattle_lastCombo = J2C_ARRLIT(int32_t, 2, 0, 0);
    StoryBattle_timerStart = 60;
}

