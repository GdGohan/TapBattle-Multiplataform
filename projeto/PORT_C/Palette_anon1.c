/* j2c v4: Palette_anon1 */
#include "j2c_all.h"

void Palette_anon1___init(Palette_anon1 *self) {
    if (!self) return;
}

Palette_anon1 *Palette_anon1_new(Context * j2c_cap_context, int32_t * j2c_cap_i, J2CList * j2c_cap_labels, const char * j2c_cap_title, J2CList * j2c_cap_values) {
    Palette_anon1 *self = (Palette_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Palette_anon1));
    if (!self) return NULL;
    self->__cls = Palette_anon1_CLSID;
    self->context = j2c_cap_context;
    self->i = j2c_cap_i;
    self->labels = j2c_cap_labels;
    self->title = J2C_strkeep(j2c_cap_title);
    self->values = j2c_cap_values;
    Palette_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void Palette_anon1_run(Palette_anon1 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            MenuKit_playSound(self->context, "select_color.ogg");
            bool shown = ListPicker_show(self->context, self->title, self->labels, Palette_anon1_anon1_new(self));
            if ((!shown)) {
                Palette_complete(self->i, "");
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                Log_ef(Palette_TAG, "Falha ao abrir o menu de paleta", t);
                Palette_complete(self->i, "");
            }
        }
    }
}

