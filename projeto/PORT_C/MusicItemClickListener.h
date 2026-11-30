/* j2c v4: MusicItemClickListener (de MusicPlayerActivity.java) */
#ifndef J2C_MUSICITEMCLICKLISTENER_H
#define J2C_MUSICITEMCLICKLISTENER_H

typedef struct MusicItemClickListener {
    int32_t __cls;
    MusicPlayerActivity *j2c_outer;
} MusicItemClickListener;


void MusicItemClickListener___init(MusicItemClickListener *self);
MusicItemClickListener *MusicItemClickListener_new(MusicPlayerActivity *j2c_outer);
void MusicItemClickListener_onItemClick(MusicItemClickListener *self, AdapterView * parent, View * view, int32_t position, int64_t id);
#endif
