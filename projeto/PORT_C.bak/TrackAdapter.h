/* j2c v4: TrackAdapter (de MusicMenu.java) */
#ifndef J2C_TRACKADAPTER_H
#define J2C_TRACKADAPTER_H

typedef struct TrackAdapter {
    int32_t __cls;
    Screen *j2c_outer;
} TrackAdapter;


void TrackAdapter___init(TrackAdapter *self);
TrackAdapter *TrackAdapter_new(Screen *j2c_outer);
int32_t TrackAdapter_getCount(TrackAdapter *self);
void * TrackAdapter_getItem(TrackAdapter *self, int32_t i);
int64_t TrackAdapter_getItemId(TrackAdapter *self, int32_t i);
View * TrackAdapter_getView(TrackAdapter *self, int32_t position, View * convert, ViewGroup * parent);
#endif
