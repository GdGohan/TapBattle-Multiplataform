/* j2c v4: smap_anon3 (de smap.java) */
#ifndef J2C_SMAP_ANON3_H
#define J2C_SMAP_ANON3_H

typedef struct smap_anon3 {
    int32_t __cls;
    smap *j2c_outer;
} smap_anon3;


void smap_anon3___init(smap_anon3 *self);
smap_anon3 *smap_anon3_new(smap *j2c_outer);
void smap_anon3_onClick(smap_anon3 *self, View * view);
#endif
