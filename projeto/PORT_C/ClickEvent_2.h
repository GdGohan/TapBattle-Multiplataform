/* j2c v4: ClickEvent (de CharStore.java) */
#ifndef J2C_CLICKEVENT_2_H
#define J2C_CLICKEVENT_2_H

typedef struct ClickEvent_2 {
    int32_t __cls;
    CharStore *j2c_outer;
} ClickEvent_2;


void ClickEvent_2___init(ClickEvent_2 *self);
ClickEvent_2 *ClickEvent_2_new(CharStore *j2c_outer);
void ClickEvent_2_onItemClick(ClickEvent_2 *self, AdapterView * ad, View * v, int32_t pos, int64_t id);
#endif
