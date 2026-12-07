/* j2c v4: PacBuilder_anon2 */
#include "j2c_all.h"

void PacBuilder_anon2___init(PacBuilder_anon2 *self) {
    if (!self) return;
}

PacBuilder_anon2 *PacBuilder_anon2_new(const char * * j2c_cap_errorHolder) {
    PacBuilder_anon2 *self = (PacBuilder_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(PacBuilder_anon2));
    if (!self) return NULL;
    self->__cls = PacBuilder_anon2_CLSID;
    self->errorHolder = j2c_cap_errorHolder;
    PacBuilder_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void PacBuilder_anon2_onBuildStart(PacBuilder_anon2 *self, const char * p, int32_t idx, int32_t t) {
}

/* completo: 0 TODO */
void PacBuilder_anon2_onSegmentPacked(PacBuilder_anon2 *self, const char * p, int32_t idx, const char * f, int32_t s) {
}

/* completo: 0 TODO */
void PacBuilder_anon2_onBuildDone(PacBuilder_anon2 *self, const char * p) {
}

/* completo: 0 TODO */
void PacBuilder_anon2_onError(PacBuilder_anon2 *self, const char * e) {
    (self->errorHolder[0] = J2C_strkeep(e));
}

