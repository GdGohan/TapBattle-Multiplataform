/* j2c v4: FormCache */
#include "j2c_all.h"

J2CMap * FormCache_map;
const char * * FormCache_curSub;
int32_t * FormCache_curCh;
bool FormCache_ready;
J2CList * FormCache_pend;
int32_t FormCache_pendPos;
void FormCache___init(FormCache *self) {
    if (!self) return;
}

FormCache *FormCache_new(void) {
    FormCache *self = (FormCache *)J2C_OBJECT_CALLOC(1, sizeof(FormCache));
    if (!self) return NULL;
    self->__cls = FormCache_CLSID;
    FormCache___init(self);
    return self;
}

/* completo: 0 TODO */
const char * FormCache_key(int32_t slot, int32_t ch, const char * sub) {
    return J2C_concat(J2C_concat(J2C_concat(J2C_concat(Str_valueOfI((int32_t)(slot)), "|"), Str_valueOfI((int32_t)(ch))), "|"), ((sub == NULL) ? "" : sub));
}

/* completo: 0 TODO */
bool FormCache_isReady(void) {
    return FormCache_ready;
}

/* completo: 0 TODO */
bool FormCache_has__0(int32_t slot, int32_t ch) {
    return FormCache_has__1(slot, ch, NULL);
}

/* completo: 0 TODO */
bool FormCache_has__1(int32_t slot, int32_t ch, const char * sub) {
    return J2CMap_has(FormCache_map, ((const void *)(FormCache_key(slot, ch, sub))));
}

/* completo: 0 TODO */
GameData * FormCache_get__0(int32_t slot, int32_t ch) {
    return FormCache_get__1(slot, ch, NULL);
}

/* completo: 0 TODO */
GameData * FormCache_get__1(int32_t slot, int32_t ch, const char * sub) {
    return ((GameData *)(J2CMap_get(FormCache_map, ((const void *)(FormCache_key(slot, ch, sub))))));
}

/* completo: 0 TODO */
const char * FormCache_m_curSub(int32_t slot) {
    return (((slot >= 0) && (slot < J2C_ALEN(FormCache_curSub))) ? FormCache_curSub[slot] : NULL);
}

/* completo: 0 TODO */
void FormCache_setCurSub(int32_t slot, const char * sub) {
    if (((slot >= 0) && (slot < J2C_ALEN(FormCache_curSub)))) {
        (FormCache_curSub[slot] = J2C_strkeep(sub));
    }
}

/* completo: 0 TODO */
int32_t FormCache_curChar(int32_t slot) {
    return ((FormCache_curCh[slot] > 0) ? (FormCache_curCh[slot] - 1) : TCBManajer_LoadData[slot]);
}

/* completo: 0 TODO */
void FormCache_setCurChar(int32_t slot, int32_t ch) {
    (FormCache_curCh[slot] = (ch + 1));
}

/* completo: 0 TODO */
void FormCache_swapCurSub(void) {
    const char * t = FormCache_curSub[3];
    (FormCache_curSub[3] = J2C_strkeep(FormCache_curSub[4]));
    (FormCache_curSub[4] = J2C_strkeep(t));
    int32_t c = FormCache_curCh[3];
    (FormCache_curCh[3] = FormCache_curCh[4]);
    (FormCache_curCh[4] = c);
}

/* completo: 0 TODO */
void FormCache_remember__0(int32_t slot, int32_t ch, GameData * gd) {
    FormCache_remember__1(slot, ch, FormCache_m_curSub(slot), gd);
}

/* completo: 0 TODO */
void FormCache_remember__1(int32_t slot, int32_t ch, const char * sub, GameData * gd) {
    if (((gd == NULL) || (ch < 0))) {
        return;
    }
    const char * k = FormCache_key(slot, ch, sub);
    if ((!J2CMap_has(FormCache_map, ((const void *)(k))))) {
        J2CMap_putK(FormCache_map, ((const void *)((void *)(J2C_strkeep(k)))), (void *)((void *)(gd)), J2C_K_STR);
    }
}

/* completo: 0 TODO */
void FormCache_clear(GlobalWork * gw) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2CMap_values(FormCache_map)); j2c_iNone++) {
        GameData * gd = (GameData *)J2CList_get(J2CMap_values(FormCache_map), j2c_iNone);
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                if ((gd != NULL)) {
                    GameData_Dispose(gd, gw);
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                    void * e = j2c_te1;
                    (void)e;
                    LogUtil_log(J2C_concat("FormCache.clear: ", J2C_ex_toString(e)));
                }
            }
        }
        }
    }
    J2CMap_clear(FormCache_map);
    (FormCache_curSub[3] = J2C_strkeep((FormCache_curSub[4] = NULL)));
    (FormCache_curCh[3] = (FormCache_curCh[4] = 0));
    (FormCache_ready = false);
}

/* completo: 0 TODO */
void FormCache_rebuild(GlobalWork * gw, TCBManajer * t, int32_t p1, int32_t p2) {
    FormCache_clear(gw);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            FormCache_load(gw, t, 3, p1);
            FormCache_load(gw, t, 4, p2);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                void * e = j2c_te1;
                (void)e;
                Utility_showToast__1(J2C_concat("FormCache: ", J2C_ex_toString(e)));
                LogUtil_log(J2C_concat("FormCache.rebuild: ", J2C_ex_toString(e)));
            }
        }
    }
    (FormCache_ready = true);
}

/* completo: 0 TODO */
void FormCache_beginRebuild(GlobalWork * gw, TCBManajer * t, int32_t p1, int32_t p2) {
    FormCache_clear(gw);
    J2CList_clear(FormCache_pend);
    (FormCache_pendPos = 0);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            FormCache_addPending(3, p1);
            FormCache_addPending(4, p2);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                void * e = j2c_te1;
                (void)e;
                Utility_showToast__1(J2C_concat("FormCache: ", J2C_ex_toString(e)));
                LogUtil_log(J2C_concat("FormCache.beginRebuild: ", J2C_ex_toString(e)));
            }
        }
    }
}

/* completo: 0 TODO */
void FormCache_addPending(int32_t slot, int32_t base) {
    if ((base < 0)) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(CharT_formNodesFor(base)); j2c_iNone++) {
        Form * form = (Form *)J2CList_get(CharT_formNodesFor(base), j2c_iNone);
        J2CList_add(FormCache_pend, (void *)(J2C_ARRLIT(void *, 2, J2C_box(slot), form)));
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(TeamMode_membersExcept((slot - 3), base)); j2c_iNone++) {
        void * c = (void *)J2CList_get(TeamMode_membersExcept((slot - 3), base), j2c_iNone);
        {
        J2CList_add(FormCache_pend, (void *)(J2C_ARRLIT(void *, 2, J2C_box(slot), Form_new(J2C_unbox_i(c), NULL))));
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(CharT_formNodesFor(J2C_unbox_i(c))); j2c_iNone++) {
            Form * form = (Form *)J2CList_get(CharT_formNodesFor(J2C_unbox_i(c)), j2c_iNone);
            J2CList_add(FormCache_pend, (void *)(J2C_ARRLIT(void *, 2, J2C_box(slot), form)));
        }
        }
    }
}

/* completo: 0 TODO */
bool FormCache_stepRebuild(GlobalWork * gw, TCBManajer * t) {
    if ((FormCache_pendPos < J2CList_size(FormCache_pend))) {
        {
        void * * it = ((void * *)(J2CList_get(FormCache_pend, (FormCache_pendPos++))));
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                FormCache_loadOne(gw, t, J2C_unbox_i(((void *)(it[0]))), ((Form *)(it[1])));
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                    void * e = j2c_te1;
                    (void)e;
                    Utility_showToast__1(J2C_concat("FormCache: ", J2C_ex_toString(e)));
                    LogUtil_log(J2C_concat("FormCache.stepRebuild: ", J2C_ex_toString(e)));
                }
            }
        }
        }
    }
    if ((FormCache_pendPos >= J2CList_size(FormCache_pend))) {
        {
        J2CList_clear(FormCache_pend);
        (FormCache_pendPos = 0);
        (FormCache_ready = true);
        return true;
        }
    }
    return false;
}

/* completo: 0 TODO */
void FormCache_loadOne(GlobalWork * gw, TCBManajer * t, int32_t slot, Form * form) {
    const char * k = FormCache_key(slot, form->ch, form->sub);
    if (J2CMap_has(FormCache_map, ((const void *)(k)))) {
        return;
    }
    GameData * gd = TCBManajer_initGameData__1(t, gw, form->ch, form->sub, slot);
    if (((gd != NULL) && (GameData_getData(gd, 0) != NULL))) {
        J2CMap_putK(FormCache_map, ((const void *)((void *)(J2C_strkeep(k)))), (void *)((void *)(gd)), J2C_K_STR);
    } else {
        LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat("FormCache: falhou ao carregar forma ", ((const char *)(form))), " (slot "), Str_valueOfI((int32_t)(slot))), ")"));
    }
}

/* completo: 0 TODO */
void FormCache_load(GlobalWork * gw, TCBManajer * t, int32_t slot, int32_t base) {
    if ((base < 0)) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(CharT_formNodesFor(base)); j2c_iNone++) {
        Form * form = (Form *)J2CList_get(CharT_formNodesFor(base), j2c_iNone);
        {
        const char * k = FormCache_key(slot, form->ch, form->sub);
        if (J2CMap_has(FormCache_map, ((const void *)(k)))) {
            continue;
        }
        GameData * gd = TCBManajer_initGameData__1(t, gw, form->ch, form->sub, slot);
        if (((gd != NULL) && (GameData_getData(gd, 0) != NULL))) {
            J2CMap_putK(FormCache_map, ((const void *)((void *)(J2C_strkeep(k)))), (void *)((void *)(gd)), J2C_K_STR);
        } else {
            LogUtil_log(J2C_concat(J2C_concat(J2C_concat(J2C_concat("FormCache: falhou ao carregar forma ", ((const char *)(form))), " (slot "), Str_valueOfI((int32_t)(slot))), ")"));
        }
        }
    }
}

/* completo: 0 TODO */
J2CList * FormCache_closure(int32_t base, J2CList * edges) {
    J2CList * out = J2CList_new();
    J2CList * q = J2CList_new();
    J2CList * seen = J2CList_new();
    J2CList_addUniqueK(seen, J2C_box(base), J2C_K_INT);
    J2CList_add(q, J2C_box(base));
    while ((!(J2CList_size(q) == 0))) {
        {
        int32_t a = J2CList_pollFirst(q);
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(edges); j2c_iNone++) {
            int32_t * e = (int32_t *)J2CList_get(edges, j2c_iNone);
            {
            if (((e[0] == a) && J2CList_addUniqueK(seen, J2C_box(e[1]), J2C_K_INT))) {
                {
                J2CList_addUniqueK(out, J2C_box(e[1]), J2C_K_INT);
                J2CList_add(q, J2C_box(e[1]));
                }
            }
            }
        }
        }
    }
    return out;
}

void FormCache__clinit(void) {
    FormCache_map = J2CMap_new();
    FormCache_curSub = J2C_NEWARR(const char *, 5);
    FormCache_curCh = J2C_NEWARR(int32_t, 5);
    FormCache_pend = J2CList_new();
}

