/* j2c v4: SpotlightView */
#include "j2c_all.h"

void SpotlightView___init(SpotlightView *self, Context * c, RectF * hole, bool needHit, Listener * l) {
    if (!self) return;
    0;
    (self->hole = hole);
    (self->needHit = needHit);
    (self->listener = l);
    J2C_TODO("metodo desconhecido", "setLayerType");
    Paint_setColor(self->dim, 0xB3000000);
    Paint_setXfermode(self->clear, J2C_TODO("new de classe externa", "PorterDuffXfermode"), NULL);
    Paint_setStyle(self->border, Paint_Style_STROKE);
    Paint_setColor(self->border, 0xFFFFD34D);
    if ((hole != NULL)) {
        {
        (self->pulse = ValueAnimator_ofFloat(0.0f, 1.0f));
        ValueAnimator_setDuration(self->pulse, 700);
        ValueAnimator_setRepeatCount(self->pulse, ValueAnimator_INFINITE);
        ValueAnimator_setRepeatMode(self->pulse, ValueAnimator_REVERSE);
        ValueAnimator_addUpdateListener(self->pulse, (AnimatorUpdateListener)j2c_tramp_AnimatorUpdateListener_onAnimationUpdate_1, (void *)(SpotlightView_anon1_new(self)));
        ValueAnimator_start(self->pulse);
        }
    }
}

SpotlightView *SpotlightView_new(Context * c, RectF * hole, bool needHit, Listener * l) {
    SpotlightView *self = (SpotlightView *)J2C_OBJECT_CALLOC(1, sizeof(SpotlightView));
    if (!self) return NULL;
    self->__cls = SpotlightView_CLSID;
    ui_custom_register(self, (UiCustomDraw)SpotlightView_onDraw);   /* extends View: View customizado */
    self->dim = Paint_new(0);
    self->clear = Paint_new(Paint_ANTI_ALIAS_FLAG);
    self->border = Paint_new(Paint_ANTI_ALIAS_FLAG);
    self->phase = 0.0f;
    SpotlightView___init(self, c, hole, needHit, l);
    return self;
}

/* completo: 0 TODO */
void SpotlightView_onDetachedFromWindow(SpotlightView *self) {
    ((void)0);
    if ((self->pulse != NULL)) {
        ValueAnimator_cancel(self->pulse);
    }
}

/* completo: 0 TODO */
void SpotlightView_onDraw(SpotlightView *self, Canvas * cv) {
    if ((self->hole == NULL)) {
        return;
    }
    int32_t w = View_getWidth(ui_custom_host(self), NULL);
    int32_t h = View_getHeight(ui_custom_host(self), NULL);
    Canvas_saveLayer(cv, 0, 0, w, h, NULL);
    Canvas_drawRect(cv, 0, 0, w, h, self->dim);
    float grow = (self->phase * 6.0f);
    RectF * r = RectF_newv((self->hole->left - grow), (self->hole->top - grow), (self->hole->right + grow), (self->hole->bottom + grow));
    Canvas_drawRoundRect(cv, r, 14, 14, self->clear);
    Canvas_restore(cv);
    Paint_setStrokeWidth(self->border, (3.0f + (self->phase * 3.0f)));
    Paint_setAlpha(self->border, ((int32_t)((255 - (self->phase * 90)))));
    Canvas_drawRoundRect(cv, r, 14, 14, self->border);
}

/* completo: 0 TODO */
bool SpotlightView_onTouchEvent(SpotlightView *self, MotionEvent * e) {
    if ((MotionEvent_getAction(e) == 0)) {
        return true;
    }
    if ((MotionEvent_getAction(e) != 1)) {
        return true;
    }
    if ((((!self->needHit) || (self->hole == NULL)) || RectF_contains(self->hole, MotionEvent_getX(e, NULL), MotionEvent_getY(e, NULL)))) {
        j2c_virt_onHit_0((void *)(self->listener));
    } else {
        j2c_virt_onMiss_0((void *)(self->listener));
    }
    return true;
}

