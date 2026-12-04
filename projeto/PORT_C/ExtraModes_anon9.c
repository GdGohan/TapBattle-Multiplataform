/* j2c v4: ExtraModes_anon9 */
#include "j2c_all.h"

void ExtraModes_anon9___init(ExtraModes_anon9 *self) {
    if (!self) return;
}

ExtraModes_anon9 *ExtraModes_anon9_new(Event * j2c_cap_e) {
    ExtraModes_anon9 *self = (ExtraModes_anon9 *)J2C_OBJECT_CALLOC(1, sizeof(ExtraModes_anon9));
    if (!self) return NULL;
    self->__cls = ExtraModes_anon9_CLSID;
    self->e = j2c_cap_e;
    ExtraModes_anon9___init(self);
    return self;
}

/* completo: 0 TODO */
void ExtraModes_anon9_run(ExtraModes_anon9 *self) {
<<<<<<< HEAD
    int64_t n = J2C_millis();
    if (((n < self->e->start) || (n > self->e->end))) {
=======
    if ((!ExtraModes_eventAvailable(self->e))) {
>>>>>>> deec5fe (commit)
        return;
    }
    if ((ExtraModes_eventDone(self->e->id) && (!self->e->repeat))) {
        return;
    }
    (ExtraModes_currentEvent = self->e);
    (ExtraModes_mode = ExtraModes_EVENT);
<<<<<<< HEAD
    (ExtraModes_forcedPlayer = self->e->player);
=======
    (ExtraModes_forcedPlayer = ((self->e->player < touhouflowerstap_totalchars) ? self->e->player : (-1)));
>>>>>>> deec5fe (commit)
    ExtraModes_done();
}

