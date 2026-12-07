/* j2c v4: smap_anon4 (de smap.java) */
#ifndef J2C_SMAP_ANON4_H
#define J2C_SMAP_ANON4_H

typedef struct smap_anon4 {
    int32_t __cls;
    smap *j2c_outer;
} smap_anon4;


void smap_anon4___init(smap_anon4 *self);
smap_anon4 *smap_anon4_new(smap *j2c_outer);
void smap_anon4_onClick(smap_anon4 *self, View * view);
#endif
