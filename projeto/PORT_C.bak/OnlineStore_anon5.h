/* j2c v4: OnlineStore_anon5 (de OnlineStore.java) */
#ifndef J2C_ONLINESTORE_ANON5_H
#define J2C_ONLINESTORE_ANON5_H

typedef struct OnlineStore_anon5 {
    int32_t __cls;
    int32_t i;
    int32_t page;
} OnlineStore_anon5;


void OnlineStore_anon5___init(OnlineStore_anon5 *self);
OnlineStore_anon5 *OnlineStore_anon5_new(int32_t j2c_cap_i, int32_t j2c_cap_page);
void OnlineStore_anon5_run(OnlineStore_anon5 *self);
#endif
