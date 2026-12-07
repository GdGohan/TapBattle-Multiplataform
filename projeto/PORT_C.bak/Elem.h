/* j2c v4: Elem (de NewMenu.java) */
#ifndef J2C_ELEM_H
#define J2C_ELEM_H

typedef struct Elem {
    int32_t __cls;
    const char * name;
    const char * type;
    const char * file;
    const char * dir;
    const char * text;
    const char * action;
    const char * layer;
    const char * align;
    const char * valign;
    const char * fit;
    const char * font;
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    int32_t size;
    int32_t color;
    int32_t outline;
    int32_t outlineW;
    int32_t alpha;
    int32_t pad;
    bool bold;
    Entry_2 * img;
    Entry_2 * cur;
    Entry_2 * prev;
    int32_t curId;
    AndroidGLTexture * txt;
    const char * txtKey;
    int32_t txtW;
    int32_t txtH;
    int32_t txtPad;
    int32_t action_code;
    const char * ref;
    int32_t group;
    int32_t actor;
    int32_t act;
    int32_t atx;
    int32_t aty;
    int32_t link;
    int32_t lano;
    int32_t z;
    const char * prioRaw;
    bool hasPrio;
    int32_t prioKey;
    TCB * anoTcb;
    int32_t anoGroup;
    int32_t anoPac;
    int32_t anoAno;
    const char * repeat;
    float scrollx;
    float scrolly;
    float parax;
    float paray;
    float startx;
    float starty;
    float parCur;
    bool parInit;
    int32_t pdx;
    int32_t pdy;
    int32_t sx;
    int32_t sy;
    bool hasX;
    bool hasY;
    bool pvisible;
    bool noFallback;
} Elem;


void Elem___init(Elem *self);
Elem *Elem_new(void);
void Elem_collect(Elem *self, J2CList * out);
void Elem_dispose(Elem *self, GL10 * gl);
#endif
