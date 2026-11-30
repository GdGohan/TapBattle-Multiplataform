/* j2c v4: EqView (de MenuKit.java) */
#ifndef J2C_EQVIEW_H
#define J2C_EQVIEW_H

typedef struct EqView {
    int32_t __cls;
    Paint * paint;
    float * phase;
    float * rate;
    float t;
    bool running;
    Runnable * step;
} EqView;


void EqView___init(EqView *self, Context * c);
EqView *EqView_new(Context * c);
void EqView_onAttachedToWindow(EqView *self);
void EqView_onDetachedFromWindow(EqView *self);
void EqView_onDraw(EqView *self, Canvas * cv);
#endif
