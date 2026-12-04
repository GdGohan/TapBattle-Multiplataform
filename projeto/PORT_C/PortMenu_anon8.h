/* j2c v4: PortMenu_anon8 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON8_H
#define J2C_PORTMENU_ANON8_H

typedef struct PortMenu_anon8 {
    int32_t __cls;
    Context * ctx;
    const char * name;
    TextView * * self;
} PortMenu_anon8;


void PortMenu_anon8___init(PortMenu_anon8 *self);
PortMenu_anon8 *PortMenu_anon8_new(Context * j2c_cap_ctx, const char * j2c_cap_name, TextView * * j2c_cap_self);
void PortMenu_anon8_onClick(PortMenu_anon8 *self, View * v);
#endif
