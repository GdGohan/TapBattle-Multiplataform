/* j2c v4: style (de R.java) */
#ifndef J2C_STYLE_H
#define J2C_STYLE_H

typedef struct style {
    int32_t __cls;
} style;

extern int32_t style_AppTheme;
extern int32_t style_FullScreen;
extern int32_t style_NoActionBar;
extern int32_t style_NoStatusBar;

void style___init(style *self);
style *style_new(void);
void style__clinit(void);
#endif
