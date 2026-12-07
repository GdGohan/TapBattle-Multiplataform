/* j2c v4: PortMenu_anon6 */
#include "j2c_all.h"

void PortMenu_anon6___init(PortMenu_anon6 *self) {
    if (!self) return;
}

PortMenu_anon6 *PortMenu_anon6_new(void) {
    PortMenu_anon6 *self = (PortMenu_anon6 *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu_anon6));
    if (!self) return NULL;
    self->__cls = PortMenu_anon6_CLSID;
    PortMenu_anon6___init(self);
    return self;
}

/* completo: 0 TODO */
void PortMenu_anon6_onProgressChanged(PortMenu_anon6 *self, SeekBar * bar, int32_t progress, bool fromUser) {
    MediaPlayer * mp = SoundEffect_getInstance()->mp;
    if (((fromUser && (mp != NULL)) && (PortMenu_playing != NULL))) {
        MediaPlayer_seekTo(mp, progress);
    }
}

/* completo: 0 TODO */
void PortMenu_anon6_onStartTrackingTouch(PortMenu_anon6 *self, SeekBar * bar) {
}

/* completo: 0 TODO */
void PortMenu_anon6_onStopTrackingTouch(PortMenu_anon6 *self, SeekBar * bar) {
}

