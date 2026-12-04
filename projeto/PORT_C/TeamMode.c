/* j2c v4: TeamMode */
#include "j2c_all.h"

int32_t TeamMode_MAX;
int64_t TeamMode_KO_DELAY_MS;
int64_t TeamMode_TAP_COOLDOWN_MS;
int32_t TeamMode_size;
int32_t * * TeamMode_roster;
int32_t * TeamMode_count;
int32_t * * TeamMode_hp;
int32_t * * TeamMode_syn;
int32_t * TeamMode_cur;
bool * TeamMode_koWait;
int64_t * TeamMode_koAt;
int64_t TeamMode_lastTap;
<<<<<<< HEAD
=======
bool TeamMode_swapKeyPrev;
>>>>>>> deec5fe (commit)
bool TeamMode_cfgLoaded;
int32_t TeamMode_iconX;
int32_t TeamMode_iconY;
int32_t TeamMode_iconW;
int32_t TeamMode_iconH;
void TeamMode___init(TeamMode *self) {
    if (!self) return;
}

TeamMode *TeamMode_new(void) {
    TeamMode *self = (TeamMode *)J2C_OBJECT_CALLOC(1, sizeof(TeamMode));
    if (!self) return NULL;
    self->__cls = TeamMode_CLSID;
    TeamMode___init(self);
    return self;
}

/* completo: 0 TODO */
bool TeamMode_active(void) {
    return ((TeamMode_size > 1) && ((TCBManajer_iPlayMode == 2) || (TCBManajer_iPlayMode == 9)));
}

/* completo: 0 TODO */
void TeamMode_reset(void) {
    (TeamMode_size = 1);
    TeamMode_resetPicks();
}

/* completo: 0 TODO */
void TeamMode_resetPicks(void) {
    for (int32_t s = 0; (s < 2); (s++)) {
        {
        (TeamMode_count[s] = 0);
        (TeamMode_cur[s] = 0);
        (TeamMode_koWait[s] = false);
        for (int32_t i = 0; (i < TeamMode_MAX); (i++)) {
            {
            (TeamMode_roster[s][i] = (-1));
            (TeamMode_hp[s][i] = (-1));
            (TeamMode_syn[s][i] = (-1));
            }
        }
        }
    }
}

/* completo: 0 TODO */
void TeamMode_loadConfig(void) {
    if (TeamMode_cfgLoaded) {
        return;
    }
    (TeamMode_cfgLoaded = true);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((!File_exists(Utility_getFile("Config/Team.ini")))) {
                {
                ExtraModes_writeText("Config/Team.ini", J2C_concat("// Modo equipe: area de toque do icone de troca (coordenadas do jogo, tela 480x320)\n", "IconX=0\nIconY=0\nIconW=100\nIconH=80\n"));
                }
            }
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(ExtraModes_readLines("Config/Team.ini")); j2c_iNone++) {
                const char * raw = (const char *)J2CList_get(ExtraModes_readLines("Config/Team.ini"), j2c_iNone);
                {
                const char * l = Str_trim(raw);
                if ((ExtraModes_isComment(l) || (Str_indexOfC(l, '=') < 0))) {
                    continue;
                }
                const char * k = Str_trim(Str_sub2(l, 0, Str_indexOfC(l, '=')));
                const char * v = Str_trim(Str_sub(l, (Str_indexOfC(l, '=') + 1)));
                if (Str_eqIC(k, "IconX")) {
                    (TeamMode_iconX = ExtraModes_toInt(v, TeamMode_iconX));
                } else if (Str_eqIC(k, "IconY")) {
                    (TeamMode_iconY = ExtraModes_toInt(v, TeamMode_iconY));
                } else if (Str_eqIC(k, "IconW")) {
                    (TeamMode_iconW = ExtraModes_toInt(v, TeamMode_iconW));
                } else if (Str_eqIC(k, "IconH")) {
                    (TeamMode_iconH = ExtraModes_toInt(v, TeamMode_iconH));
                }
                }
            }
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

void TeamMode_showSizeMenu(void) {
    ExtraModes_loadConfig();
#ifdef __EMSCRIPTEN__
    /* sem thread/ASYNCIFY o laco de espera do jogo travaria a aba: escolhe "1 vs 1" (mesmo que tocar no primeiro botao) */
    (ExtraModes_cancelled = false);
    (TeamMode_size = 1);
    ExtraModes_done();
    return;
#endif
    (ExtraModes_pauseGame = true);
    (ExtraModes_cancelled = false);
    ExtraModes_ui((Runnable *)TeamMode_anon1_new());
}

/* completo: 0 TODO */
void TeamMode_buildSizeMenu(void) {
    Context * ctx = Utility_activ;
    (ExtraModes_backAction = NULL);
    J2CList * b = J2CList_new();
    for (int32_t n = 1; (n <= TeamMode_MAX); (n++)) {
        {
        int32_t nn = n;
        J2CList_add(b, (void *)(ExtraModes_button(ctx, J2C_concat(J2C_concat(Str_valueOfI((int32_t)(n)), " vs "), Str_valueOfI((int32_t)(n))), TeamMode_anon2_new(nn))));
        }
    }
    J2CList_add(b, (void *)(ExtraModes_button(ctx, ExtraModes_tr("Voltar", "Back"), TeamMode_anon3_new())));
    ExtraModes_setContent(ctx, ExtraModes_menuLayout(ctx, ExtraModes_tr("Modo de Equipe", "Team Mode"), b));
}

/* completo: 0 TODO */
void TeamMode_beginSelection(void) {
    TeamMode_resetPicks();
    if ((TeamMode_size > 1)) {
        TeamMode_toastPick(0);
    }
}

/* completo: 0 TODO */
bool TeamMode_pick(int32_t side, int32_t ch) {
    if ((TeamMode_size <= 1)) {
        return false;
    }
    if ((TeamMode_count[side] < TeamMode_size)) {
        (TeamMode_roster[side][(TeamMode_count[side]++)] = ch);
    }
    bool more = (TeamMode_count[side] < TeamMode_size);
    if (more) {
        TeamMode_toastPick(side);
    } else if ((side == 0)) {
        TeamMode_toastPick(1);
    }
    return more;
}

/* completo: 0 TODO */
int32_t TeamMode_leader(int32_t side) {
    return TeamMode_roster[side][0];
}

/* completo: 0 TODO */
void TeamMode_toastPick(int32_t side) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    int32_t n = J2C_minI((TeamMode_count[side] + 1), TeamMode_size);
    Utility_showToast__1(J2C_concat(J2C_concat(J2C_concat(J2C_concat(((side == 0) ? ExtraModes_tr("Sua equipe", "Your team") : "CPU"), ": "), Str_valueOfI((int32_t)(n))), "/"), Str_valueOfI((int32_t)(TeamMode_size))));
}

/* completo: 0 TODO */
J2CList * TeamMode_membersExcept(int32_t side, int32_t base) {
    J2CList * out = J2CList_new();
    if ((((!TeamMode_active()) || (side < 0)) || (side > 1))) {
        return out;
    }
    for (int32_t i = 0; (i < TeamMode_count[side]); (i++)) {
        {
        int32_t c = TeamMode_roster[side][i];
        if ((((c >= 0) && (c != base)) && (!J2CList_containsK(out, ((const void *)(J2C_box(c))), J2C_K_INT)))) {
            J2CList_add(out, J2C_box(c));
        }
        }
    }
    return out;
}

/* completo: 0 TODO */
void TeamMode_beforeLoad(void) {
    if ((!TeamMode_active())) {
        return;
    }
    for (int32_t s = 0; (s < 2); (s++)) {
        {
        (TeamMode_cur[s] = 0);
        (TeamMode_koWait[s] = false);
        for (int32_t i = 0; (i < TeamMode_MAX); (i++)) {
            {
            (TeamMode_hp[s][i] = (-1));
            (TeamMode_syn[s][i] = (-1));
            }
        }
        if ((TeamMode_roster[s][0] >= 0)) {
            (TCBManajer_PlayerType[s] = TeamMode_roster[s][0]);
        }
        }
    }
}

/* completo: 0 TODO */
bool TeamMode_allowRoundEnd(void) {
    return ((!TeamMode_active()) || ((!TeamMode_koWait[0]) && (!TeamMode_koWait[1])));
}

/* completo: 0 TODO */
int32_t TeamMode_nextAlive(int32_t s) {
    int32_t n = TeamMode_count[s];
    for (int32_t k = 1; (k < n); (k++)) {
        {
        int32_t i = ((TeamMode_cur[s] + k) % n);
        if ((TeamMode_hp[s][i] != 0)) {
            return i;
        }
        }
    }
    return (-1);
}

/* completo: 0 TODO */
bool TeamMode_switchTo(TCBManajer * tm, GlobalWork * gw, int32_t s, int32_t idx) {
    if ((((idx < 0) || (idx == TeamMode_cur[s])) || (idx >= TeamMode_count[s]))) {
        return false;
    }
    int32_t old = TeamMode_cur[s];
    int32_t oldHp = TeamMode_hp[s][old];
    int32_t oldSyn = TeamMode_syn[s][old];
    (TeamMode_hp[s][old] = ((TCBManajer_Life[s] <= 0) ? 0 : TCBManajer_Life[s]));
    (TeamMode_syn[s][old] = TCBManajer_Synchro[s]);
    if ((!TCBManajer_teamSwitch(tm, gw, s, TeamMode_roster[s][idx]))) {
        {
        (TeamMode_hp[s][old] = oldHp);
        (TeamMode_syn[s][old] = oldSyn);
        return false;
        }
    }
    (TeamMode_cur[s] = idx);
    TCBManajer_teamEnter(tm, gw, s, TeamMode_hp[s][idx], TeamMode_syn[s][idx]);
    return true;
}

/* completo: 0 TODO */
void TeamMode_tick(TCBManajer * tm, GlobalWork * gw) {
    if (((!TeamMode_active()) || (!TCBManajer_bGameStart))) {
        return;
    }
    int64_t now = J2C_millis();
    for (int32_t s = 0; (s < 2); (s++)) {
        {
        if ((TeamMode_count[s] < 2)) {
            continue;
        }
        if ((TCBManajer_Life[s] <= 0)) {
            {
            (TeamMode_hp[s][TeamMode_cur[s]] = 0);
            if ((TeamMode_nextAlive(s) < 0)) {
                {
                (TeamMode_koWait[s] = false);
                }
            } else if ((!TeamMode_koWait[s])) {
                {
                (TeamMode_koWait[s] = true);
                (TeamMode_koAt[s] = now);
                }
            } else if (((now - TeamMode_koAt[s]) >= TeamMode_KO_DELAY_MS)) {
                {
                (TeamMode_koWait[s] = false);
                TeamMode_switchTo(tm, gw, s, TeamMode_nextAlive(s));
                }
            }
            }
        } else {
            {
            (TeamMode_koWait[s] = false);
            (TeamMode_hp[s][TeamMode_cur[s]] = TCBManajer_Life[s]);
            (TeamMode_syn[s][TeamMode_cur[s]] = TCBManajer_Synchro[s]);
            }
        }
        }
    }
    TeamMode_pollIconTap(tm, gw, now);
}

/* completo: 0 TODO */
void TeamMode_pollIconTap(TCBManajer * tm, GlobalWork * gw, int64_t now) {
<<<<<<< HEAD
=======
    bool l1 = ((Utility_gamepad != NULL) && GamepadInput_held(Utility_gamepad, KeyEvent_KEYCODE_BUTTON_L1));
    bool padTap = (l1 && (!TeamMode_swapKeyPrev));
    (TeamMode_swapKeyPrev = l1);
>>>>>>> deec5fe (commit)
    int32_t s = TCBManajer_iPlayerNo;
    if (((((s < 0) || (s > 1)) || (TeamMode_count[s] < 2)) || TeamMode_koWait[s])) {
        return;
    }
    if (((now - TeamMode_lastTap) < TeamMode_TAP_COOLDOWN_MS)) {
        return;
    }
    TeamMode_loadConfig();
<<<<<<< HEAD
    bool hit = false;
=======
    bool hit = padTap;
>>>>>>> deec5fe (commit)
    for (int32_t t = 0; (t < J2C_ALEN(TCBManajer_TouchesStatus)); (t++)) {
        {
        if ((TCBManajer_TouchesStatus[t] != 1)) {
            continue;
        }
        int32_t x = TCBManajer_TouchesXPos[t];
        int32_t y = TCBManajer_TouchesYPos[t];
        if (((((x >= TeamMode_iconX) && (x < (TeamMode_iconX + TeamMode_iconW))) && (y >= TeamMode_iconY)) && (y < (TeamMode_iconY + TeamMode_iconH)))) {
            {
            (hit = true);
            break;
            }
        }
        }
    }
    if ((!hit)) {
        return;
    }
    (TeamMode_lastTap = now);
    if ((TCBManajer_AngryOn[s] || (TCBManajer_Synchro[s] >= TCBManajer_SynchroMax[s]))) {
        return;
    }
    int32_t next = TeamMode_nextAlive(s);
    if ((next >= 0)) {
        TeamMode_switchTo(tm, gw, s, next);
    }
}

void TeamMode__clinit(void) {
    TeamMode_MAX = 5;
    TeamMode_KO_DELAY_MS = 1200;
    TeamMode_TAP_COOLDOWN_MS = 350;
    TeamMode_size = 1;
    TeamMode_roster = J2C_NEWARR2(int32_t *, 2, TeamMode_MAX);
    TeamMode_count = J2C_NEWARR(int32_t, 2);
    TeamMode_hp = J2C_NEWARR2(int32_t *, 2, TeamMode_MAX);
    TeamMode_syn = J2C_NEWARR2(int32_t *, 2, TeamMode_MAX);
    TeamMode_cur = J2C_NEWARR(int32_t, 2);
    TeamMode_koWait = J2C_NEWARR(bool, 2);
    TeamMode_koAt = J2C_NEWARR(int64_t, 2);
    TeamMode_lastTap = 0;
    TeamMode_cfgLoaded = false;
    TeamMode_iconX = 0;
    TeamMode_iconY = 0;
    TeamMode_iconW = 100;
    TeamMode_iconH = 80;
}

