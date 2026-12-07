/* j2c v4: PortMenu_anon17 (de PortMenu.java) */
#ifndef J2C_PORTMENU_ANON17_H
#define J2C_PORTMENU_ANON17_H

typedef struct PortMenu_anon17 {
    int32_t __cls;
    bool card;
    double cost;
    int32_t id;
} PortMenu_anon17;


void PortMenu_anon17___init(PortMenu_anon17 *self);
PortMenu_anon17 *PortMenu_anon17_new(bool j2c_cap_card, double j2c_cap_cost, int32_t j2c_cap_id);
void PortMenu_anon17_onClick(PortMenu_anon17 *self, DialogInterface * dialog, int32_t which);
#endif
