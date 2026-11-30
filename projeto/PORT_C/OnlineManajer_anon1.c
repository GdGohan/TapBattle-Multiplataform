/* j2c v4: OnlineManajer_anon1 */
#include "j2c_all.h"

void OnlineManajer_anon1___init(OnlineManajer_anon1 *self) {
    if (!self) return;
}

OnlineManajer_anon1 *OnlineManajer_anon1_new(OnlineManajer *j2c_outer) {
    OnlineManajer_anon1 *self = (OnlineManajer_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineManajer_anon1));
    if (!self) return NULL;
    self->__cls = OnlineManajer_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineManajer_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineManajer_anon1_run(OnlineManajer_anon1 *self) {
    OnlineManajer_readerLoop(self->j2c_outer);
}

