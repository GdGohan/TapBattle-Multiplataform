/* j2c v4: Picker_anon5 */
#include "j2c_all.h"

void Picker_anon5___init(Picker_anon5 *self) {
    if (!self) return;
}

Picker_anon5 *Picker_anon5_new(Picker *j2c_outer, TextView * j2c_cap_chip) {
    Picker_anon5 *self = (Picker_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(Picker_anon5));
    if (!self) return NULL;
    self->__cls = Picker_anon5_CLSID;
    self->j2c_outer = j2c_outer;
    self->chip = j2c_cap_chip;
    Picker_anon5___init(self);
    return self;
}

/* smoothScrollTo do HorizontalScrollView */
/* smoothScrollTo do HorizontalScrollView */
/* smoothScrollTo do HorizontalScrollView */
void Picker_anon5_run(Picker_anon5 *self) {
    int32_t target = (View_getLeft(self->chip) - ((View_getWidth(self->j2c_outer->scroller, NULL) - View_getWidth(self->chip, NULL)) / 2));
    ScrollView_smoothScrollTo((View *)self->j2c_outer->scroller, (target > 0) ? target : 0, 0);
}

