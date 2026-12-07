/* j2c v4: FxView (de MenuKit.java) */
#ifndef J2C_FXVIEW_H
#define J2C_FXVIEW_H

typedef struct FxView {
    int32_t __cls;
    bool solid;
    Paint * bg;
    Paint * line;
    Paint * vignette;
    Paint * gridPaint;
    Rect * dst;
    float t;
    int64_t last;
    bool running;
    Runnable * step;
} FxView;


void FxView___init(FxView *self, Context * c, bool solid);
FxView *FxView_new(Context * c, bool solid);
void FxView_onSizeChanged(FxView *self, int32_t w, int32_t h, int32_t ow, int32_t oh);
void FxView_onAttachedToWindow(FxView *self);
void FxView_onDetachedFromWindow(FxView *self);
void FxView_onDraw(FxView *self, Canvas * cv);
#endif
