/* j2c v4: Text00Extractor */
#include "j2c_all.h"

void Text00Extractor___init(Text00Extractor *self) {
    if (!self) return;
}

Text00Extractor *Text00Extractor_new(void) {
    Text00Extractor *self = (Text00Extractor *)J2C_OBJECT_CALLOC(1, sizeof(Text00Extractor));
    if (!self) return NULL;
    self->__cls = Text00Extractor_CLSID;
    Text00Extractor___init(self);
    return self;
}

/* completo: 0 TODO */
void Text00Extractor_process(const char * packName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir) {
    BinExtractor_process(packName, index, src, dataPos, dataSize, 3, outDir);
}

