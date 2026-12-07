/* j2c v4: OnlineStore_anon10 (de OnlineStore.java) */
#ifndef J2C_ONLINESTORE_ANON10_H
#define J2C_ONLINESTORE_ANON10_H

typedef struct OnlineStore_anon10 {
    int32_t __cls;
    Mod * m;
    int32_t part;
    int32_t target;
} OnlineStore_anon10;


void OnlineStore_anon10___init(OnlineStore_anon10 *self);
OnlineStore_anon10 *OnlineStore_anon10_new(Mod * j2c_cap_m, int32_t j2c_cap_part, int32_t j2c_cap_target);
void OnlineStore_anon10_run(OnlineStore_anon10 *self);
#endif
