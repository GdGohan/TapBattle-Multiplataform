/* j2c v4: Field */
#include "j2c_all.h"

int32_t Field_MID_X;
int32_t Field_MID_Y;
int32_t Field_MID_W;
int32_t Field_MID_H;
int32_t Field_CROP_X;
int32_t Field_CROP_Y;
int32_t Field_CROP_W;
int32_t Field_CROP_H;
int32_t Field_ALPHA;
int32_t Field_ROT;
void Field___init(Field *self) {
    if (!self) return;
}

Field *Field_new(SprExtractor *j2c_outer) {
    Field *self = (Field *)J2C_OBJECT_CALLOC(1, sizeof(Field));
    if (!self) return NULL;
    self->__cls = Field_CLSID;
    self->j2c_outer = j2c_outer;
    Field___init(self);
    return self;
}

