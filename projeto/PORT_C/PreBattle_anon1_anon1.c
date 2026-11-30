/* j2c v4: PreBattle_anon1_anon1 */
#include "j2c_all.h"

void PreBattle_anon1_anon1___init(PreBattle_anon1_anon1 *self) {
    if (!self) return;
}

PreBattle_anon1_anon1 *PreBattle_anon1_anon1_new(PreBattle_anon1 *j2c_outer) {
    PreBattle_anon1_anon1 *self = (PreBattle_anon1_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(PreBattle_anon1_anon1));
    if (!self) return NULL;
    self->__cls = PreBattle_anon1_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    PreBattle_anon1_anon1___init(self);
    return self;
}

/* parcial: 1 TODO */
void PreBattle_anon1_anon1_onChosen(PreBattle_anon1_anon1 *self, const char * f) {
    (J2C_TODO("campo desconhecido", "bgm") = f);
}

/* parcial: 1 TODO */
void PreBattle_anon1_anon1_onCancel(PreBattle_anon1_anon1 *self) {
    (J2C_TODO("campo desconhecido", "bgm") = NULL);
}

/* completo: 0 TODO */
void PreBattle_anon1_anon1_onClosed(PreBattle_anon1_anon1 *self) {
    Gate_end(self->j2c_outer->gate);
}

