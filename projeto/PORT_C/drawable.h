/* j2c v4: drawable (de R.java) */
#ifndef J2C_DRAWABLE_H
#define J2C_DRAWABLE_H

typedef struct drawable {
    int32_t __cls;
} drawable;

extern int32_t drawable_app_icon;
extern int32_t drawable_default_image;
extern int32_t drawable_ic_attach_file_white;
extern int32_t drawable_ic_notifications_white;
extern int32_t drawable_send;

void drawable___init(drawable *self);
drawable *drawable_new(void);
void drawable__clinit(void);
#endif
