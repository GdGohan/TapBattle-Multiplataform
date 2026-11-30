/* j2c v4: Entry */
#include "j2c_all.h"

void Entry___init(Entry *self, const char * key, const char * label, const char * extra) {
    if (!self) return;
    (self->key = J2C_strkeep(key));
    (self->label = J2C_strkeep(label));
    (self->extra = J2C_strkeep(extra));
}

Entry *Entry_new(const char * key, const char * label, const char * extra) {
    Entry *self = (Entry *)J2C_OBJECT_CALLOC(1, sizeof(Entry));
    if (!self) return NULL;
    self->__cls = Entry_CLSID;
    Entry___init(self, key, label, extra);
    return self;
}

