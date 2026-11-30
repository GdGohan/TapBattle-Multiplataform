/* j2c v4: SprWriter (de SprExtractor.java) */
#ifndef J2C_SPRWRITER_H
#define J2C_SPRWRITER_H

typedef struct SprWriter {
    int32_t __cls;
    BufferedWriter * out;
} SprWriter;


void SprWriter___init(SprWriter *self, Writer * w);
SprWriter *SprWriter_new(Writer * w);
void SprWriter_writeLine(SprWriter *self, const char * s);
void SprWriter_close(SprWriter *self);
#endif
