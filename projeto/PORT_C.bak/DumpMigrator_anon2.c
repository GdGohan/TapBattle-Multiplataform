/* j2c v4: DumpMigrator_anon2 */
#include "j2c_all.h"

void DumpMigrator_anon2___init(DumpMigrator_anon2 *self) {
    if (!self) return;
}

DumpMigrator_anon2 *DumpMigrator_anon2_new(void) {
    DumpMigrator_anon2 *self = (DumpMigrator_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(DumpMigrator_anon2));
    if (!self) return NULL;
    self->__cls = DumpMigrator_anon2_CLSID;
    DumpMigrator_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t DumpMigrator_anon2_compare(DumpMigrator_anon2 *self, File * a, File * b) {
    return Str_compareTo(File_getName(a), File_getName(b));
}

