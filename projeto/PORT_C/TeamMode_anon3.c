/* j2c v4: TeamMode_anon3 */
#include "j2c_all.h"

void TeamMode_anon3___init(TeamMode_anon3 *self) {
    if (!self) return;
}

TeamMode_anon3 *TeamMode_anon3_new(void) {
    TeamMode_anon3 *self = (TeamMode_anon3 *)J2C_OBJECT_CALLOC(1, sizeof(TeamMode_anon3));
    if (!self) return NULL;
    self->__cls = TeamMode_anon3_CLSID;
    TeamMode_anon3___init(self);
    return self;
}

/* completo: 0 TODO */
void TeamMode_anon3_run(TeamMode_anon3 *self) {
    (TeamMode_size = 1);
    ExtraModes_cancel();
}

