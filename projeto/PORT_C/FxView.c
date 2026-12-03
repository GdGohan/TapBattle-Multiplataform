/* j2c v4: FxView */
#include "j2c_all.h"

void FxView___init(FxView *self, Context * c, bool solid) {
    if (!self) return;
    0;
    (self->solid = solid);
    J2C_TODO("metodo desconhecido", "setWillNotDraw");
    Paint_setStyle(self->line, Paint_Style_STROKE);
    Paint_setStrokeWidth(self->line, MenuKit_dp(c, 1.6f));
}

FxView *FxView_new(Context * c, bool solid) {
    FxView *self = (FxView *)J2C_OBJECT_CALLOC(1, sizeof(FxView));
    if (!self) return NULL;
    self->__cls = FxView_CLSID;
    self->bg = J2C_TODO("new de classe externa", "Paint");
    self->line = J2C_TODO("new de classe externa", "Paint");
    self->vignette = J2C_TODO("new de classe externa", "Paint");
    self->gridPaint = J2C_TODO("new de classe externa", "Paint");
    self->dst = J2C_TODO("new de classe externa", "Rect");
    self->step = FxView_anon1_new(self);
    FxView___init(self, c, solid);
    return self;
}

/* parcial: 4 TODO */
void FxView_onSizeChanged(FxView *self, int32_t w, int32_t h, int32_t ow, int32_t oh) {
    Paint_setShader(self->bg, LinearGradient_new(0, 0, 0, h, 0xFF0C8F0C, 0xFF065206, J2C_TODO("campo de objeto sem tipo", "CLAMP")));
    Paint_setShader(self->vignette, RadialGradient_new((w / 2.0f), (h / 2.0f), (J2C_maxI(w, h) * 0.7f), J2C_ARRLIT(int32_t, 3, 0x00000000, 0x00000000, 0xA0000000), J2C_ARRLIT(float, 3, 0.0f, 0.6f, 1.0f), J2C_TODO("campo de objeto sem tipo", "CLAMP")));
}

/* parcial: 2 TODO */
void FxView_onAttachedToWindow(FxView *self) {
    J2C_TODO("super sem base traduzida");
    (self->running = true);
    (self->last = 0);
    J2C_TODO("metodo desconhecido", "postOnAnimation");
}

/* parcial: 2 TODO */
void FxView_onDetachedFromWindow(FxView *self) {
    (self->running = false);
    J2C_TODO("metodo desconhecido", "removeCallbacks");
    J2C_TODO("super sem base traduzida");
}

/* parcial: 3 TODO */
void FxView_onDraw(FxView *self, Canvas * cv) {
    int32_t w = J2C_TODO("metodo desconhecido", "getWidth");
    int32_t h = J2C_TODO("metodo desconhecido", "getHeight");
    if ((w == 0)) {
        return;
    }
    if (self->solid) {
        {
        Bitmap * grid = MenuSkin_bitmap(J2C_TODO("metodo desconhecido", "getContext"), "bg_grid");
        if ((grid != NULL)) {
            {
            float sc = fmaxf((w / ((float)(Bitmap_getWidth(grid)))), (h / ((float)(Bitmap_getHeight(grid)))));
            float dw = (Bitmap_getWidth(grid) * sc);
            float dh = (Bitmap_getHeight(grid) * sc);
            Rect_set(self->dst, ((int32_t)(((w - dw) / 2.0f))), ((int32_t)(((h - dh) / 2.0f))), ((int32_t)(((w + dw) / 2.0f))), ((int32_t)(((h + dh) / 2.0f))));
            Canvas_drawBitmapRect(cv, grid, NULL, self->dst, self->gridPaint);
            Canvas_drawRect(cv, 0, 0, w, h, self->vignette);
            return;
            }
        }
        Canvas_drawRect(cv, 0, 0, w, h, self->bg);
        }
    }
    int32_t a = (self->solid ? 0xB0 : 0x50);
    Paint_setColor(self->line, ((a << 24) | 0x0044FF22));
    float drift = fmodf((self->t * 0.06f), 1.0f);
    for (int32_t i = 0; (i < 9); (i++)) {
        {
        float f = ((i + drift) / 9.0f);
        float y = (h * (((f * f) * 0.85f) + 0.08f));
        Canvas_drawLine(cv, 0, y, w, (y + ((h * 0.02f) * (f - 0.5f))), self->line);
        }
    }
    float vx = (w / 2.0f);
    float vy = ((-h) * 0.6f);
    for (int32_t i = (-8); (i <= 8); (i++)) {
        {
        float bx = ((w / 2.0f) + ((i * w) * 0.09f));
        Canvas_drawLine(cv, (vx + ((bx - vx) * 0.25f)), (vy + ((h - vy) * 0.25f)), bx, h, self->line);
        }
    }
    Canvas_drawRect(cv, 0, 0, w, h, self->vignette);
}

