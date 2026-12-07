/* j2c v4: Text00Builder */
#include "j2c_all.h"

void Text00Builder___init(Text00Builder *self) {
    if (!self) return;
}

Text00Builder *Text00Builder_new(void) {
    Text00Builder *self = (Text00Builder *)J2C_OBJECT_CALLOC(1, sizeof(Text00Builder));
    if (!self) return NULL;
    self->__cls = Text00Builder_CLSID;
    Text00Builder___init(self);
    return self;
}

/* completo: 0 TODO */
int8_t * Text00Builder_build__0(File * txtFile) {
    return BinBuilder_build__0(txtFile);
}

/* completo: 0 TODO */
int8_t * Text00Builder_build__1(const char * content) {
    return BinBuilder_build__2(content);
}

