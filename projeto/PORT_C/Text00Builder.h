/* j2c v4: Text00Builder (de Text00Builder.java) */
#ifndef J2C_TEXT00BUILDER_H
#define J2C_TEXT00BUILDER_H

typedef struct Text00Builder {
    int32_t __cls;
} Text00Builder;


void Text00Builder___init(Text00Builder *self);
Text00Builder *Text00Builder_new(void);
int8_t * Text00Builder_build__0(File * txtFile);
int8_t * Text00Builder_build__1(const char * content);
#endif
