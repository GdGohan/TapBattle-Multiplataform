/* j2c v4: Mod (de OnlineStore.java) */
#ifndef J2C_MOD_H
#define J2C_MOD_H

typedef struct Mod {
    int32_t __cls;
    int32_t id;
    bool replace;
    const char * name;
    const char * description;
    const char * price;
    const char * thumb;
    const char * img1;
    const char * img2;
    const char * img3;
    int32_t cropX;
    int32_t cropY;
    int32_t cropSize;
    const char * pac1;
    const char * pac2;
    const char * pac3;
} Mod;


void Mod___init(Mod *self);
Mod *Mod_new(void);
#endif
