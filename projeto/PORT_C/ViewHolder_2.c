/* j2c v4: ViewHolder_2 */
#include "j2c_all.h"

void ViewHolder_2___init(ViewHolder_2 *self) {
    if (!self) return;
}

ViewHolder_2 *ViewHolder_2_new(void) {
    ViewHolder_2 *self = (ViewHolder_2 *)J2C_OBJECT_CALLOC(1, sizeof(ViewHolder_2));
    if (!self) return NULL;
    self->__cls = ViewHolder_2_CLSID;
    ViewHolder_2___init(self);
    return self;
}

