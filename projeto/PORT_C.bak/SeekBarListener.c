/* j2c v4: SeekBarListener */
#include "j2c_all.h"

void SeekBarListener___init(SeekBarListener *self) {
    if (!self) return;
}

SeekBarListener *SeekBarListener_new(MusicPlayerActivity *j2c_outer) {
    SeekBarListener *self = (SeekBarListener *)J2C_OBJECT_CALLOC(1, sizeof(SeekBarListener));
    if (!self) return NULL;
    self->__cls = SeekBarListener_CLSID;
    self->j2c_outer = j2c_outer;
    SeekBarListener___init(self);
    return self;
}

/* completo: 0 TODO */
void SeekBarListener_onProgressChanged(SeekBarListener *self, SeekBar * seekBar, int32_t progress, bool fromUser) {
    if ((fromUser && (self->j2c_outer->mediaPlayer != NULL))) {
        {
        MediaPlayer_seekTo(self->j2c_outer->mediaPlayer, progress);
        }
    }
}

/* completo: 0 TODO */
void SeekBarListener_onStartTrackingTouch(SeekBarListener *self, SeekBar * seekBar) {
}

/* completo: 0 TODO */
void SeekBarListener_onStopTrackingTouch(SeekBarListener *self, SeekBar * seekBar) {
}

