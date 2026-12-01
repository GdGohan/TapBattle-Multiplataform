/* j2c v4: BackDestruction */
#include "j2c_all.h"

Context * BackDestruction_context;
int32_t BackDestruction_iBackNoD;
int32_t BackDestruction_iBackNoD2;
int32_t BackDestruction_it;
J2CList * BackDestruction_rules;
int64_t BackDestruction_rulesStamp;
void BackDestruction___init(BackDestruction *self) {
    if (!self) return;
}

BackDestruction *BackDestruction_new(void) {
    BackDestruction *self = (BackDestruction *)J2C_OBJECT_CALLOC(1, sizeof(BackDestruction));
    if (!self) return NULL;
    self->__cls = BackDestruction_CLSID;
    BackDestruction___init(self);
    return self;
}

/* parcial: 1 TODO */
void BackDestruction_onCreate(BackDestruction *self, Bundle * savedInstanceState) {
    J2C_TODO("super sem base traduzida");
}

/* completo: 0 TODO */
void BackDestruction_refreshRules(Context * ctx) {
    File * f = AndroidData_getFile(ctx, "Config/BackDestruction.dac");
    int64_t m = (File_isFile(f) ? File_lastModified(f) : (-1LL));
    if ((m == BackDestruction_rulesStamp)) {
        return;
    }
    (BackDestruction_rulesStamp = m);
    J2CList_clear(BackDestruction_rules);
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
                if ((!((Str_startsWith(line, "NEWBACK:") && Str_contains(line, "SE:")) && Str_contains(line, "ABACK:")))) {
                    continue;
                }
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_RuntimeException };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        int32_t newBack = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "NEWBACK:")[1], "ABACK:")[0]), "\\s+", "")), (int32_t)(10))));
                        int32_t back = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(Str_split(line, "ABACK:")[1], "SE:")[0]), "\\s+", "")), (int32_t)(10))));
                        int32_t se = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(Str_split(line, "SE:")[1]), "\\s+", "")), (int32_t)(10))));
                        J2CList_add(BackDestruction_rules, (void *)(Rule_new(se, back, newBack)));
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        if (J2C_ex_is(j2c_te2, J2C_EX_RuntimeException)) {
                            void * e = j2c_te2;
                            (void)e;
                            Log_w("BackDestruction", J2C_concat("linha inválida ignorada: ", line));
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
void BackDestruction_Back(int32_t i, Context * context, int32_t i2) {
    (BackDestruction_iBackNoD = (-1));
    (BackDestruction_it = 1);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BackDestruction_refreshRules(context);
            for (int32_t k = 0; (k < J2CList_size(BackDestruction_rules)); (k++)) {
                {
                Rule * r = ((Rule *)(J2CList_get(BackDestruction_rules, k)));
                if (((r->se == i) && (r->back == i2))) {
                    {
                    (BackDestruction_iBackNoD = r->newBack);
                    break;
                    }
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
    (BackDestruction_it = 0);
}

void BackDestruction__clinit(void) {
    BackDestruction_iBackNoD = (-1);
    BackDestruction_iBackNoD2 = TCBManajer_iBackNo2;
    BackDestruction_it = 1;
    BackDestruction_rules = J2CList_new();
    BackDestruction_rulesStamp = INT64_MIN;
}

