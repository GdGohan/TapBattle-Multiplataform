/* j2c v4: OnlineStoreActivity_anon10 (de OnlineStoreActivity.java) */
#ifndef J2C_ONLINESTOREACTIVITY_ANON10_H
#define J2C_ONLINESTOREACTIVITY_ANON10_H

typedef struct OnlineStoreActivity_anon10 {
    int32_t __cls;
    OnlineStoreActivity *j2c_outer;
    File * out;
    const char * url;
} OnlineStoreActivity_anon10;


void OnlineStoreActivity_anon10___init(OnlineStoreActivity_anon10 *self);
OnlineStoreActivity_anon10 *OnlineStoreActivity_anon10_new(OnlineStoreActivity *j2c_outer, File * j2c_cap_out, const char * j2c_cap_url);
void OnlineStoreActivity_anon10_onResult(OnlineStoreActivity_anon10 *self, bool replaced);
#endif
