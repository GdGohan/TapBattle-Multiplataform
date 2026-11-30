/* j2c v4: id */
#include "j2c_all.h"

int32_t id_button1;
int32_t id_edittext1;
int32_t id_imageview1;
int32_t id_linear1;
int32_t id_linear2;
int32_t id_linear3;
int32_t id_listview1;
int32_t id_spinner1;
int32_t id_switch1;
int32_t id_textview1;
int32_t id_textview2;
void id___init(id *self) {
    if (!self) return;
}

id *id_new(void) {
    id *self = (id *)J2C_OBJECT_CALLOC(1, sizeof(id));
    if (!self) return NULL;
    self->__cls = id_CLSID;
    id___init(self);
    return self;
}

void id__clinit(void) {
    id_button1 = 2130903040;
    id_edittext1 = 2130903041;
    id_imageview1 = 2130903042;
    id_linear1 = 2130903043;
    id_linear2 = 2130903044;
    id_linear3 = 2130903045;
    id_listview1 = 2130903046;
    id_spinner1 = 2130903047;
    id_switch1 = 2130903048;
    id_textview1 = 2130903049;
    id_textview2 = 2130903050;
}

