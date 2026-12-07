/* j2c v4: DebugMenu_anon5 */
#include "j2c_all.h"

void DebugMenu_anon5___init(DebugMenu_anon5 *self) {
    if (!self) return;
}

DebugMenu_anon5 *DebugMenu_anon5_new(void) {
    DebugMenu_anon5 *self = (DebugMenu_anon5 *)J2C_OBJECT_CALLOC(1, sizeof(DebugMenu_anon5));
    if (!self) return NULL;
    self->__cls = DebugMenu_anon5_CLSID;
    DebugMenu_anon5___init(self);
    return self;
}

/* completo: 0 TODO */
void DebugMenu_anon5_onClick(DebugMenu_anon5 *self, View * v) {
    (AndroidGLRender_bDebugPause = (!AndroidGLRender_bDebugPause));
    if (AndroidGLRender_bDebugPause) {
        {
        (Utility_GetGlobalWork()->bRenderStop = true);
        }
    } else {
        {
        (Utility_GetGlobalWork()->bRenderStop = false);
        }
    }
}

