/* j2c v4: color */
#include "j2c_all.h"

int32_t color_colorAccent;
int32_t color_colorControlHighlight;
int32_t color_colorControlNormal;
int32_t color_colorPrimary;
int32_t color_colorPrimaryDark;
void color___init(color *self) {
    if (!self) return;
}

color *color_new(void) {
    color *self = (color *)J2C_OBJECT_CALLOC(1, sizeof(color));
    if (!self) return NULL;
    self->__cls = color_CLSID;
    color___init(self);
    return self;
}

void color__clinit(void) {
    color_colorAccent = 2130771968;
    color_colorControlHighlight = 2130771969;
    color_colorControlNormal = 2130771970;
    color_colorPrimary = 2130771971;
    color_colorPrimaryDark = 2130771972;
}

