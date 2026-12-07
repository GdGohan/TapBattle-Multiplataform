/* j2c v4: NavAdapter */
#include "j2c_all.h"

void NavAdapter___init(NavAdapter *self) {
    if (!self) return;
}

NavAdapter *NavAdapter_new(void) {
    NavAdapter *self = (NavAdapter *)J2C_OBJECT_CALLOC(1, sizeof(NavAdapter));
    if (!self) return NULL;
    self->__cls = NavAdapter_CLSID;
    NavAdapter___init(self);
    return self;
}

/* completo: 0 TODO */
void NavAdapter_onLeft(NavAdapter *self) {
}

/* completo: 0 TODO */
void NavAdapter_onRight(NavAdapter *self) {
}

/* completo: 0 TODO */
void NavAdapter_onUp(NavAdapter *self) {
}

/* completo: 0 TODO */
void NavAdapter_onDown(NavAdapter *self) {
}

/* completo: 0 TODO */
void NavAdapter_onConfirm(NavAdapter *self) {
}

/* completo: 0 TODO */
void NavAdapter_onCancel(NavAdapter *self) {
}

