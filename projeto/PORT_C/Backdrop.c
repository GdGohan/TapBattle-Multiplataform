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

/* completo: 0 TODO */
ImageView * Backdrop_fullImage(Context * c) {
    ImageView * v = ImageView_new();
    ImageView_setScaleType(v, 2);
    View_setLayoutParams(v, LayoutParams_newA(-1, -1));
    return v;
}

/* parcial: 2 TODO */
void Backdrop_show(Backdrop *self, Drawable * d, bool animate) {
    (void)animate;   /* sem a troca suave: a imagem anterior ja pode ter sido liberada (ImageLoader) */
    ImageView_setImageDrawable(self->back, d);
}

/* completo: 0 TODO */
void Backdrop_stop(Backdrop *self) {
    ImageView_setImageDrawable(self->back, NULL);
}

