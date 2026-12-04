/* j2c v4: PortMenu_anon5 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON5_H
#define J2C_PORTMENU_ANON5_H

typedef struct PortMenu_anon5 {
    int32_t __cls;
    bool card;
    double cost;
    int32_t id;
} PortMenu_anon5;


void PortMenu_anon5___init(PortMenu_anon5 *self);
PortMenu_anon5 *PortMenu_anon5_new(bool j2c_cap_card, double j2c_cap_cost, int32_t j2c_cap_id);
void PortMenu_anon5_run(PortMenu_anon5 *self);
#endif
