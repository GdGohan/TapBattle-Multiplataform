/* j2c v4: SpotlightView (de ExtraModes.java) */
#ifndef J2C_SPOTLIGHTVIEW_H
#define J2C_SPOTLIGHTVIEW_H

typedef struct SpotlightView {
    int32_t __cls;
    RectF * hole;
    bool needHit;
    Listener * listener;
    Paint * dim;
    Paint * clear;
    Paint * border;
    ValueAnimator * pulse;
    float phase;
} SpotlightView;


void SpotlightView___init(SpotlightView *self, Context * c, RectF * hole, bool needHit, Listener * l);
SpotlightView *SpotlightView_new(Context * c, RectF * hole, bool needHit, Listener * l);
void SpotlightView_onDetachedFromWindow(SpotlightView *self);
void SpotlightView_onDraw(SpotlightView *self, Canvas * cv);
bool SpotlightView_onTouchEvent(SpotlightView *self, MotionEvent * e);
#endif
