/* j2c v4: TeamMode_anon2 */
#include "j2c_all.h"

void TeamMode_anon2___init(TeamMode_anon2 *self) {
    if (!self) return;
}

TeamMode_anon2 *TeamMode_anon2_new(int32_t j2c_cap_nn) {
    TeamMode_anon2 *self = (TeamMode_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(TeamMode_anon2));
    if (!self) return NULL;
    self->__cls = TeamMode_anon2_CLSID;
    self->nn = j2c_cap_nn;
    TeamMode_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void TeamMode_anon2_run(TeamMode_anon2 *self) {
    (TeamMode_size = self->nn);
    ExtraModes_done();
}

