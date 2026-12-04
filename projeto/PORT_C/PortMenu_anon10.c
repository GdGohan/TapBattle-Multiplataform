/* j2c v4: PortMenu_anon10 */
#include "j2c_all.h"

void PortMenu_anon10___init(PortMenu_anon10 *self) {
    if (!self) return;
}

PortMenu_anon10 *PortMenu_anon10_new(void) {
    PortMenu_anon10 *self = (PortMenu_anon10 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon10));
    if (!self) return NULL;
    self->__cls = PortMenu_anon10_CLSID;
    PortMenu_anon10___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon10_run(PortMenu_anon10 *self) {
    PortMenu_leaveMusicList();
}

