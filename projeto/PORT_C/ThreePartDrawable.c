/* j2c v4: ThreePartDrawable */
#include "j2c_all.h"

void ThreePartDrawable___init(ThreePartDrawable *self, Bitmap * left, Bitmap * center, Bitmap * right) {
    if (!self) return;
    (self->left = left);
    (self->center = center);
    (self->right = right);
}

ThreePartDrawable *ThreePartDrawable_new(Bitmap * left, Bitmap * center, Bitmap * right) {
    ThreePartDrawable *self = (ThreePartDrawable *)J2C_OBJECT_CALLOC(1, sizeof(ThreePartDrawable));
    if (!self) return NULL;
    self->__cls = ThreePartDrawable_CLSID;
    self->tmp = J2C_TODO("new de classe externa", "Rect");
    self->paint = J2C_TODO("new de classe externa", "Paint");
    ThreePartDrawable___init(self, left, center, right);
    return self;
}

/* completo: 0 TODO */
Bitmap * * ThreePartDrawable_getBp(ThreePartDrawable *self) {
    return J2C_ARRLIT(Bitmap *, 3, self->left, self->center, self->right);
}

/* parcial: 4 TODO */
void ThreePartDrawable_draw(ThreePartDrawable *self, Canvas * canvas) {
    int32_t w = J2C_TODO("metodo de objeto sem tipo", "width");
    int32_t h = J2C_TODO("metodo de objeto sem tipo", "height");
    int32_t leftW = ((self->left != NULL) ? ((Bitmap_getWidth(self->left) * h) / Bitmap_getHeight(self->left)) : 0);
    int32_t rightW = ((self->right != NULL) ? ((Bitmap_getWidth(self->right) * h) / Bitmap_getHeight(self->right)) : 0);
    Paint_setColorFilter(self->paint, self->colorFilter);
    if ((self->left != NULL)) {
        {
        Rect_set(self->tmp, 0, 0, leftW, h);
        Canvas_drawBitmapRect(canvas, self->left, NULL, self->tmp, self->paint);
        }
    }
    if ((self->right != NULL)) {
        {
        Rect_set(self->tmp, (w - rightW), 0, w, h);
        Canvas_drawBitmapRect(canvas, self->right, NULL, self->tmp, self->paint);
        }
    }
    if ((self->center != NULL)) {
        {
        int32_t cx0 = leftW;
        int32_t cx1 = J2C_maxI(leftW, (w - rightW));
        if ((cx1 > cx0)) {
            {
            Rect_set(self->tmp, cx0, 0, cx1, h);
            Canvas_drawBitmapRect(canvas, self->center, NULL, self->tmp, self->paint);
            }
        }
        }
    }
}

/* parcial: 1 TODO */
void ThreePartDrawable_setAlpha(ThreePartDrawable *self, int32_t alpha) {
    Paint_setAlpha(self->paint, alpha);
    J2C_TODO("metodo desconhecido", "invalidateSelf");
}

/* parcial: 1 TODO */
void ThreePartDrawable_setColorFilter(ThreePartDrawable *self, ColorFilter * colorFilter) {
    (self->colorFilter = colorFilter);
    J2C_TODO("metodo desconhecido", "invalidateSelf");
}

/* parcial: 2 TODO */
int32_t ThreePartDrawable_getOpacity(ThreePartDrawable *self) {
    return J2C_TODO("campo de objeto sem tipo", "TRANSLUCENT");
}

