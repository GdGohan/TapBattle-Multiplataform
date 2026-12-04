/* j2c v4: PortMenu_anon1 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON1_H
#define J2C_PORTMENU_ANON1_H

typedef struct PortMenu_anon1 {
    int32_t __cls;
    Context * ctx;
    const char * name;
    TextView * * self;
} PortMenu_anon1;


void PortMenu_anon1___init(PortMenu_anon1 *self);
PortMenu_anon1 *PortMenu_anon1_new(Context * j2c_cap_ctx, const char * j2c_cap_name, TextView * * j2c_cap_self);
void PortMenu_anon1_run(PortMenu_anon1 *self);
#endif
