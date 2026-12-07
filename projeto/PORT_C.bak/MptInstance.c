/* j2c v4: MptInstance */
#include "j2c_all.h"

void MptInstance___init(MptInstance *self, AnoInstance * parent, int32_t index) {
    if (!self) return;
    (self->parent = parent);
    (self->index = index);
}

MptInstance *MptInstance_new(AnoInstance * parent, int32_t index) {
    MptInstance *self = (MptInstance *)J2C_OBJECT_CALLOC(1, sizeof(MptInstance));
    if (!self) return NULL;
    self->__cls = MptInstance_CLSID;
    self->move = MoveData_new();
    self->hits = J2CList_new();
    self->opt = OptData_new();
    self->raz = RazData_new();
    MptInstance___init(self, parent, index);
    return self;
}

/* completo: 0 TODO */
void MptInstance_setTime(MptInstance *self, int32_t t) {
    (self->hasTime = true);
    (self->time = t);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setImg(MptInstance *self, int32_t img) {
    (self->img = img);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setMid(MptInstance *self, int32_t x, int32_t y) {
    (self->hasMid = true);
    (self->midX = x);
    (self->midY = y);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setWactFlag(MptInstance *self, int32_t flag) {
    (self->hasWact = true);
    (self->wactFlag = flag);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setSe(MptInstance *self, int32_t v) {
    (self->hasSe = true);
    (self->se = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setMoveXSpeed(MptInstance *self, int32_t v) {
    (self->move->hasXSpeed = true);
    (self->move->xSpeed = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setMoveYSpeed(MptInstance *self, int32_t v) {
    (self->move->hasYSpeed = true);
    (self->move->ySpeed = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setMoveXAccel(MptInstance *self, int32_t v) {
    (self->move->hasXAccel = true);
    (self->move->xAccel = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setMoveYAccel(MptInstance *self, int32_t v) {
    (self->move->hasYAccel = true);
    (self->move->yAccel = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_addHit(MptInstance *self, int32_t flagBase, int32_t x, int32_t y, int32_t w, int32_t h, bool forceFull) {
    HitData * d = HitData_new();
    (d->flagBase = flagBase);
    (d->x = x);
    (d->y = y);
    (d->w = w);
    (d->h = h);
    (d->forceFull = forceFull);
    J2CList_add(self->hits, (void *)(d));
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setOpt(MptInstance *self, int32_t flag, int32_t b0, int32_t b1, int32_t b2, int32_t b3) {
    (self->opt->used = true);
    (self->opt->flag = flag);
    (self->opt->data[0] = b0);
    (self->opt->data[1] = b1);
    (self->opt->data[2] = b2);
    (self->opt->data[3] = b3);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_setRaz(MptInstance *self, int32_t rot, int32_t alpha, int32_t xzoom, int32_t yzoom) {
    (self->raz->used = true);
    (self->raz->rot = rot);
    (self->raz->alpha = alpha);
    (self->raz->xzoom = xzoom);
    (self->raz->yzoom = yzoom);
    (self->used = true);
}

