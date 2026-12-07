/* j2c v4: NavAdapter (de MenuKit.java) */
#ifndef J2C_NAVADAPTER_H
#define J2C_NAVADAPTER_H

typedef struct NavAdapter {
    int32_t __cls;
} NavAdapter;


void NavAdapter___init(NavAdapter *self);
NavAdapter *NavAdapter_new(void);
void NavAdapter_onLeft(NavAdapter *self);
void NavAdapter_onRight(NavAdapter *self);
void NavAdapter_onUp(NavAdapter *self);
void NavAdapter_onDown(NavAdapter *self);
void NavAdapter_onConfirm(NavAdapter *self);
void NavAdapter_onCancel(NavAdapter *self);
#endif
