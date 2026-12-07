/* j2c v4: MusicPlayerActivity_anon1 */
#include "j2c_all.h"

void MusicPlayerActivity_anon1___init(MusicPlayerActivity_anon1 *self) {
    if (!self) return;
}

MusicPlayerActivity_anon1 *MusicPlayerActivity_anon1_new(MusicPlayerActivity *j2c_outer) {
    MusicPlayerActivity_anon1 *self = (MusicPlayerActivity_anon1 *)J2C_OBJECT_CALLOC(1, sizeof(MusicPlayerActivity_anon1));
    if (!self) return NULL;
    self->__cls = MusicPlayerActivity_anon1_CLSID;
    self->j2c_outer = j2c_outer;
    MusicPlayerActivity_anon1___init(self);
    return self;
}

/* completo: 0 TODO */
void MusicPlayerActivity_anon1_run(MusicPlayerActivity_anon1 *self) {
    MusicPlayerActivity_updateSeekBar(self->j2c_outer);
}

