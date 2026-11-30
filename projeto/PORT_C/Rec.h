/* j2c v4: Rec (de NewMenu.java) */
#ifndef J2C_REC_H
#define J2C_REC_H

typedef struct Rec {
    int32_t __cls;
    Elem * p;
    int32_t ax;
    int32_t ay;
    int32_t zx;
    int32_t zy;
    int32_t zeroOff;
} Rec;


void Rec___init(Rec *self);
Rec *Rec_new(void);
#endif
