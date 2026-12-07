/* j2c v4: Token */
#include "j2c_all.h"

void Token___init(Token *self) {
    if (!self) return;
}

Token *Token_new(void) {
    Token *self = (Token *)J2C_OBJECT_CALLOC(1, sizeof(Token));
    if (!self) return NULL;
    self->__cls = Token_CLSID;
    Token___init(self);
    return self;
}

