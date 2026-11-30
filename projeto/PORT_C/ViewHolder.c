/* j2c v4: ViewHolder */
#include "j2c_all.h"

void ViewHolder___init(ViewHolder *self) {
    if (!self) return;
}

ViewHolder *ViewHolder_new(void) {
    ViewHolder *self = (ViewHolder *)J2C_OBJECT_CALLOC(1, sizeof(ViewHolder));
    if (!self) return NULL;
    self->__cls = ViewHolder_CLSID;
    ViewHolder___init(self);
    return self;
}

