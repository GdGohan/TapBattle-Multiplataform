/* j2c v4: smap_anon1 (de smap.java) */
#ifndef J2C_SMAP_ANON1_H
#define J2C_SMAP_ANON1_H

typedef struct smap_anon1 {
    int32_t __cls;
    smap *j2c_outer;
} smap_anon1;


void smap_anon1___init(smap_anon1 *self);
smap_anon1 *smap_anon1_new(smap *j2c_outer);
void smap_anon1_onClick(smap_anon1 *self, View * view);
#endif
