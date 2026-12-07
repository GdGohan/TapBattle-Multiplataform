/* j2c v4: Slide (de ExtraModes.java) */
#ifndef J2C_SLIDE_H
#define J2C_SLIDE_H

typedef struct Slide {
    int32_t __cls;
    const char * image;
    const char * video;
    const char * text;
    const char * character;
    const char * name;
    const char * side;
    int32_t time;
    float * target;
    bool tap;
} Slide;


void Slide___init(Slide *self);
Slide *Slide_new(void);
#endif
