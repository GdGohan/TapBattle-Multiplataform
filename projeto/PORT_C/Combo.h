/* j2c v4: Combo (de ComboEngine.java) */
#ifndef J2C_COMBO_H
#define J2C_COMBO_H

typedef struct Combo {
    int32_t __cls;
    const char * name;
    Token * * seq;
    int32_t ano;
    int32_t type;
    int32_t window;
    int32_t air;
    int32_t when;
    int32_t * from;
    int32_t cost;
    int32_t maxDist;
    bool noFlash;
    int32_t priority;
    const char * source;
} Combo;


void Combo___init(Combo *self);
Combo *Combo_new(void);
#endif
