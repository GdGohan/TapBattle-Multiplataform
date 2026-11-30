/* j2c v4: DumpMigrator_anon1 */
#include "j2c_all.h"

void DumpMigrator_anon1___init(DumpMigrator_anon1 *self) {
    if (!self) return;
}

DumpMigrator_anon1 *DumpMigrator_anon1_new(void) {
    DumpMigrator_anon1 *self = (DumpMigrator_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(DumpMigrator_anon1));
    if (!self) return NULL;
    self->__cls = DumpMigrator_anon1_CLSID;
    DumpMigrator_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t DumpMigrator_anon1_compare(DumpMigrator_anon1 *self, File * a, File * b) {
    return Str_compareTo(File_getName(a), File_getName(b));
}

