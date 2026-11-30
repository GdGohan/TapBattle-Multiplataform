/* j2c v4: OnlineStoreActivity_anon11_anon1 (de OnlineStoreActivity.java) */
#ifndef J2C_ONLINESTOREACTIVITY_ANON11_ANON1_H
#define J2C_ONLINESTOREACTIVITY_ANON11_ANON1_H

typedef struct OnlineStoreActivity_anon11_anon1 {
    int32_t __cls;
    OnlineStoreActivity_anon11 *j2c_outer;
    Bitmap * cropped;
    File * out;
} OnlineStoreActivity_anon11_anon1;


void OnlineStoreActivity_anon11_anon1___init(OnlineStoreActivity_anon11_anon1 *self);
OnlineStoreActivity_anon11_anon1 *OnlineStoreActivity_anon11_anon1_new(OnlineStoreActivity_anon11 *j2c_outer, Bitmap * j2c_cap_cropped, File * j2c_cap_out);
void OnlineStoreActivity_anon11_anon1_onResult(OnlineStoreActivity_anon11_anon1 *self, bool replaced);
#endif
