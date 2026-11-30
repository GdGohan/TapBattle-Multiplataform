/* j2c v4: ExtraModes_anon19 */
#include "j2c_all.h"

void ExtraModes_anon19___init(ExtraModes_anon19 *self) {
    if (!self) return;
}

ExtraModes_anon19 *ExtraModes_anon19_new(TextView * * j2c_cap_bubbleRef) {
    ExtraModes_anon19 *self = (ExtraModes_anon19 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon19));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon19_CLSID;
    self->bubbleRef = j2c_cap_bubbleRef;
    ExtraModes_anon19___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon19_onHit(ExtraModes_anon19 *self) {
    ExtraModes_nextSlide();
}

/* completo: 0 TODO */
void ExtraModes_anon19_onMiss(ExtraModes_anon19 *self) {
    TextView * b = self->bubbleRef[0];
    if ((b == NULL)) {
        return;
    }
    ViewAnim_withEndAction(ViewAnim_setDuration(ViewAnim_translationX(View_animate(b), 14), 60), (Task)j2c_tramp_Task_run_0, (void *)(ExtraModes_anon19_anon1_new(self, b)));
}

