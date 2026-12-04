/* j2c v4: PortMenu_anon4 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON4_H
#define J2C_PORTMENU_ANON4_H

typedef struct PortMenu_anon4 {
    int32_t __cls;
    bool card;
    double cost;
    Context * ctx;
    const char * desc;
    int32_t id;
    const char * name;
    bool owned;
} PortMenu_anon4;


void PortMenu_anon4___init(PortMenu_anon4 *self);
PortMenu_anon4 *PortMenu_anon4_new(bool j2c_cap_card, double j2c_cap_cost, Context * j2c_cap_ctx, const char * j2c_cap_desc, int32_t j2c_cap_id, const char * j2c_cap_name, bool j2c_cap_owned);
void PortMenu_anon4_run(PortMenu_anon4 *self);
#endif
