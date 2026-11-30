/* j2c v4: Slant */
#include "j2c_all.h"

void Slant___init(Slant *self, int32_t top, int32_t bottom, int32_t stroke, float strokePx, float cutPx, int32_t rimColor) {
    if (!self) return;
    (self->top = top);
    (self->bottom = bottom);
    (self->cut = cutPx);
    (self->strokePx = strokePx);
    (self->hasRim = (rimColor != 0));
    Paint_setStyle(self->line, Paint_Style_STROKE);
    Paint_setColor(self->line, stroke);
    Paint_setStrokeWidth(self->line, strokePx);
    Paint_setStrokeJoin(self->line, Paint_Join_ROUND);
    Paint_setStyle(self->glow, Paint_Style_STROKE);
    Paint_setColor(self->glow, ((stroke & 0x00FFFFFF) | 0x55000000));
    Paint_setStrokeWidth(self->glow, (strokePx * 3.0f));
    Paint_setStrokeJoin(self->glow, Paint_Join_ROUND);
    Paint_setStyle(self->rim, Paint_Style_STROKE);
    Paint_setColor(self->rim, rimColor);
    Paint_setStrokeWidth(self->rim, (strokePx * 2.4f));
    Paint_setStrokeJoin(self->rim, Paint_Join_ROUND);
}

Slant *Slant_new(int32_t top, int32_t bottom, int32_t stroke, float strokePx, float cutPx, int32_t rimColor) {
    Slant *self = (Slant *)J2C_OBJECT_CALLOC(1, sizeof(Slant));
    if (!self) return NULL;
    self->__cls = Slant_CLSID;
    self->fill = J2C_TODO("new de classe externa", "Paint");
    self->line = J2C_TODO("new de classe externa", "Paint");
    self->glow = J2C_TODO("new de classe externa", "Paint");
    self->rim = J2C_TODO("new de classe externa", "Paint");
    self->path = Path_new();
    Slant___init(self, top, bottom, stroke, strokePx, cutPx, rimColor);
    return self;
}

void Slant_onBoundsChange(Slant *self, Rect * b) {
    Paint_setShader(self->fill, LinearGradient_new(0, J2C_TODO("campo de objeto externo", "Rect.top"), 0, J2C_TODO("campo de objeto externo", "Rect.bottom"), self->top, self->bottom, J2C_TODO("campo de objeto sem tipo", "CLAMP")));
    float in = ((self->strokePx > 0.0f) ? (self->strokePx * 2.0f) : 0.0f);
    float l = (J2C_TODO("campo de objeto externo", "Rect.left") + in);
    float t = (J2C_TODO("campo de objeto externo", "Rect.top") + in);
    float r = ((intptr_t)(J2C_TODO("campo de objeto externo", "Rect.right")) - (intptr_t)(in));
    float bt = ((intptr_t)(J2C_TODO("campo de objeto externo", "Rect.bottom")) - (intptr_t)(in));
    float h = (bt - t);
    float c = fmin(self->cut, ((r - l) / 3.0f));
    Path_reset(self->path);
    if ((h <= (self->cut * 3.2f))) {
        {
        float mid = ((t + bt) / 2.0f);
        Path_moveTo(self->path, (l + c), t);
        Path_lineTo(self->path, (r - c), t);
        Path_lineTo(self->path, r, mid);
        Path_lineTo(self->path, (r - c), bt);
        Path_lineTo(self->path, (l + c), bt);
        Path_lineTo(self->path, l, mid);
        }
    } else {
        {
        Path_moveTo(self->path, (l + c), t);
        Path_lineTo(self->path, (r - c), t);
        Path_lineTo(self->path, r, (t + c));
        Path_lineTo(self->path, r, (bt - c));
        Path_lineTo(self->path, (r - c), bt);
        Path_lineTo(self->path, (l + c), bt);
        Path_lineTo(self->path, l, (bt - c));
        Path_lineTo(self->path, l, (t + c));
        }
    }
    Path_close(self->path);
}

/* completo: 0 TODO */
void Slant_draw(Slant *self, Canvas * cv) {
    if ((self->strokePx > 0.0f)) {
        Canvas_drawPath(cv, self->path, self->glow);
    }
    if (self->hasRim) {
        Canvas_drawPath(cv, self->path, self->rim);
    }
    Canvas_drawPath(cv, self->path, self->fill);
    if ((self->strokePx > 0.0f)) {
        Canvas_drawPath(cv, self->path, self->line);
    }
}

/* completo: 0 TODO */
void Slant_setAlpha(Slant *self, int32_t a) {
    Paint_setAlpha(self->fill, a);
    Paint_setAlpha(self->line, a);
    Paint_setAlpha(self->glow, (a / 3));
    Paint_setAlpha(self->rim, a);
}

/* completo: 0 TODO */
void Slant_setColorFilter(Slant *self, ColorFilter * f) {
    Paint_setColorFilter(self->fill, f);
    Paint_setColorFilter(self->line, f);
    Paint_setColorFilter(self->rim, f);
}

/* parcial: 2 TODO */
int32_t Slant_getOpacity(Slant *self) {
    return J2C_TODO("campo de objeto sem tipo", "TRANSLUCENT");
}

