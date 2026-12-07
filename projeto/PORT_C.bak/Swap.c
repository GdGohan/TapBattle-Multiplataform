/* j2c v4: Swap */
#include "j2c_all.h"

bool Swap_z;
bool Swap_check;
J2CList * Swap_swapRules;
int64_t Swap_swapStamp;
void Swap___init(Swap *self) {
    if (!self) return;
}

Swap *Swap_new(void) {
    Swap *self = (Swap *)J2C_OBJECT_CALLOC(1, sizeof(Swap));
    if (!self) return NULL;
    self->__cls = Swap_CLSID;
    Swap___init(self);
    return self;
}

/* parcial: 1 TODO */
void Swap_onCreate(Swap *self, Bundle * savedInstanceState) {
    J2C_TODO("super sem base traduzida");
}

/* completo: 0 TODO */
void Swap_refreshRules(Context * ctx) {
    File * f = AndroidData_getFile(ctx, "Config/SwapChar.dac");
    int64_t m = (File_isFile(f) ? File_lastModified(f) : (-1LL));
    if ((m == Swap_swapStamp)) {
        return;
    }
    (Swap_swapStamp = m);
    J2CList_clear(Swap_swapRules);
    if ((m == (-1LL))) {
        return;
    }
    BufferedReader * volatile reader = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (reader = BufferedReader_newFileReader(FileReader_new(f)));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if ((!Str_startsWith(line, "PCHAR:"))) {
                    continue;
                }
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_RuntimeException };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        int32_t pchar = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "PCHAR:")[1], "SE:")[0]), "\\s+", "")), (int32_t)(10))));
                        int32_t se = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(line, "SE:")[1]), "\\s+", "")), (int32_t)(10))));
                        J2CList_add(Swap_swapRules, (void *)(J2C_ARRLIT(int32_t, 2, pchar, se)));
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        if (J2C_ex_is(j2c_te2, J2C_EX_RuntimeException)) {
                            void * e = j2c_te2;
                            (void)e;
                        }
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            } else {
                if ((reader != NULL)) {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    BufferedReader_close(reader);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((reader != NULL)) {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                BufferedReader_close(reader);
            }
        }
    }
}

/* completo: 0 TODO */
bool Swap_hasRule(int32_t i, int32_t i2, Context * ctx) {
    Swap_refreshRules(ctx);
    for (int32_t k = 0; (k < J2CList_size(Swap_swapRules)); (k++)) {
        {
        int32_t * r = ((int32_t *)(J2CList_get(Swap_swapRules, k)));
        if (((r[0] == i2) && (r[1] == i))) {
            return true;
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
bool Swap_CpuPlayer(int32_t i, int32_t i2, Context * context) {
    (Swap_check = false);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            bool volatile match = false;
            Swap_refreshRules(context);
            for (int32_t k = 0; (k < J2CList_size(Swap_swapRules)); (k++)) {
                {
                int32_t * r = ((int32_t *)(J2CList_get(Swap_swapRules, k)));
                if ((((r[0] == i2) && (r[1] == i)) && (TCBManajer_LoadData[3] == r[0]))) {
                    {
                    (match = true);
                    break;
                    }
                }
                }
            }
            if (match) {
                (Swap_check = TCBManajer_SwapSlots(GlobalWork_getTCBM(Utility_GetGlobalWork()), Utility_GetGlobalWork()));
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
    return Swap_check;
}

/* completo: 0 TODO */
void Swap_initS(void) {
    (Swap_check = false);
    int32_t l = TCBManajer_Life[0];
    (TCBManajer_Life[0] = TCBManajer_Life[1]);
    (TCBManajer_Life[1] = l);
    (l = TCBManajer_OldLife[0]);
    (TCBManajer_OldLife[0] = TCBManajer_OldLife[1]);
    (TCBManajer_OldLife[1] = l);
    (l = TCBManajer_OldLifeWait[0]);
    (TCBManajer_OldLifeWait[0] = TCBManajer_OldLifeWait[1]);
    (TCBManajer_OldLifeWait[1] = l);
    bool z = TCBManajer_OldLifeSet[0];
    (TCBManajer_OldLifeSet[0] = TCBManajer_OldLifeSet[1]);
    (TCBManajer_OldLifeSet[1] = z);
    (l = TCBManajer_Synchro[0]);
    (TCBManajer_Synchro[0] = TCBManajer_Synchro[1]);
    (TCBManajer_Synchro[1] = l);
    (l = TCBManajer_SynchroMax[0]);
    (TCBManajer_SynchroMax[0] = TCBManajer_SynchroMax[1]);
    (TCBManajer_SynchroMax[1] = l);
}

/* completo: 0 TODO */
int32_t Swap_getMaxPChar(Context * context) {
    int32_t volatile max = 0;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * filePath = File_getAbsolutePath(AndroidData_getFile(context, "Config/SwapChar.dac"));
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(filePath));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, "PCHAR:")) {
                    {
                    (max++);
                    }
                }
                }
            }
            BufferedReader_close(reader);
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
    return max;
}

/* completo: 0 TODO */
GameData * * Swap_Init(GlobalWork * var1, int32_t var2) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            GameData * * volatile t = J2C_NEWARR(GameData *, (Swap_getMaxPChar(Utility_activ) + 1));
            for (int32_t i = 0; (i < J2C_ALEN(t)); (i++)) {
                {
                (t[i] = GameData_new());
                const char * filePath = File_getAbsolutePath(AndroidData_getFile(Utility_activ, "Config/SwapChar.dac"));
                BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(filePath));
                const char * volatile line = NULL;
                int32_t volatile i2 = 0;
                if ((i < (J2C_ALEN(t) - 1))) {
                    {
                    while (((line = BufferedReader_readLine(reader)) != NULL)) {
                        {
                        if ((i2 >= i)) {
                            {
                            (i2 = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "PCHAR:")[1], "SE:")[0]), "\\s+", "")), (int32_t)(10)))));
                            break;
                            }
                        }
                        (i2++);
                        }
                    }
                    }
                } else {
                    {
                    (i2 = var2);
                    }
                }
                TCBManajer * tcbm = GlobalWork_getTCBM(var1);
                const char * volatile var5 = j2c_virt_GetResName2_3((void *)(tcbm), var1, 6, i2);
                if (((!Str_isEmpty(TCBManajer_slotpath)) || (!Str_isEmpty(TCBManajer_slotprefix)))) {
                    {
                    bool slotCheck = TCBManajer_CheckSlot(tcbm, var1, var5);
                    if ((!slotCheck)) {
                        (var5 = Str_replace(Str_replace(var5, TCBManajer_slotpath, ""), TCBManajer_slotprefix, ""));
                    }
                    }
                }
                (t[i]->id = i2);
                j2c_virt_Init_4_GlobalWork_String_int_int((void *)(t[i]), var1, var5, 2, 0);
                }
            }
            GameData * * j2c_return_2 = t;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Utility_showToast__1(J2C_concat("Init: ", J2C_ex_toString(e)));
                LogUtil_log(J2C_concat("Init: ", J2C_ex_toString(e)));
                return NULL;
            }
        }
    }
}

void Swap__clinit(void) {
    Swap_swapRules = J2CList_new();
    Swap_swapStamp = INT64_MIN;
}

