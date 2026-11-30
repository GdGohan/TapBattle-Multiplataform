/* j2c v4: smap_anon6 (de smap.java) */
#ifndef J2C_SMAP_ANON6_H
#define J2C_SMAP_ANON6_H

typedef struct smap_anon6 {
    int32_t __cls;
    smap *j2c_outer;
} smap_anon6;


void smap_anon6___init(smap_anon6 *self);
smap_anon6 *smap_anon6_new(smap *j2c_outer);
void smap_anon6_onClick(smap_anon6 *self, View * view);
#endif
