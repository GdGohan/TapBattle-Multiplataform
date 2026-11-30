/* j2c v4: smap_anon12 (de smap.java) */
#ifndef J2C_SMAP_ANON12_H
#define J2C_SMAP_ANON12_H

typedef struct smap_anon12 {
    int32_t __cls;
    smap *j2c_outer;
} smap_anon12;


void smap_anon12___init(smap_anon12 *self);
smap_anon12 *smap_anon12_new(smap *j2c_outer);
void smap_anon12_onProgressChanged(smap_anon12 *self, SeekBar * seekBar, int32_t i, bool z);
void smap_anon12_onStartTrackingTouch(smap_anon12 *self, SeekBar * seekBar);
void smap_anon12_onStopTrackingTouch(smap_anon12 *self, SeekBar * seekBar);
#endif
