/* j2c v4: HelpFolder (de HelpFolder.java) */
#ifndef J2C_HELPFOLDER_H
#define J2C_HELPFOLDER_H

typedef struct HelpFolder {
    int32_t __cls;
} HelpFolder;

extern const char * HelpFolder_NAME;

void HelpFolder___init(HelpFolder *self);
HelpFolder *HelpFolder_new(void);
bool HelpFolder_isHelp(File * dir);
void HelpFolder_garantir(File * root);
void HelpFolder__clinit(void);
#endif
