/* j2c v4: slot_anon1 */
#include "j2c_all.h"

void slot_anon1___init(slot_anon1 *self) {
    if (!self) return;
}

slot_anon1 *slot_anon1_new(int32_t j2c_cap_charId, Context * j2c_cap_context, J2CList * j2c_cap_labels, J2CList * j2c_cap_prefixes, TCBManajer * j2c_cap_tcbm) {
    slot_anon1 *self = (slot_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(slot_anon1));
    if (!self) return NULL;
    self->__cls = slot_anon1_CLSID;
    self->charId = j2c_cap_charId;
    self->context = j2c_cap_context;
    self->labels = j2c_cap_labels;
    self->prefixes = j2c_cap_prefixes;
    self->tcbm = j2c_cap_tcbm;
    slot_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void slot_anon1_run(slot_anon1 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            MenuKit_playSound(self->context, "select_slot.ogg");
            bool shown = ListPicker_show(self->context, MenuKit_tr("Choose slot", "Escolha o slot"), self->labels, slot_anon1_anon1_new(self));
            if ((!shown)) {
                slot_complete();
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                Log_ef(slot_TAG, "Falha ao abrir o menu de slot", t);
                slot_complete();
            }
        }
    }
}

