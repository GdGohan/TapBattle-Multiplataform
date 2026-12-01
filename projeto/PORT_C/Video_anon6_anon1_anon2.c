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

/* completo: 0 TODO */
bool Video_anon6_anon1_anon2_onTouch(Video_anon6_anon1_anon2 *self, View * v, MotionEvent * event) {
    if ((MotionEvent_getAction(event) == 0)) {
        {
        if (VideoView_isPlaying(self->videoView)) {
            {
            VideoView_stopPlayback(self->videoView);
            VideoView_setVisibility(self->videoView, 8);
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
            (SoundEffect_BGSE = "");
            (SoundEffect_SEBG = (-1));
            }
        }
        return true;
        }
    }
    return false;
}

