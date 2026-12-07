/* j2c v4: layout (de R.java) */
#ifndef J2C_LAYOUT_H
#define J2C_LAYOUT_H

typedef struct layout {
    int32_t __cls;
} layout;

extern int32_t layout_bluetoothsearch;
extern int32_t layout_chat;
extern int32_t layout_main;

void layout___init(layout *self);
layout *layout_new(void);
void layout__clinit(void);
#endif
