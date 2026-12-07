/* j2c v4: ObjReq */
#include "j2c_all.h"

void ObjReq___init(ObjReq *self) {
    if (!self) return;
}

ObjReq *ObjReq_new(void) {
    ObjReq *self = (ObjReq *)J2C_OBJECT_CALLOC(1, sizeof(ObjReq));
    if (!self) return NULL;
    self->__cls = ObjReq_CLSID;
    self->LinkData = J2C_NEWARR(int32_t, 13);
    self->OptData = J2C_NEWARR(int32_t, 4);
    self->Work = J2C_NEWARR(int32_t, 7);
    self->pooled = true;
    self->hit = J2C_NEWARR(int32_t, 50);
    self->iSpriteStatus = J2C_NEWARR(int32_t, 24);
    self->lnk = J2C_NEWARR(ObjReq *, 13);
    self->valueAnchorX = INT32_MIN;
    ObjReq___init(self);
    return self;
}

