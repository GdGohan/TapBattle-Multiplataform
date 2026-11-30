/* j2c v4: AndroidGLView_anon1 */
#include "j2c_all.h"

void AndroidGLView_anon1___init(AndroidGLView_anon1 *self) {
    if (!self) return;
}

AndroidGLView_anon1 *AndroidGLView_anon1_new(AndroidGLView *j2c_outer, Handler * j2c_cap_handler) {
    AndroidGLView_anon1 *self = (AndroidGLView_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(AndroidGLView_anon1));
    if (!self) return NULL;
    self->__cls = AndroidGLView_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->handler = j2c_cap_handler;
    AndroidGLView_anon1___init(self);
    return self;
}

/* parcial: 1 TODO */
void AndroidGLView_anon1_run(AndroidGLView_anon1 *self) {
    if (((!self->j2c_outer->gw->bAppPause) && (!self->j2c_outer->gw->bRenderStop))) {
        {
        J2C_TODO("metodo inexistente", "AndroidGLView.requestRender");
        }
    }
    Handler_postDelayed(self->handler, (Runnable)AndroidGLView_anon1_run, self, (int64_t)(16));
}

