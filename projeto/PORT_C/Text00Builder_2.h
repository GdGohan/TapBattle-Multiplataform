/* j2c v4: Text00Builder (de Text00Builder.java) */
#ifndef J2C_TEXT00BUILDER_2_H
#define J2C_TEXT00BUILDER_2_H

typedef struct Text00Builder_2 {
    int32_t __cls;
} Text00Builder_2;

extern int32_t Text00Builder_2_IO_BUFFER;
extern Pattern * Text00Builder_2_COL_PATTERN;
extern Pattern * Text00Builder_2_ROW_PATTERN;
extern Pattern * Text00Builder_2_TEXT_PATTERN;

void Text00Builder_2___init(Text00Builder_2 *self);
Text00Builder_2 *Text00Builder_2_new(void);
int8_t * Text00Builder_2_build__0(File * txtFile);
int8_t * Text00Builder_2_build__1(const char * content);
int32_t Text00Builder_2_extractInt(const char * src, Pattern * p);
const char * Text00Builder_2_unescapeQuotes(const char * s);
const char * Text00Builder_2_readFastText(File * f);
void Text00Builder_2_writeShortLE(OutputStream * os, int32_t v);
void Text00Builder_2_writeIntLE(OutputStream * os, int32_t v);
void Text00Builder_2__clinit(void);
#endif
