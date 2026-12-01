/* j2c v4: MptInstance_2 */
#include "j2c_all.h"

void MptInstance_2___init(MptInstance_2 *self, AnoInstance * parent, int32_t index) {
    if (!self) return;
    (self->parent = parent);
    (self->index = index);
}

MptInstance_2 *MptInstance_2_new(AnoInstance * parent, int32_t index) {
    MptInstance_2 *self = (MptInstance_2 *)J2C_OBJECT_CALLOC(1, sizeof(MptInstance_2));
    if (!self) return NULL;
    self->__cls = MptInstance_2_CLSID;
    self->move = MoveData_2_new();
    self->hits = J2CList_new();
    self->opt = OptData_2_new();
    self->raz = RazData_2_new();
    MptInstance_2___init(self, parent, index);
    return self;
}

/* completo: 0 TODO */
void MptInstance_2_setTime(MptInstance_2 *self, int32_t t) {
    (self->hasTime = true);
    (self->time = t);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_setImg(MptInstance_2 *self, int32_t img) {
    (self->img = img);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_setMid(MptInstance_2 *self, int32_t x, int32_t y) {
    (self->hasMid = true);
    (self->midX = x);
    (self->midY = y);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_setWactFlag(MptInstance_2 *self, int32_t flag) {
    (self->hasWact = true);
    (self->wactFlag = flag);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_setSe(MptInstance_2 *self, int32_t v) {
    (self->hasSe = true);
    (self->se = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_setMoveXSpeed(MptInstance_2 *self, int32_t v) {
    (self->move->hasXSpeed = true);
    (self->move->xSpeed = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_setMoveYSpeed(MptInstance_2 *self, int32_t v) {
    (self->move->hasYSpeed = true);
    (self->move->ySpeed = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_setMoveXAccel(MptInstance_2 *self, int32_t v) {
    (self->move->hasXAccel = true);
    (self->move->xAccel = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_setMoveYAccel(MptInstance_2 *self, int32_t v) {
    (self->move->hasYAccel = true);
    (self->move->yAccel = v);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_addHit(MptInstance_2 *self, int32_t flagBase, int32_t x, int32_t y, int32_t w, int32_t h, bool forceFull) {
    HitData_2 * d = HitData_2_new();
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
void MptInstance_2_setOpt(MptInstance_2 *self, int32_t flag, int32_t b0, int32_t b1, int32_t b2, int32_t b3) {
    (self->opt->used = true);
    (self->opt->flag = flag);
    (self->opt->data[0] = b0);
    (self->opt->data[1] = b1);
    (self->opt->data[2] = b2);
    (self->opt->data[3] = b3);
    (self->used = true);
}

/* completo: 0 TODO */
void MptInstance_2_setRaz(MptInstance_2 *self, int32_t rot, int32_t alpha, int32_t xzoom, int32_t yzoom) {
    (self->raz->used = true);
    (self->raz->rot = rot);
    (self->raz->alpha = alpha);
    (self->raz->xzoom = xzoom);
    (self->raz->yzoom = yzoom);
    (self->used = true);
}

