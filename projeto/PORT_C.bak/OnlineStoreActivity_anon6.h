/* j2c v4: OnlineStoreActivity_anon6 (de OnlineStoreActivity.java) */
#ifndef J2C_ONLINESTOREACTIVITY_ANON6_H
#define J2C_ONLINESTOREACTIVITY_ANON6_H

typedef struct OnlineStoreActivity_anon6 {
    int32_t __cls;
    OnlineStoreActivity *j2c_outer;
    DeleteCallback * callback;
    File * out;
} OnlineStoreActivity_anon6;


void OnlineStoreActivity_anon6___init(OnlineStoreActivity_anon6 *self);
OnlineStoreActivity_anon6 *OnlineStoreActivity_anon6_new(OnlineStoreActivity *j2c_outer, DeleteCallback * j2c_cap_callback, File * j2c_cap_out);
void OnlineStoreActivity_anon6_run(OnlineStoreActivity_anon6 *self);
#endif
