/* j2c v4: OutlineText (de MenuKit.java) */
#ifndef J2C_OUTLINETEXT_H
#define J2C_OUTLINETEXT_H

typedef struct OutlineText {
    int32_t __cls;
    int32_t outlineColor;
    float outlinePx;
} OutlineText;


void OutlineText___init(OutlineText *self, Context * c);
OutlineText *OutlineText_new(Context * c);
void OutlineText_onDraw(OutlineText *self, Canvas * cv);
#endif
