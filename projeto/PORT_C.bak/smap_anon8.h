/* j2c v4: smap_anon8 (de smap.java) */
#ifndef J2C_SMAP_ANON8_H
#define J2C_SMAP_ANON8_H

typedef struct smap_anon8 {
    int32_t __cls;
    smap *j2c_outer;
} smap_anon8;


void smap_anon8___init(smap_anon8 *self);
smap_anon8 *smap_anon8_new(smap *j2c_outer);
void smap_anon8_onClick(smap_anon8 *self, View * view);
#endif
