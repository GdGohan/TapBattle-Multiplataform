/* j2c v4: color (de R.java) */
#ifndef J2C_COLOR_H
#define J2C_COLOR_H

typedef struct color {
    int32_t __cls;
} color;

extern int32_t color_colorAccent;
extern int32_t color_colorControlHighlight;
extern int32_t color_colorControlNormal;
extern int32_t color_colorPrimary;
extern int32_t color_colorPrimaryDark;

void color___init(color *self);
color *color_new(void);
void color__clinit(void);
#endif
