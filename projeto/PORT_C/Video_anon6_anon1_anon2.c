/* j2c v4: Video_anon6_anon1_anon2 */
#include "j2c_all.h"

void Video_anon6_anon1_anon2___init(Video_anon6_anon1_anon2 *self) {
    if (!self) return;
}

Video_anon6_anon1_anon2 *Video_anon6_anon1_anon2_new(Video_anon6_anon1 *j2c_outer, RelativeLayout * j2c_cap_myLayout, VideoView * j2c_cap_videoView) {
    Video_anon6_anon1_anon2 *self = (Video_anon6_anon1_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(Video_anon6_anon1_anon2));
    if (!self) return NULL;
    self->__cls = Video_anon6_anon1_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    self->myLayout = j2c_cap_myLayout;
    self->videoView = j2c_cap_videoView;
    Video_anon6_anon1_anon2___init(self);
    return self;
}

/* parcial: 4 TODO */
bool Video_anon6_anon1_anon2_onTouch(Video_anon6_anon1_anon2 *self, View * v, MotionEvent * event) {
    if ((MotionEvent_getAction(event) == 0)) {
        {
        if (J2C_TODO("metodo de objeto externo", "VideoView.isPlaying")) {
            {
            J2C_TODO("metodo de objeto externo", "VideoView.stopPlayback");
            J2C_TODO("metodo de objeto externo", "VideoView.setVisibility");
            if ((J2C_TODO("API externa sem esse metodo", "RelativeLayout.getVisibility") == 0)) {
                {
                ViewGroup * parent = ((ViewGroup *)(View_getParent(self->myLayout)));
                if ((parent != NULL)) {
                    {
                    ViewGroup_removeView(parent, self->myLayout);
                    }
                }
                }
            }
            (SoundEffect_BGSE = "");
            (SoundEffect_SEBG = (-1));
            }
        }
        return true;
        }
    }
    return false;
}

