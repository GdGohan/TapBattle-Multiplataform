/* j2c v4: ListPicker */
#include "j2c_all.h"

void ListPicker___init(ListPicker *self) {
    if (!self) return;
}

ListPicker *ListPicker_new(void) {
    ListPicker *self = (ListPicker *)J2C_OBJECT_CALLOC(1, sizeof(ListPicker));
    if (!self) return NULL;
    self->__cls = ListPicker_CLSID;
    ListPicker___init(self);
    return self;
}

/* completo: 0 TODO */
bool ListPicker_show(Context * ctx, const char * title, J2CList * labels, Listener * listener) {
    return Picker_show(Picker_new(ctx, title, labels, listener));
}

