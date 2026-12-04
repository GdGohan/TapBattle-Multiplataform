/* j2c v4: OnlineStore_anon4 (de OnlineStore.java) */
#ifndef J2C_ONLINESTORE_ANON4_H
#define J2C_ONLINESTORE_ANON4_H

typedef struct OnlineStore_anon4 {
    int32_t __cls;
    int32_t i;
    int32_t page;
    const char * url;
} OnlineStore_anon4;


void OnlineStore_anon4___init(OnlineStore_anon4 *self);
OnlineStore_anon4 *OnlineStore_anon4_new(int32_t j2c_cap_i, int32_t j2c_cap_page, const char * j2c_cap_url);
void OnlineStore_anon4_run(OnlineStore_anon4 *self);
#endif
