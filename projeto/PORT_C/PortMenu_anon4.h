/* j2c v4: PortMenu_anon4 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON4_H
#define J2C_PORTMENU_ANON4_H

typedef struct PortMenu_anon4 {
    int32_t __cls;
    Runnable * action;
} PortMenu_anon4;


void PortMenu_anon4___init(PortMenu_anon4 *self);
PortMenu_anon4 *PortMenu_anon4_new(Runnable * j2c_cap_action);
void PortMenu_anon4_onClick(PortMenu_anon4 *self, View * v);
#endif
