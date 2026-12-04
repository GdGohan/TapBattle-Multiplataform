/* j2c v4: PortMenu_anon5 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON5_H
#define J2C_PORTMENU_ANON5_H

typedef struct PortMenu_anon5 {
    int32_t __cls;
    Context * ctx;
    const char * name;
    Button * * self;
} PortMenu_anon5;


void PortMenu_anon5___init(PortMenu_anon5 *self);
PortMenu_anon5 *PortMenu_anon5_new(Context * j2c_cap_ctx, const char * j2c_cap_name, Button * * j2c_cap_self);
void PortMenu_anon5_run(PortMenu_anon5 *self);
#endif
