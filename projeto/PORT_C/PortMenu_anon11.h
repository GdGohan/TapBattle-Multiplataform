/* j2c v4: PortMenu_anon11 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON11_H
#define J2C_PORTMENU_ANON11_H

typedef struct PortMenu_anon11 {
    int32_t __cls;
    Runnable * action;
} PortMenu_anon11;


void PortMenu_anon11___init(PortMenu_anon11 *self);
PortMenu_anon11 *PortMenu_anon11_new(Runnable * j2c_cap_action);
void PortMenu_anon11_onClick(PortMenu_anon11 *self, View * v);
#endif
