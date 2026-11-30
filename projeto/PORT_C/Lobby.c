/* j2c v4: Lobby */
#include "j2c_all.h"

void Lobby___init(Lobby *self) {
    if (!self) return;
}

Lobby *Lobby_new(void) {
    Lobby *self = (Lobby *)J2C_OBJECT_CALLOC(1, sizeof(Lobby));
    if (!self) return NULL;
    self->__cls = Lobby_CLSID;
    Lobby___init(self);
    return self;
}

