/* j2c v4: Text00Extractor (de Text00Extractor.java) */
#ifndef J2C_TEXT00EXTRACTOR_H
#define J2C_TEXT00EXTRACTOR_H

typedef struct Text00Extractor {
    int32_t __cls;
} Text00Extractor;


void Text00Extractor___init(Text00Extractor *self);
Text00Extractor *Text00Extractor_new(void);
void Text00Extractor_process(const char * packName, const char * index, int8_t * src, int32_t dataPos, int32_t dataSize, File * outDir);
#endif
