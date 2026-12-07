/* j2c v4: MenuStage_anon1 */
#include "j2c_all.h"

void MenuStage_anon1___init(MenuStage_anon1 *self) {
    if (!self) return;
}

MenuStage_anon1 *MenuStage_anon1_new(Context * j2c_cap_context) {
    MenuStage_anon1 *self = (MenuStage_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(MenuStage_anon1));
    if (!self) return NULL;
    self->__cls = MenuStage_anon1_CLSID;
    self->context = j2c_cap_context;
    MenuStage_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void MenuStage_anon1_run(MenuStage_anon1 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Carousel_show(Carousel_new(self->context));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                Log_ef(MenuStage_TAG, "Falha ao abrir o menu de cenário", t);
                MenuStage_complete((-1));
            }
        }
    }
}

