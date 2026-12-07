/* j2c v4: Trig (de StoryBattle.java) */
#ifndef J2C_TRIG_H
#define J2C_TRIG_H

typedef struct Trig {
    int32_t __cls;
    int32_t type;
    int32_t op;
    int32_t value;
    int32_t start;
    int32_t count;
    bool cpu;
    bool fired;
} Trig;


void Trig___init(Trig *self);
Trig *Trig_new(void);
#endif
