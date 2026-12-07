/* j2c v4: Video_anon6_anon1_anon4 */
#include "j2c_all.h"

void Video_anon6_anon1_anon4___init(Video_anon6_anon1_anon4 *self) {
    if (!self) return;
}

Video_anon6_anon1_anon4 *Video_anon6_anon1_anon4_new(Video_anon6_anon1 *j2c_outer, RelativeLayout * j2c_cap_myLayout) {
    Video_anon6_anon1_anon4 *self = (Video_anon6_anon1_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon6_anon1_anon4));
    if (!self) return NULL;
    self->__cls = Video_anon6_anon1_anon4_CLSID;
    self->j2c_outer = j2c_outer;
    self->myLayout = j2c_cap_myLayout;
    Video_anon6_anon1_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void Video_anon6_anon1_anon4_onCompletion(Video_anon6_anon1_anon4 *self, MediaPlayer * vp) {
    if ((View_getVisibility(self->myLayout) == 0)) {
        {
        ViewGroup * parent = ((ViewGroup *)(View_getParent(self->myLayout)));
        if ((parent != NULL)) {
            {
            ViewGroup_removeView(parent, self->myLayout);
            }
        }
        }
    }
    (Video_dialogshow = false);
    (SoundEffect_BGSE = "");
    (SoundEffect_SEBG = (-1));
}

