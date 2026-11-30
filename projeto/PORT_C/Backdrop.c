/* j2c v4: Backdrop */
#include "j2c_all.h"

void Backdrop___init(Backdrop *self, Context * c, FrameLayout * parent) {
    if (!self) return;
    (self->back = Backdrop_fullImage(c));
    (self->front = Backdrop_fullImage(c));
    ViewGroup_addView(parent, self->back, NULL);
    ViewGroup_addView(parent, self->front, NULL);
}

Backdrop *Backdrop_new(Context * c, FrameLayout * parent) {
    Backdrop *self = (Backdrop *)J2C_OBJECT_CALLOC(1, sizeof(Backdrop));
    if (!self) return NULL;
    self->__cls = Backdrop_CLSID;
    Backdrop___init(self, c, parent);
    return self;
}

/* parcial: 7 TODO */
ImageView * Backdrop_fullImage(Context * c) {
    ImageView * v = ImageView_new();
    ImageView_setScaleType(v, J2C_TODO("campo de objeto sem tipo", "CENTER_CROP"));
    View_setLayoutParams(v, J2C_TODO("new de classe externa", "LayoutParams"));
    return v;
}

/* parcial: 6 TODO */
void Backdrop_show(Backdrop *self, Drawable * d, bool animate) {
    j2c_virt_cancel_0((void *)(View_animate(self->front)));
    if ((animate && (J2C_TODO("API externa sem esse metodo", "ImageView.getDrawable") != NULL))) {
        {
        J2C_TODO("API externa sem esse metodo", "ImageView.setImageDrawable");
        View_setAlpha(self->front, 1.0f);
        J2C_TODO("API externa sem esse metodo", "ImageView.setImageDrawable");
        ViewAnim_start(ViewAnim_setDuration(ViewAnim_alpha(View_animate(self->front), 0.0f), 180));
        }
    } else {
        {
        J2C_TODO("API externa sem esse metodo", "ImageView.setImageDrawable");
        J2C_TODO("API externa sem esse metodo", "ImageView.setImageDrawable");
        }
    }
}

/* completo: 0 TODO */
void Backdrop_stop(Backdrop *self) {
    j2c_virt_cancel_0((void *)(View_animate(self->front)));
}

