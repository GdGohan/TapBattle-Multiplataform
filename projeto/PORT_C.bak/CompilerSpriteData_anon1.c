/* j2c v4: CompilerSpriteData_anon1 */
#include "j2c_all.h"

void CompilerSpriteData_anon1___init(CompilerSpriteData_anon1 *self) {
    if (!self) return;
}

CompilerSpriteData_anon1 *CompilerSpriteData_anon1_new(CompilerSpriteData *j2c_outer) {
    CompilerSpriteData_anon1 *self = (CompilerSpriteData_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(CompilerSpriteData_anon1));
    if (!self) return NULL;
    self->__cls = CompilerSpriteData_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    CompilerSpriteData_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
int32_t CompilerSpriteData_anon1_compare(CompilerSpriteData_anon1 *self, File * a, File * b) {
    return Str_compareTo(File_getName(a), File_getName(b));
}

