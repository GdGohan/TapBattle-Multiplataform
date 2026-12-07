/* j2c v4: Link_2 */
#include "j2c_all.h"

void Link_2___init(Link_2 *self) {
    if (!self) return;
}

Link_2 *Link_2_new(void) {
    Link_2 *self = (Link_2 *)J2C_OBJECT_CALLOC(1, sizeof(Link_2));
    if (!self) return NULL;
    self->__cls = Link_2_CLSID;
    Link_2___init(self);
    return self;
}

