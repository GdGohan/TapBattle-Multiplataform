/* j2c v4: smap_anon16 (de smap.java) */
#ifndef J2C_SMAP_ANON16_H
#define J2C_SMAP_ANON16_H

typedef struct smap_anon16 {
    int32_t __cls;
    smap *j2c_outer;
} smap_anon16;


void smap_anon16___init(smap_anon16 *self);
smap_anon16 *smap_anon16_new(smap *j2c_outer);
void smap_anon16_onClick(smap_anon16 *self, View * view);
#endif
