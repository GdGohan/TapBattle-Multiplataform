/* j2c v4: HelpFolder */
#include "j2c_all.h"

const char * HelpFolder_NAME;
void HelpFolder___init(HelpFolder *self) {
    if (!self) return;
}

HelpFolder *HelpFolder_new(void) {
    HelpFolder *self = (HelpFolder *)J2C_OBJECT_CALLOC(1, sizeof(HelpFolder));
    if (!self) return NULL;
    self->__cls = HelpFolder_CLSID;
    HelpFolder___init(self);
    return self;
}

/* completo: 0 TODO */
bool HelpFolder_isHelp(File * dir) {
    return ((dir != NULL) && Str_eqIC(HelpFolder_NAME, File_getName(dir)));
}

/* completo: 0 TODO */
void HelpFolder_garantir(File * root) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((root == NULL)) {
        return;
    }
    File * h = File_new2(root, HelpFolder_NAME);
    if ((!File_exists(h))) {
        File_mkdirs(h);
    }
}

void HelpFolder__clinit(void) {
    HelpFolder_NAME = "#HELP";
}

