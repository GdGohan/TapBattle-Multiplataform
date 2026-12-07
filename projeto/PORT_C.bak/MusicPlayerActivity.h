/* j2c v4: MusicPlayerActivity (de MusicPlayerActivity.java) */
#ifndef J2C_MUSICPLAYERACTIVITY_H
#define J2C_MUSICPLAYERACTIVITY_H

typedef struct MusicPlayerActivity {
    int32_t __cls;
    File * currentFile;
    bool isPlaying;
    LinearLayout * mainLayout;
    MediaPlayer * mediaPlayer;
    File * * musicFiles;
    SeekBar * seekBar;
} MusicPlayerActivity;


void MusicPlayerActivity___init(MusicPlayerActivity *self);
MusicPlayerActivity *MusicPlayerActivity_new(void);
void MusicPlayerActivity_updateSeekBar(MusicPlayerActivity *self);
void MusicPlayerActivity_onCreate(MusicPlayerActivity *self, Bundle * bundle);
void MusicPlayerActivity_onDestroy(MusicPlayerActivity *self);
void MusicPlayerActivity_onStop(MusicPlayerActivity *self);
#endif
