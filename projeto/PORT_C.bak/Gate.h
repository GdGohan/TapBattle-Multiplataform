/* j2c v4: Gate (de MenuKit.java) */
#ifndef J2C_GATE_H
#define J2C_GATE_H

typedef struct Gate {
    int32_t __cls;
    bool busy;
} Gate;


void Gate___init(Gate *self);
Gate *Gate_new(void);
void Gate_begin(Gate *self);
void Gate_end(Gate *self);
bool Gate_isBusy(Gate *self);
void Gate_await(Gate *self);
#endif
