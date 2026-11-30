/* j2c v4: Slant (de MenuKit.java) */
#ifndef J2C_SLANT_H
#define J2C_SLANT_H

typedef struct Slant {
    int32_t __cls;
    Paint * fill;
    Paint * line;
    Paint * glow;
    Paint * rim;
    Path * path;
    int32_t top;
    int32_t bottom;
    float cut;
    float strokePx;
    bool hasRim;
} Slant;


void Slant___init(Slant *self, int32_t top, int32_t bottom, int32_t stroke, float strokePx, float cutPx, int32_t rimColor);
Slant *Slant_new(int32_t top, int32_t bottom, int32_t stroke, float strokePx, float cutPx, int32_t rimColor);
void Slant_onBoundsChange(Slant *self, Rect * b);
void Slant_draw(Slant *self, Canvas * cv);
void Slant_setAlpha(Slant *self, int32_t a);
void Slant_setColorFilter(Slant *self, ColorFilter * f);
int32_t Slant_getOpacity(Slant *self);
#endif
