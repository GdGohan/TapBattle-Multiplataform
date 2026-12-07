/* j2c v4: Slice (de MenuSkin.java) */
#ifndef J2C_SLICE_H
#define J2C_SLICE_H

typedef struct Slice {
    int32_t __cls;
    Bitmap * bmp;
    int32_t capL;
    int32_t capT;
    int32_t capR;
    int32_t capB;
    float fixedScale;
    Paint * paint;
    Rect * src;
    Rect * dst;
} Slice;


void Slice___init(Slice *self, Bitmap * bmp, int32_t * caps, float fixedScale, ColorFilter * filter);
Slice *Slice_new(Bitmap * bmp, int32_t * caps, float fixedScale, ColorFilter * filter);
void Slice_draw(Slice *self, Canvas * cv);
void Slice_setAlpha(Slice *self, int32_t a);
void Slice_setColorFilter(Slice *self, ColorFilter * f);
int32_t Slice_getOpacity(Slice *self);
#endif
