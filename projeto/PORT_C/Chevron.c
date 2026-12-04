/* j2c v4: Chevron */
#include "j2c_all.h"

void Chevron___init(Chevron *self, Context * c, bool right) {
    if (!self) return;
    0;
    (self->right = right);
    Paint_setColor(self->glow, 0x6639FF14);
    Paint_setStyle(self->glow, Paint_Style_STROKE);
    Paint_setStrokeJoin(self->glow, Paint_Join_MITER);
    Paint_setStrokeWidth(self->glow, MenuKit_dp(c, 11.0f));
    Paint_setColor(self->core, MenuKit_GREEN);
    Paint_setStyle(self->core, Paint_Style_STROKE);
    Paint_setStrokeJoin(self->core, Paint_Join_MITER);
    Paint_setStrokeWidth(self->core, MenuKit_dp(c, 5.0f));
}

Chevron *Chevron_new(Context * c, bool right) {
    Chevron *self = (Chevron *)J2C_OBJECT_CALLOC(1, sizeof(Chevron));
    if (!self) return NULL;
    self->__cls = Chevron_CLSID;
    ui_custom_register(self, (UiCustomDraw)Chevron_onDraw);   /* extends View: View customizado */
    self->glow = Paint_new(Paint_ANTI_ALIAS_FLAG);
    self->core = Paint_new(Paint_ANTI_ALIAS_FLAG);
    Chevron___init(self, c, right);
    return self;
}

/* parcial: 1 TODO */
void Chevron_onDraw(Chevron *self, Canvas * cv) {
    float w = View_getWidth(ui_custom_host(self), NULL);
    float h = View_getHeight(ui_custom_host(self), NULL);
    Bitmap * sprite = MenuSkin_bitmap(J2C_TODO("metodo desconhecido", "getContext"), "arrow_left");
    if ((sprite != NULL)) {
        {
        float sz = fminf(w, h);
        float sc = (sz / J2C_maxI(Bitmap_getWidth(sprite), Bitmap_getHeight(sprite)));
        Canvas_save(cv);
        Canvas_translate(cv, (w / 2.0f), (h / 2.0f));
        Canvas_scale(cv, (self->right ? (-sc) : sc), sc);
        Canvas_drawBitmap(cv, sprite, ((-Bitmap_getWidth(sprite)) / 2.0f), ((-Bitmap_getHeight(sprite)) / 2.0f), NULL);
        Canvas_restore(cv);
        return;
        }
    }
    float cx = (w / 2.0f);
    float cy = (h / 2.0f);
    float s = (fminf(w, h) * 0.26f);
    float dir = (self->right ? 1.0f : (-1.0f));
    for (int32_t k = (-1); (k <= 1); (k += 2)) {
        {
        float ox = (cx + ((k * s) * 0.55f));
        Path * p = Path_new();
        Path_moveTo(p, (ox - ((dir * s) * 0.5f)), (cy - (s * 1.2f)));
        Path_lineTo(p, (ox + ((dir * s) * 0.5f)), cy);
        Path_lineTo(p, (ox - ((dir * s) * 0.5f)), (cy + (s * 1.2f)));
        Canvas_drawPath(cv, p, self->glow);
        Canvas_drawPath(cv, p, self->core);
        }
    }
}

