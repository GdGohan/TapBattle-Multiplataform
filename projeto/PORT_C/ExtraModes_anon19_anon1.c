/* j2c v4: ExtraModes_anon19_anon1 */
#include "j2c_all.h"

void ExtraModes_anon19_anon1___init(ExtraModes_anon19_anon1 *self) {
    if (!self) return;
}

ExtraModes_anon19_anon1 *ExtraModes_anon19_anon1_new(ExtraModes_anon19 *j2c_outer, TextView * j2c_cap_b) {
    ExtraModes_anon19_anon1 *self = (ExtraModes_anon19_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon19_anon1));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon19_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->b = j2c_cap_b;
    ExtraModes_anon19_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon19_anon1_run(ExtraModes_anon19_anon1 *self) {
    ViewAnim_withEndAction(ViewAnim_setDuration(ViewAnim_translationX(View_animate(self->b), (-14)), 80), (Task)j2c_tramp_Task_run_0, (void *)(ExtraModes_anon19_anon1_anon1_new(self)));
}

