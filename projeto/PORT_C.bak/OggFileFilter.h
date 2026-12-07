/* j2c v4: OggFileFilter (de MusicPlayerActivity.java) */
#ifndef J2C_OGGFILEFILTER_H
#define J2C_OGGFILEFILTER_H

typedef struct OggFileFilter {
    int32_t __cls;
    MusicPlayerActivity *j2c_outer;
} OggFileFilter;


void OggFileFilter___init(OggFileFilter *self);
OggFileFilter *OggFileFilter_new(MusicPlayerActivity *j2c_outer);
bool OggFileFilter_accept(OggFileFilter *self, File * dir, const char * name);
#endif
