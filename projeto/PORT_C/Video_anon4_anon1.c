/* j2c v4: Video_anon4_anon1 */
#include "j2c_all.h"

void Video_anon4_anon1___init(Video_anon4_anon1 *self) {
    if (!self) return;
}

Video_anon4_anon1 *Video_anon4_anon1_new(Video_anon4 *j2c_outer) {
    Video_anon4_anon1 *self = (Video_anon4_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon4_anon1));
    if (!self) return NULL;
    self->__cls = Video_anon4_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    Video_anon4_anon1___init(self);
    return self;
}

/* parcial: 3 TODO */
void Video_anon4_anon1_run(Video_anon4_anon1 *self) {
    J2C_TODO("metodo de objeto externo", "VideoView.stopPlayback");
    J2C_TODO("metodo de objeto externo", "VideoView.setVisibility");
    if ((J2C_TODO("API externa sem esse metodo", "RelativeLayout.getVisibility") == 0)) {
        {
        ViewGroup * parent = ((ViewGroup *)(View_getParent(self->j2c_outer->myLayout)));
        if ((parent != NULL)) {
            {
            ViewGroup_removeView(parent, self->j2c_outer->myLayout);
            }
        }
        }
    }
    (SoundEffect_BGSE = "");
    (SoundEffect_SEBG = (-1));
}

