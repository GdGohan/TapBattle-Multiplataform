/* j2c v4: Slice */
#include "j2c_all.h"

void Slice___init(Slice *self, Bitmap * bmp, int32_t * caps, float fixedScale, ColorFilter * filter) {
    if (!self) return;
    (self->bmp = bmp);
    int32_t * c = ((caps != NULL) ? caps : J2C_ARRLIT(int32_t, 4, 0, 0, 0, 0));
    (self->capL = c[0]);
    (self->capT = c[1]);
    (self->capR = c[2]);
    (self->capB = c[3]);
    (self->fixedScale = fixedScale);
    Paint_setColorFilter(self->paint, filter);
}

Slice *Slice_new(Bitmap * bmp, int32_t * caps, float fixedScale, ColorFilter * filter) {
    Slice *self = (Slice *)J2C_OBJECT_CALLOC(1, sizeof(Slice));
    if (!self) return NULL;
    self->__cls = Slice_CLSID;
    self->paint = J2C_TODO("new de classe externa", "Paint");
    self->src = J2C_TODO("new de classe externa", "Rect");
    self->dst = J2C_TODO("new de classe externa", "Rect");
    Slice___init(self, bmp, caps, fixedScale, filter);
    return self;
}

/* parcial: 9 TODO */
void Slice_draw(Slice *self, Canvas * cv) {
    Rect * b = J2C_TODO("metodo desconhecido", "getBounds");
    if (((Rect_width(b) <= 0) || (Rect_height(b) <= 0))) {
        return;
    }
    int32_t w = Bitmap_getWidth(self->bmp);
    int32_t h = Bitmap_getHeight(self->bmp);
    float s = ((self->fixedScale > 0.0f) ? self->fixedScale : (Rect_height(b) / ((float)(h))));
    int32_t l = lround((self->capL * s));
    int32_t r = lround((self->capR * s));
    int32_t t = ((self->fixedScale > 0.0f) ? lround((self->capT * s)) : 0);
    int32_t bt = ((self->fixedScale > 0.0f) ? lround((self->capB * s)) : 0);
    if (((l + r) > Rect_width(b))) {
        {
        float k = (Rect_width(b) / ((float)((l + r))));
        (l = lround((l * k)));
        (r = lround((r * k)));
        }
    }
    if (((t + bt) > Rect_height(b))) {
        {
        float k = (Rect_height(b) / ((float)((t + bt))));
        (t = lround((t * k)));
        (bt = lround((bt * k)));
        }
    }
    int32_t * sx = J2C_ARRLIT(int32_t, 4, 0, self->capL, (w - self->capR), w);
    int32_t * sy = J2C_ARRLIT(int32_t, 4, 0, ((self->fixedScale > 0.0f) ? self->capT : 0), ((self->fixedScale > 0.0f) ? (h - self->capB) : h), h);
    int32_t * dx = J2C_ARRLIT(int32_t, 4, J2C_TODO("campo de objeto externo", "Rect.left"), (J2C_TODO("campo de objeto externo", "Rect.left") + l), ((intptr_t)(J2C_TODO("campo de objeto externo", "Rect.right")) - (intptr_t)(r)), J2C_TODO("campo de objeto externo", "Rect.right"));
    int32_t * dy = J2C_ARRLIT(int32_t, 4, J2C_TODO("campo de objeto externo", "Rect.top"), (J2C_TODO("campo de objeto externo", "Rect.top") + t), ((intptr_t)(J2C_TODO("campo de objeto externo", "Rect.bottom")) - (intptr_t)(bt)), J2C_TODO("campo de objeto externo", "Rect.bottom"));
    for (int32_t iy = 0; (iy < 3); (iy++)) {
        {
        for (int32_t ix = 0; (ix < 3); (ix++)) {
            {
            if (((sx[(ix + 1)] <= sx[ix]) || (sy[(iy + 1)] <= sy[iy]))) {
                continue;
            }
            if (((dx[(ix + 1)] <= dx[ix]) || (dy[(iy + 1)] <= dy[iy]))) {
                continue;
            }
            Rect_set(self->src, sx[ix], sy[iy], sx[(ix + 1)], sy[(iy + 1)]);
            Rect_set(self->dst, dx[ix], dy[iy], dx[(ix + 1)], dy[(iy + 1)]);
            Canvas_drawBitmapRect(cv, self->bmp, self->src, self->dst, self->paint);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void Slice_setAlpha(Slice *self, int32_t a) {
    Paint_setAlpha(self->paint, a);
}

/* completo: 0 TODO */
void Slice_setColorFilter(Slice *self, ColorFilter * f) {
    Paint_setColorFilter(self->paint, f);
}

/* parcial: 2 TODO */
int32_t Slice_getOpacity(Slice *self) {
    return J2C_TODO("campo de objeto sem tipo", "TRANSLUCENT");
}

