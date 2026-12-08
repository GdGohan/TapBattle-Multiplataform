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

/* Barrinhas da previa. O quadro avanca quando a tela e redesenhada (barra de progresso). */
/* Barrinhas da previa. O quadro avanca quando a tela e redesenhada (barra de progresso). */
/* Barrinhas da previa. O quadro avanca quando a tela e redesenhada (barra de progresso). */
void EqView_onDraw(EqView *self, Canvas * cv) {
    static const float phase[5] = { 0.0f, 1.3f, 2.1f, 0.7f, 1.8f }, rate[5] = { 7.0f, 9.0f, 6.0f, 8.5f, 7.5f };
    float w = View_getWidth(ui_custom_host(self), NULL), h = View_getHeight(ui_custom_host(self), NULL), bw = w / 9.0f;
    float t = (float)(SystemClock_uptimeMillis() % 100000) / 1000.0f;
    for (int i = 0; i < 5; i++) {
        float v = 0.3f + 0.7f * fabsf(sinf(t * rate[i] + phase[i]));
        Canvas_drawRect(cv, i * bw * 2, h * (1.0f - v), i * bw * 2 + bw, h, self->paint);
    }
}

