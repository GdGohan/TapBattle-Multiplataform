/* j2c v4: OnlineStoreActivity_anon8 (de OnlineStoreActivity.java) */
#ifndef J2C_ONLINESTOREACTIVITY_ANON8_H
#define J2C_ONLINESTOREACTIVITY_ANON8_H

typedef struct OnlineStoreActivity_anon8 {
    int32_t __cls;
    OnlineStoreActivity *j2c_outer;
    File * out;
    const char * url;
} OnlineStoreActivity_anon8;


void OnlineStoreActivity_anon8___init(OnlineStoreActivity_anon8 *self);
OnlineStoreActivity_anon8 *OnlineStoreActivity_anon8_new(OnlineStoreActivity *j2c_outer, File * j2c_cap_out, const char * j2c_cap_url);
void OnlineStoreActivity_anon8_onResult(OnlineStoreActivity_anon8 *self, bool replaced);
#endif
