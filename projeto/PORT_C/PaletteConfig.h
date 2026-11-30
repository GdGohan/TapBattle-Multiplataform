/* j2c v4: PaletteConfig (de IndexedImageHelper.java) */
#ifndef J2C_PALETTECONFIG_H
#define J2C_PALETTECONFIG_H

typedef struct PaletteConfig {
    int32_t __cls;
    bool useGlobal;
    J2CList * excluded;
} PaletteConfig;


void PaletteConfig___init(PaletteConfig *self);
PaletteConfig *PaletteConfig_new(void);
#endif
