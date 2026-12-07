/* j2c v4: ClickEvent_2_anon1 (de CharStore.java) */
#ifndef J2C_CLICKEVENT_2_ANON1_H
#define J2C_CLICKEVENT_2_ANON1_H

typedef struct ClickEvent_2_anon1 {
    int32_t __cls;
    ClickEvent_2 *j2c_outer;
    CatalogEntry * ce;
} ClickEvent_2_anon1;


void ClickEvent_2_anon1___init(ClickEvent_2_anon1 *self);
ClickEvent_2_anon1 *ClickEvent_2_anon1_new(ClickEvent_2 *j2c_outer, CatalogEntry * j2c_cap_ce);
void ClickEvent_2_anon1_onClick(ClickEvent_2_anon1 *self, DialogInterface * dialog, int32_t which);
#endif
