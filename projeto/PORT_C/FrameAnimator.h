/* j2c v4: FrameAnimator (de StoryMode.java) */
#ifndef J2C_FRAMEANIMATOR_H
#define J2C_FRAMEANIMATOR_H

typedef struct FrameAnimator {
    int32_t __cls;
    ImageView * view;
    ImageDecoder * decoder;
    int32_t maxPlays;
    int32_t index;
    int32_t playsDone;
    bool stopped;
} FrameAnimator;


void FrameAnimator___init(FrameAnimator *self, ImageView * view, ImageDecoder * decoder);
FrameAnimator *FrameAnimator_new(ImageView * view, ImageDecoder * decoder);
void FrameAnimator_start(FrameAnimator *self);
void FrameAnimator_stop(FrameAnimator *self);
void FrameAnimator_run(FrameAnimator *self);
#endif
