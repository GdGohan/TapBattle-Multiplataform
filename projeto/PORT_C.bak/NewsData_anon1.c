/* j2c v4: NewsData_anon1 */
#include "j2c_all.h"

void NewsData_anon1___init(NewsData_anon1 *self) {
    if (!self) return;
}

NewsData_anon1 *NewsData_anon1_new(NewsData *j2c_outer, NewsData * j2c_cap_data) {
    NewsData_anon1 *self = (NewsData_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(NewsData_anon1));
    if (!self) return NULL;
    self->__cls = NewsData_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    self->data = j2c_cap_data;
    NewsData_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void NewsData_anon1_run(NewsData_anon1 *self) {
    (self->j2c_outer->img = NewsData_readDataFromUrl(self->j2c_outer, NewsData_getImageUrl(self->data)));
    (self->j2c_outer->imgReady = true);
}

