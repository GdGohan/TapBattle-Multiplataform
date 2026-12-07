/* j2c v4: PortMenu_anon9 */
#include "j2c_all.h"

void PortMenu_anon9___init(PortMenu_anon9 *self) {
    if (!self) return;
}

PortMenu_anon9 *PortMenu_anon9_new(void) {
    PortMenu_anon9 *self = (PortMenu_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon9));
    if (!self) return NULL;
    self->__cls = PortMenu_anon9_CLSID;
    PortMenu_anon9___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon9_run(PortMenu_anon9 *self) {
    PortMenu_leaveMusicList();
}

