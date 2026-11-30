/* j2c v4: MusicItemClickListener */
#include "j2c_all.h"

void MusicItemClickListener___init(MusicItemClickListener *self) {
    if (!self) return;
}

MusicItemClickListener *MusicItemClickListener_new(MusicPlayerActivity *j2c_outer) {
    MusicItemClickListener *self = (MusicItemClickListener *)J2C_OBJECT_CALLOC(1, sizeof(MusicItemClickListener));
    if (!self) return NULL;
    self->__cls = MusicItemClickListener_CLSID;
    self->j2c_outer = j2c_outer;
    MusicItemClickListener___init(self);
    return self;
}

/* parcial: 2 TODO */
void MusicItemClickListener_onItemClick(MusicItemClickListener *self, AdapterView * parent, View * view, int32_t position, int64_t id) {
    File * selectedFile = self->j2c_outer->musicFiles[position];
    if (((self->j2c_outer->isPlaying && (self->j2c_outer->currentFile != NULL)) && J2C_TODO("API externa sem esse metodo", "File.equals"))) {
        {
        MediaPlayer_pause(self->j2c_outer->mediaPlayer);
        (self->j2c_outer->isPlaying = false);
        return;
        }
    }
    if (((self->j2c_outer->mediaPlayer != NULL) && self->j2c_outer->isPlaying)) {
        {
        MediaPlayer_stop(self->j2c_outer->mediaPlayer);
        MediaPlayer_release(self->j2c_outer->mediaPlayer);
        }
    }
    (self->j2c_outer->currentFile = selectedFile);
    (self->j2c_outer->mediaPlayer = MediaPlayer_create(J2C_TODO("metodo desconhecido", "getApplicationContext"), Uri_fromFile(self->j2c_outer->currentFile)));
    MediaPlayer_setLooping(self->j2c_outer->mediaPlayer, true);
    MediaPlayer_start(self->j2c_outer->mediaPlayer);
    (self->j2c_outer->isPlaying = true);
    SeekBar_setMax(self->j2c_outer->seekBar, MediaPlayer_getDuration(self->j2c_outer->mediaPlayer));
    MusicPlayerActivity_updateSeekBar(self->j2c_outer);
}

