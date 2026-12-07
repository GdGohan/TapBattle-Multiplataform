/* j2c v4: style */
#include "j2c_all.h"

int32_t style_AppTheme;
int32_t style_FullScreen;
int32_t style_NoActionBar;
int32_t style_NoStatusBar;
void style___init(style *self) {
    if (!self) return;
}

style *style_new(void) {
    style *self = (style *)J2C_OBJECT_CALLOC(1, sizeof(style));
    if (!self) return NULL;
    self->__cls = style_CLSID;
    style___init(self);
    return self;
}

void style__clinit(void) {
    style_AppTheme = 2131099648;
    style_FullScreen = 2131099649;
    style_NoActionBar = 2131099650;
    style_NoStatusBar = 2131099651;
}

