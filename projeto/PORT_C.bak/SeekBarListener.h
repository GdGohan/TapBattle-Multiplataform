/* j2c v4: SeekBarListener (de MusicPlayerActivity.java) */
#ifndef J2C_SEEKBARLISTENER_H
#define J2C_SEEKBARLISTENER_H

typedef struct SeekBarListener {
    int32_t __cls;
    MusicPlayerActivity *j2c_outer;
} SeekBarListener;


void SeekBarListener___init(SeekBarListener *self);
SeekBarListener *SeekBarListener_new(MusicPlayerActivity *j2c_outer);
void SeekBarListener_onProgressChanged(SeekBarListener *self, SeekBar * seekBar, int32_t progress, bool fromUser);
void SeekBarListener_onStartTrackingTouch(SeekBarListener *self, SeekBar * seekBar);
void SeekBarListener_onStopTrackingTouch(SeekBarListener *self, SeekBar * seekBar);
#endif
