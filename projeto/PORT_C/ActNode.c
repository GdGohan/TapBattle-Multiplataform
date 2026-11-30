/* j2c v4: ActNode */
#include "j2c_all.h"

void ActNode___init(ActNode *self) {
    if (!self) return;
}

ActNode *ActNode_new(void) {
    ActNode *self = (ActNode *)J2C_OBJECT_CALLOC(1, sizeof(ActNode));
    if (!self) return NULL;
    self->__cls = ActNode_CLSID;
    self->linkFlags = J2C_NEWARR(int32_t, 13);
    self->optData = J2C_NEWARR(int32_t, 4);
    self->jd = J2C_NEWARR(int32_t, 7);
    self->hits = J2C_NEWARR(int32_t, 50);
    self->jl = J2C_NEWARR(int32_t, 24);
    self->jt = J2C_NEWARR(ActNode *, 13);
    ActNode___init(self);
    return self;
}

