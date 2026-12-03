/* j2c v4: FrameAnimator */
#include "j2c_all.h"

void FrameAnimator___init(FrameAnimator *self, ImageView * view, ImageDecoder * decoder) {
    if (!self) return;
    (self->view = view);
    (self->decoder = decoder);
    (self->maxPlays = decoder->plays);
}

FrameAnimator *FrameAnimator_new(ImageView * view, ImageDecoder * decoder) {
    FrameAnimator *self = (FrameAnimator *)J2C_OBJECT_CALLOC(1, sizeof(FrameAnimator));
    if (!self) return NULL;
    self->__cls = FrameAnimator_CLSID;
    self->index = 1;
    self->playsDone = 0;
    self->stopped = false;
    FrameAnimator___init(self, view, decoder);
    return self;
}

/* completo: 0 TODO */
void FrameAnimator_start(FrameAnimator *self) {
    Handler_postDelayed(StoryMode_animHandler, (Runnable)FrameAnimator_run, self, (int64_t)(J2C_maxI(ImageDecoder_getDelay(self->decoder, 0), 20)));
}

/* completo: 0 TODO */
void FrameAnimator_stop(FrameAnimator *self) {
    (self->stopped = true);
    Handler_removeCallbacks(StoryMode_animHandler, (Runnable)FrameAnimator_run, self);
}

/* completo: 0 TODO */
void FrameAnimator_run(FrameAnimator *self) {
    if (self->stopped) {
        return;
    }
    ImageView_setImageBitmap(self->view, ImageDecoder_getFrame(self->decoder, self->index));
    int32_t delay = J2C_maxI(ImageDecoder_getDelay(self->decoder, self->index), 20);
    (self->index++);
    if ((self->index >= ImageDecoder_getFrameCount(self->decoder))) {
        {
        (self->index = 0);
        (self->playsDone++);
        if (((self->maxPlays > 0) && (self->playsDone >= self->maxPlays))) {
            {
            (self->stopped = true);
            if ((((FrameAnimator *)(J2CMap_get(StoryMode_animators, ((const void *)(self->view))))) == self)) {
                J2CMap_remove(StoryMode_animators, ((const void *)(self->view)));
            }
            return;
            }
        }
        }
    }
    Handler_postDelayed(StoryMode_animHandler, (Runnable)FrameAnimator_run, self, (int64_t)(delay));
}

