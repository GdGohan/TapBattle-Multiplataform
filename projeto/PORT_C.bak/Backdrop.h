/* j2c v4: Backdrop (de MenuKit.java) */
#ifndef J2C_BACKDROP_H
#define J2C_BACKDROP_H

typedef struct Backdrop {
    int32_t __cls;
    ImageView * back;
    ImageView * front;
} Backdrop;


void Backdrop___init(Backdrop *self, Context * c, FrameLayout * parent);
Backdrop *Backdrop_new(Context * c, FrameLayout * parent);
ImageView * Backdrop_fullImage(Context * c);
void Backdrop_show(Backdrop *self, Drawable * d, bool animate);
void Backdrop_stop(Backdrop *self);
#endif
