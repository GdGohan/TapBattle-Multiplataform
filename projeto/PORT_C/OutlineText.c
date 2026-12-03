/* j2c v4: OutlineText */
#include "j2c_all.h"

void OutlineText___init(OutlineText *self, Context * c) {
    if (!self) return;
    0;
    (self->outlinePx = MenuKit_dp(c, 3.0f));
}

OutlineText *OutlineText_new(Context * c) {
    OutlineText *self = (OutlineText *)J2C_OBJECT_CALLOC(1, sizeof(OutlineText));
    if (!self) return NULL;
    self->__cls = OutlineText_CLSID;
    self->outlineColor = 0xFF0A1A2A;
    OutlineText___init(self, c);
    return self;
}

/* parcial: 18 TODO */
void OutlineText_onDraw(OutlineText *self, Canvas * cv) {
    Layout * l = J2C_TODO("metodo desconhecido", "getLayout");
    if (((l == NULL) || (self->outlinePx <= 0.0f))) {
        {
        J2C_TODO("super sem base traduzida");
        return;
        }
    }
    float dy = 0.0f;
    if ((((intptr_t)(J2C_TODO("metodo desconhecido", "getGravity")) & (intptr_t)(J2C_TODO("campo externo estatico", "Gravity.VERTICAL_GRAVITY_MASK"))) == Gravity_CENTER_VERTICAL)) {
        {
        (dy = fmaxf(0.0f, ((((intptr_t)(((intptr_t)(J2C_TODO("metodo desconhecido", "getHeight")) - (intptr_t)(J2C_TODO("metodo desconhecido", "getCompoundPaddingTop")))) - (intptr_t)(J2C_TODO("metodo desconhecido", "getCompoundPaddingBottom"))) - j2c_virt_getHeight_0((void *)(l))) / 2.0f)));
        }
    }
    TextPaint * tp = J2C_TODO("metodo de objeto externo", "Layout.getPaint");
    Canvas_save(cv);
    Canvas_translate(cv, J2C_TODO("metodo desconhecido", "getCompoundPaddingLeft"), (J2C_TODO("metodo desconhecido", "getExtendedPaddingTop") + dy));
    J2C_TODO("metodo de objeto externo", "TextPaint.setShadowLayer");
    J2C_TODO("metodo de objeto externo", "TextPaint.setStyle");
    J2C_TODO("metodo de objeto externo", "TextPaint.setStrokeJoin");
    J2C_TODO("metodo de objeto externo", "TextPaint.setStrokeWidth");
    J2C_TODO("metodo de objeto externo", "TextPaint.setColor");
    j2c_virt_draw_1((void *)(l), cv);
    J2C_TODO("metodo de objeto externo", "TextPaint.setStyle");
    J2C_TODO("metodo de objeto externo", "TextPaint.setColor");
    j2c_virt_draw_1((void *)(l), cv);
    Canvas_restore(cv);
}

