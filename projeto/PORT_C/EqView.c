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
    self->paint = J2C_TODO("new de classe externa", "Paint");
    self->step = EqView_anon1_new(self);
    EqView___init(self, c);
    return self;
}

/* parcial: 2 TODO */
void EqView_onAttachedToWindow(EqView *self) {
    J2C_TODO("super sem base traduzida");
    (self->running = true);
    J2C_TODO("metodo desconhecido", "postOnAnimation");
}

/* parcial: 2 TODO */
void EqView_onDetachedFromWindow(EqView *self) {
    (self->running = false);
    J2C_TODO("metodo desconhecido", "removeCallbacks");
    J2C_TODO("super sem base traduzida");
}

/* parcial: 2 TODO */
void EqView_onDraw(EqView *self, Canvas * cv) {
    float w = J2C_TODO("metodo desconhecido", "getWidth");
    float h = J2C_TODO("metodo desconhecido", "getHeight");
    float bw = (w / ((J2C_ALEN(self->phase) * 2.0f) - 1.0f));
    for (int32_t i = 0; (i < J2C_ALEN(self->phase)); (i++)) {
        {
        float v = (0.3f + (0.7f * fabsf(((float)(sinf(((self->t * self->rate[i]) + self->phase[i])))))));
        float left = ((i * bw) * 2.0f);
        Canvas_drawRect(cv, left, (h * (1.0f - v)), (left + bw), h, self->paint);
        }
    }
}

