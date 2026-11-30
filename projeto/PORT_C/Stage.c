/* j2c v4: Stage */
#include "j2c_all.h"

void Stage___init(Stage *self, int32_t id, const char * name, File * image) {
    if (!self) return;
    (self->id = id);
    (self->name = J2C_strkeep(name));
    (self->image = image);
}

Stage *Stage_new(int32_t id, const char * name, File * image) {
    Stage *self = (Stage *)J2C_OBJECT_CALLOC(1, sizeof(Stage));
    if (!self) return NULL;
    self->__cls = Stage_CLSID;
    Stage___init(self, id, name, image);
    return self;
}

