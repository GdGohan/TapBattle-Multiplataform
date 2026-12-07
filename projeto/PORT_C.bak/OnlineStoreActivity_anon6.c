/* j2c v4: OnlineStoreActivity_anon6 */
#include "j2c_all.h"

void OnlineStoreActivity_anon6___init(OnlineStoreActivity_anon6 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon6 *OnlineStoreActivity_anon6_new(OnlineStoreActivity *j2c_outer, DeleteCallback * j2c_cap_callback, File * j2c_cap_out) {
    OnlineStoreActivity_anon6 *self = (OnlineStoreActivity_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon6));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon6_CLSID;
    self->j2c_outer = j2c_outer;
    self->callback = j2c_cap_callback;
    self->out = j2c_cap_out;
    OnlineStoreActivity_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStoreActivity_anon6_run(OnlineStoreActivity_anon6 *self) {
    Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(OnlineStoreActivity_anon6_anon1_new(self))));
}

