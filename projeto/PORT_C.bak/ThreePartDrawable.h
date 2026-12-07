/* j2c v4: ThreePartDrawable (de ThreePartDrawable.java) */
#ifndef J2C_THREEPARTDRAWABLE_H
#define J2C_THREEPARTDRAWABLE_H

typedef struct ThreePartDrawable {
    int32_t __cls;
    Bitmap * left;
    Bitmap * center;
    Bitmap * right;
    Rect * tmp;
    Paint * paint;
    ColorFilter * colorFilter;
} ThreePartDrawable;


void ThreePartDrawable___init(ThreePartDrawable *self, Bitmap * left, Bitmap * center, Bitmap * right);
ThreePartDrawable *ThreePartDrawable_new(Bitmap * left, Bitmap * center, Bitmap * right);
Bitmap * * ThreePartDrawable_getBp(ThreePartDrawable *self);
void ThreePartDrawable_draw(ThreePartDrawable *self, Canvas * canvas);
void ThreePartDrawable_setAlpha(ThreePartDrawable *self, int32_t alpha);
void ThreePartDrawable_setColorFilter(ThreePartDrawable *self, ColorFilter * colorFilter);
int32_t ThreePartDrawable_getOpacity(ThreePartDrawable *self);
#endif
