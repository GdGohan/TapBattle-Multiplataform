/* j2c v4: OnlineStoreActivity_anon12 (de OnlineStoreActivity.java) */
#ifndef J2C_ONLINESTOREACTIVITY_ANON12_H
#define J2C_ONLINESTOREACTIVITY_ANON12_H

typedef struct OnlineStoreActivity_anon12 {
    int32_t __cls;
    OnlineStoreActivity *j2c_outer;
    const char * nomeArquivo;
    Runnable * onCancel;
    Runnable * onConfirm;
} OnlineStoreActivity_anon12;


void OnlineStoreActivity_anon12___init(OnlineStoreActivity_anon12 *self);
OnlineStoreActivity_anon12 *OnlineStoreActivity_anon12_new(OnlineStoreActivity *j2c_outer, const char * j2c_cap_nomeArquivo, Runnable * j2c_cap_onCancel, Runnable * j2c_cap_onConfirm);
void OnlineStoreActivity_anon12_run(OnlineStoreActivity_anon12 *self);
#endif
