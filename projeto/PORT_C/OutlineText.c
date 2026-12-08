/* j2c v4: OutlineText */
#include "j2c_all.h"

void OutlineText___init(OutlineText *self, Context * c) {
    if (!self) return;
    0;
    (self->outlinePx = MenuKit_dp(c, 3.0f));
}

/* extends TextView: no port e um TextView de verdade, com contorno feito pelo toolkit. O objeto gerado era menor que um View e o
 * setText seguinte escrevia fora dele (corrompia o heap ao abrir os menus do MenuKit). */
/* extends TextView: no port e um TextView de verdade, com contorno feito pelo toolkit. O objeto gerado era menor que um View e o
 * setText seguinte escrevia fora dele (corrompia o heap ao abrir os menus do MenuKit). */
OutlineText *OutlineText_new(Context * c) {
    View * t = TextView_new("");
    TextView_setOutline(t, MenuKit_dp(c, 1.4f), 0xFF0A1A2A);
    return (OutlineText *)t;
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

