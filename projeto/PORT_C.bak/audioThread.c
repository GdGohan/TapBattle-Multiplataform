/* j2c v4: audioThread */
#include "j2c_all.h"

void audioThread___init(audioThread *self) {
    if (!self) return;
}

audioThread *audioThread_new(SoundEffect *j2c_outer) {
    audioThread *self = (audioThread *)J2C_OBJECT_CALLOC(1, sizeof(audioThread));
    if (!self) return NULL;
    self->__cls = audioThread_CLSID;
    self->j2c_outer = j2c_outer;
    self->_end = false;
    self->_index = (-1);
    audioThread___init(self);
    return self;
}

/* completo: 0 TODO */
void audioThread_End(audioThread *self) {
    (self->_end = true);
}

/* completo: 0 TODO */
int32_t audioThread_findWavDataOffset(audioThread *self, int8_t * data) {
    int32_t pos = 12;
    while (((pos + 8) < J2C_ALEN(data))) {
        {
        const char * chunkId = Str_fromBytesRange(data, pos, 4);
        int32_t chunkSize = ((((data[(pos + 4)] & 0xFF) | ((data[(pos + 5)] & 0xFF) << 8)) | ((data[(pos + 6)] & 0xFF) << 16)) | ((data[(pos + 7)] & 0xFF) << 24));
        if (Str_eq("data", chunkId)) {
            {
            return (pos + 8);
            }
        }
        (pos += (8 + chunkSize));
        }
    }
    return 44;
}

/* completo: 0 TODO */
void audioThread_run(audioThread *self) {
    while (true) {
        {
        bool z = false;
        if ((!self->_end)) {
            {
            if ((self->j2c_outer->audio_status[self->_index] == 1)) {
                {
                SoundEffect_playVoice(self->j2c_outer, self->_index);
                (z = true);
                }
            }
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            Thread_sleep(10);
            if (z) {
                {
                (self->j2c_outer->audio_status[self->_index] = 0);
                }
            }
            }
        } else {
            {
            return;
            }
        }
        }
    }
}

/* completo: 0 TODO */
void audioThread_setData(audioThread *self, int32_t i) {
    (self->_index = i);
}

