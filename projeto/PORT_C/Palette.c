/* j2c v4: Palette */
#include "j2c_all.h"

const char * Palette_TAG;
bool Palette_mshow3;
AtomicReferenceArray * Palette_slot;
bool Palette_z2;
bool Palette_first;
Gate * Palette_gate;
void Palette___init(Palette *self) {
    if (!self) return;
}

Palette *Palette_new(void) {
    Palette *self = (Palette *)J2C_OBJECT_CALLOC(1, sizeof(Palette));
    if (!self) return NULL;
    self->__cls = Palette_CLSID;
    Palette___init(self);
    return self;
}

/* completo: 0 TODO */
void Palette_await(void) {
    Gate_await(Palette_gate);
}

/* completo: 0 TODO */
void Palette_load(Context * context, const char * prefix, int32_t * i, int32_t i2) {
    (Palette_mshow3 = true);
    Gate_begin(Palette_gate);
    const char * tag = J2C_concat(J2C_concat(Str_toUpper(prefix), Utility_InttoString(2, i2)), ":");
    bool isChar = Str_eq(prefix, "Char");
    J2CList * values = J2CList_new();
    J2CList * labels = J2CList_new();
    File * dac = AndroidData_getFile(context, "Config/AltPalette.dac");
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
                    if ((!Str_startsWith(line, tag))) {
                        continue;
                    }
                    const char * raw = Str_trim(Str_sub(line, Str_len(tag)));
                    const char * value = Str_replaceAll(raw, "\\s+", "");
                    if ((Str_len(value) == 0)) {
                        continue;
                    }
                    if (((!Palette_z2) && isChar)) {
                        {
                        (TCBManajer_charPalette = J2C_strkeep(value));
                        (Palette_z2 = true);
                        (Palette_first = true);
                        }
                    }
                    int32_t eq = Str_indexOfC(raw, '=');
                    const char * label = ((eq >= 0) ? Str_trim(Str_sub(raw, (eq + 1))) : raw);
                    J2CList_add(values, (void *)(J2C_strkeep(value)));
                    J2CList_add(labels, (void *)(J2C_strkeep(((Str_len(label) == 0) ? value : label))));
                    }
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    Log_wf(Palette_TAG, "Falha lendo AltPalette.dac", e);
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
    if ((J2CList_size(values) == 0)) {
        {
        Palette_complete(i, "");
        return;
        }
    }
    const char * title = (Str_eq(prefix, "Char") ? MenuKit_tr("Choose palette", "Escolha a paleta") : (Str_eq(prefix, "Back") ? MenuKit_tr("Choose stage palette", "Escolha a paleta do cenário") : MenuKit_tr("Choose palette", "Escolha a paleta")));
    MenuKit_runOnUi(Palette_anon1_new(context, i, labels, title, values));
}

/* completo: 0 TODO */
void Palette_complete(int32_t * slots, const char * result) {
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(slots); j2c_iNone++) {
        int32_t s = slots[j2c_iNone];
        AtomicReferenceArray_set(Palette_slot, s, result);
    }
    (Palette_mshow3 = false);
    Gate_end(Palette_gate);
}

void Palette__clinit(void) {
    Palette_TAG = "Palette";
    Palette_mshow3 = true;
    Palette_slot = (AtomicReferenceArray *)calloc(1, sizeof(AtomicReferenceArray)); if (Palette_slot) AtomicReferenceArray_init(Palette_slot, 31);
    Palette_z2 = false;
    Palette_first = false;
    Palette_gate = Gate_new();
}

