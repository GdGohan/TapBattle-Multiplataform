/* j2c v4: smap_anon12 */
#include "j2c_all.h"

void smap_anon12___init(smap_anon12 *self) {
    if (!self) return;
}

smap_anon12 *smap_anon12_new(smap *j2c_outer) {
    smap_anon12 *self = (smap_anon12 *)J2C_OBJECT_CALLOC(1, sizeof(smap_anon12));
    if (!self) return NULL;
    self->__cls = smap_anon12_CLSID;
    self->j2c_outer = j2c_outer;
    smap_anon12___init(self);
    return self;
}

/* completo: 0 TODO */
void smap_anon12_onProgressChanged(smap_anon12 *self, SeekBar * seekBar, int32_t i, bool z) {
}

/* completo: 0 TODO */
void smap_anon12_onStartTrackingTouch(smap_anon12 *self, SeekBar * seekBar) {
}

/* parcial: 1 TODO */
void smap_anon12_onStopTrackingTouch(smap_anon12 *self, SeekBar * seekBar) {
    MediaPlayer_seekTo(self->j2c_outer->mp, J2C_TODO("API externa sem esse metodo", "SeekBar.getProgress"));
}

