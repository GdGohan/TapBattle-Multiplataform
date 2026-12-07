/* j2c v4: PortMenu_anon7 */
#include "j2c_all.h"

void PortMenu_anon7___init(PortMenu_anon7 *self) {
    if (!self) return;
}

PortMenu_anon7 *PortMenu_anon7_new(void) {
    PortMenu_anon7 *self = (PortMenu_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon7));
    if (!self) return NULL;
    self->__cls = PortMenu_anon7_CLSID;
    PortMenu_anon7___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon7_run(PortMenu_anon7 *self) {
    PortMenu_moveSeekBar();
}

