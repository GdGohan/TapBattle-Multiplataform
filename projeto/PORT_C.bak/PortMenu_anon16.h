/* j2c v4: PortMenu_anon16 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON16_H
#define J2C_PORTMENU_ANON16_H

typedef struct PortMenu_anon16 {
    int32_t __cls;
    bool card;
    double cost;
    Context * ctx;
    const char * desc;
    int32_t id;
    const char * name;
} PortMenu_anon16;


void PortMenu_anon16___init(PortMenu_anon16 *self);
PortMenu_anon16 *PortMenu_anon16_new(bool j2c_cap_card, double j2c_cap_cost, Context * j2c_cap_ctx, const char * j2c_cap_desc, int32_t j2c_cap_id, const char * j2c_cap_name);
void PortMenu_anon16_onClick(PortMenu_anon16 *self, View * v);
#endif
