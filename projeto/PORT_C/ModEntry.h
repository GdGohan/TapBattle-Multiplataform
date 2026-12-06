/* j2c v4: ModEntry (de ModLoader.java) */
#ifndef J2C_MODENTRY_H
#define J2C_MODENTRY_H

typedef struct ModEntry {
    int32_t __cls;
    const char * id;
    const char * name;
    const char * author;
    const char * desc;
    File * dir;
    File * icon;
} ModEntry;


void ModEntry___init(ModEntry *self);
ModEntry *ModEntry_new(void);
#endif
