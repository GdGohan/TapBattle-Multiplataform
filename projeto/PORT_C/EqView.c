/* j2c v4: EqView */
#include "j2c_all.h"

void EqView___init(EqView *self, Context * c) {
    if (!self) return;
    0;
    Paint_setColor(self->paint, MenuKit_GOLD);
}

EqView *EqView_new(Context * c) {
    EqView *self = (EqView *)J2C_OBJECT_CALLOC(1, sizeof(EqView));
    if (!self) return NULL;
    self->__cls = EqView_CLSID;
    ui_custom_register(self, (UiCustomDraw)EqView_onDraw);   /* extends View: View customizado */
    self->paint = Paint_new(Paint_ANTI_ALIAS_FLAG);
    self->step = EqView_anon1_new(self);
    EqView___init(self, c);
    return self;
}

/* parcial: 1 TODO */
void EqView_onAttachedToWindow(EqView *self) {
    ((void)0);
    (self->running = true);
    J2C_TODO("metodo desconhecido", "postOnAnimation");
}

/* parcial: 1 TODO */
void EqView_onDetachedFromWindow(EqView *self) {
    (self->running = false);
    J2C_TODO("metodo desconhecido", "removeCallbacks");
    ((void)0);
}

/* completo: 0 TODO */
void EqView_onDraw(EqView *self, Canvas * cv) {
    float w = View_getWidth(ui_custom_host(self), NULL);
    float h = View_getHeight(ui_custom_host(self), NULL);
    float bw = (w / ((J2C_ALEN(self->phase) * 2.0f) - 1.0f));
    for (int32_t i = 0; (i < J2C_ALEN(self->phase)); (i++)) {
        {
        float v = (0.3f + (0.7f * fabsf(((float)(sinf(((self->t * self->rate[i]) + self->phase[i])))))));
        float left = ((i * bw) * 2.0f);
        Canvas_drawRect(cv, left, (h * (1.0f - v)), (left + bw), h, self->paint);
        }
    }
}

