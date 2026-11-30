/* j2c v4: MenuKit_anon8 */
#include "j2c_all.h"

void MenuKit_anon8___init(MenuKit_anon8 *self) {
    if (!self) return;
}

MenuKit_anon8 *MenuKit_anon8_new(void) {
    MenuKit_anon8 *self = (MenuKit_anon8 *)J2C_OBJECT_CALLOC(1, sizeof(MenuKit_anon8));
    if (!self) return NULL;
    self->__cls = MenuKit_anon8_CLSID;
    self->p = J2C_TODO("new de classe externa", "Paint");
    MenuKit_anon8___init(self);
    return self;
}

/* parcial: 2 TODO */
void MenuKit_anon8_onDraw(MenuKit_anon8 *self, Canvas * cv) {
    float w = J2C_TODO("metodo desconhecido", "getWidth");
    float h = J2C_TODO("metodo desconhecido", "getHeight");
    float cy = (h / 2.0f);
    Paint_setStyle(self->p, Paint_Style_FILL);
    Paint_setColor(self->p, 4294967295);
    Path * a = Path_new();
    Path_moveTo(a, (w * 0.15f), cy);
    Path_lineTo(a, (w * 0.5f), (cy - (h * 0.38f)));
    Path_lineTo(a, (w * 0.5f), (cy - (h * 0.16f)));
    Path_lineTo(a, (w * 0.88f), (cy - (h * 0.16f)));
    Path_lineTo(a, (w * 0.88f), (cy + (h * 0.16f)));
    Path_lineTo(a, (w * 0.5f), (cy + (h * 0.16f)));
    Path_lineTo(a, (w * 0.5f), (cy + (h * 0.38f)));
    Path_close(a);
    Canvas_drawPath(cv, a, self->p);
}

