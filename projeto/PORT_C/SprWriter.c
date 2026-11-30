/* j2c v4: SprWriter */
#include "j2c_all.h"

void SprWriter___init(SprWriter *self, Writer * w) {
    if (!self) return;
    (self->out = (J2C_isinst((const void *)(w), (int32_t)(0)) ? ((BufferedWriter *)(w)) : BufferedWriter_newFileWriter(w)));
}

SprWriter *SprWriter_new(Writer * w) {
    SprWriter *self = (SprWriter *)J2C_OBJECT_CALLOC(1, sizeof(SprWriter));
    if (!self) return NULL;
    self->__cls = SprWriter_CLSID;
    SprWriter___init(self, w);
    return self;
}

/* completo: 0 TODO */
void SprWriter_writeLine(SprWriter *self, const char * s) {
    BufferedWriter_write(self->out, s);
    BufferedWriter_newLine(self->out);
}

/* completo: 0 TODO */
void SprWriter_close(SprWriter *self) {
    BufferedWriter_close(self->out);
}

