/* j2c v4: slot */
#include "j2c_all.h"

const char * slot_TAG;
bool slot_mshow3;
Gate * slot_gate;
void slot___init(slot *self) {
    if (!self) return;
}

slot *slot_new(void) {
    slot *self = (slot *)J2C_OBJECT_CALLOC(1, sizeof(slot));
    if (!self) return NULL;
    self->__cls = slot_CLSID;
    slot___init(self);
    return self;
}

/* completo: 0 TODO */
void slot_await(void) {
    Gate_await(slot_gate);
}

/* completo: 0 TODO */
bool slot_busy(void) {
    return Gate_isBusy(slot_gate);
}

/* completo: 0 TODO */
void slot_slot(Context * context) {
    (slot_mshow3 = true);
    Gate_begin(slot_gate);
    TCBManajer * tcbm = GlobalWork_getTCBM(Utility_GetGlobalWork());
    int32_t charId = TCBManajer_LoadData[3];
    J2CList * prefixes = J2CList_new();
    J2CList * labels = J2CList_new();
    const char * achar = "ACHAR:";
    const char * echar = "ECHAR:";
    File * dac = AndroidData_getFile(context, "Config/ExtraSlot.dac");
    if (File_isFile(dac)) {
        {
        BufferedReader * volatile br = NULL;
        {
            J2CExFrame j2c_tf1;
            volatile int j2c_tr1 = 0;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
            if (setjmp(j2c_tf1.jb) == 0) {
                (br = BufferedReader_newFileReader(FileReader_new(dac)));
                const char * volatile line = NULL;
                while (((line = BufferedReader_readLine(br)) != NULL)) {
                    {
                    (line = Str_trim(line));
                    int32_t e = Str_indexOf(line, echar);
                    if (((!Str_startsWith(line, achar)) || (e < 0))) {
                        continue;
                    }
                    {
                        J2CExFrame j2c_tf2;
                        static const int32_t j2c_tc2[] = { J2C_EX_NumberFormatException };
                        J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                        if (setjmp(j2c_tf2.jb) == 0) {
                            int32_t owner = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_sub2(line, Str_len(achar), e))), (int32_t)(10))));
                            if ((owner != charId)) {
                                J2C_ex_pop(&j2c_tf2);
                                continue;
                            }
                            J2C_ex_pop(&j2c_tf2);
                        } else {
                            void *j2c_te2 = j2c_tf2.exc;
                            if (J2C_ex_is(j2c_te2, J2C_EX_NumberFormatException)) {
                                void * ex = j2c_te2;
                                (void)ex;
                                Log_w(slot_TAG, J2C_concat("ExtraSlot.dac: personagem inválido na linha: ", line));
                                continue;
                            }
                        }
                    }
                    const char * entry = Str_trim(Str_sub(line, (e + Str_len(echar))));
                    int32_t eq = Str_indexOfC(entry, '=');
                    const char * prefix = ((eq >= 0) ? Str_sub2(entry, 0, eq) : entry);
                    const char * label = ((eq >= 0) ? Str_trim(Str_sub(entry, (eq + 1))) : entry);
                    if ((Str_len(prefix) == 0)) {
                        continue;
                    }
                    J2CList_add(prefixes, (void *)(J2C_strkeep(prefix)));
                    J2CList_add(labels, (void *)(J2C_strkeep(((Str_len(label) == 0) ? prefix : label))));
                    }
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * ex = j2c_te1;
                    (void)ex;
                    Log_wf(slot_TAG, "Falha lendo ExtraSlot.dac", ex);
                } else {
                    if ((br != NULL)) {
                        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                        BufferedReader_close(br);
                    }
                    j2c_tr1 = 1;
                    J2C_throw(j2c_te1);
                }
            }
            if (!j2c_tr1) {
                if ((br != NULL)) {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    BufferedReader_close(br);
                }
            }
        }
        }
    }
    if ((J2CList_size(prefixes) == 0)) {
        {
        slot_complete();
        return;
        }
    }
    MenuKit_runOnUi(slot_anon1_new(charId, context, labels, prefixes, tcbm));
}

/* completo: 0 TODO */
void slot_complete(void) {
    (slot_mshow3 = false);
    Gate_end(slot_gate);
}

void slot__clinit(void) {
    slot_TAG = "slot";
    slot_mshow3 = true;
    slot_gate = Gate_new();
}

