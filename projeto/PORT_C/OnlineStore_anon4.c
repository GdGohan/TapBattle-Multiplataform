/* j2c v4: OnlineStore_anon4 */
#include "j2c_all.h"

void OnlineStore_anon4___init(OnlineStore_anon4 *self) {
    if (!self) return;
}

OnlineStore_anon4 *OnlineStore_anon4_new(int32_t j2c_cap_i, int32_t j2c_cap_page, const char * j2c_cap_url) {
    OnlineStore_anon4 *self = (OnlineStore_anon4 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStore_anon4));
    if (!self) return NULL;
    self->__cls = OnlineStore_anon4_CLSID;
    self->i = j2c_cap_i;
    self->page = j2c_cap_page;
    self->url = J2C_strkeep(j2c_cap_url);
    OnlineStore_anon4___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineStore_anon4_run(OnlineStore_anon4 *self) {
    J2CList_add(OnlineStore_gotPictures, (void *)(J2C_strkeep(self->url)));
    OnlineStore_loadPicture(self->i, self->page);
}

