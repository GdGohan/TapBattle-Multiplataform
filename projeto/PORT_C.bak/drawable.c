/* j2c v4: drawable */
#include "j2c_all.h"

int32_t drawable_app_icon;
int32_t drawable_default_image;
int32_t drawable_ic_attach_file_white;
int32_t drawable_ic_notifications_white;
int32_t drawable_send;
void drawable___init(drawable *self) {
    if (!self) return;
}

drawable *drawable_new(void) {
    drawable *self = (drawable *)J2C_OBJECT_CALLOC(1, sizeof(drawable));
    if (!self) return NULL;
    self->__cls = drawable_CLSID;
    drawable___init(self);
    return self;
}

void drawable__clinit(void) {
    drawable_app_icon = 2130837504;
    drawable_default_image = 2130837505;
    drawable_ic_attach_file_white = 2130837506;
    drawable_ic_notifications_white = 2130837507;
    drawable_send = 2130837508;
}

