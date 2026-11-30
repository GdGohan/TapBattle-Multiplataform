/* j2c v4: Vars */
#include "j2c_all.h"

void Vars___init__0(Vars *self) {
    if (!self) return;
    (self->values = J2C_NEWARR(void *, 255));
    (self->pos = 0);
}

Vars *Vars_new__0(void) {
    Vars *self = (Vars *)J2C_OBJECT_CALLOC(1, sizeof(Vars));
    if (!self) return NULL;
    self->__cls = Vars_CLSID;
    Vars___init__0(self);
    return self;
}

void Vars___init__1(Vars *self, int8_t b) {
    if (!self) return;
    J2C_TODO("this(...)");
}

Vars *Vars_new__1(int8_t b) {
    Vars *self = (Vars *)J2C_OBJECT_CALLOC(1, sizeof(Vars));
    if (!self) return NULL;
    self->__cls = Vars_CLSID;
    Vars___init__1(self, b);
    return self;
}

/* completo: 0 TODO */
Vars * Vars_add(Vars *self, void * obj) {
    (self->values[(self->pos++)] = obj);
    return self;
}

/* parcial: 1 TODO */
Vars * Vars_addShort(Vars *self, int16_t s) {
    (self->values[(self->pos++)] = J2C_TODO("Java boxed static API", "Short.valueOf"));
    return self;
}

/* parcial: 1 TODO */
Vars * Vars_addInt(Vars *self, int32_t i) {
    (self->values[(self->pos++)] = J2C_TODO("Java boxed static API", "Integer.valueOf"));
    return self;
}

