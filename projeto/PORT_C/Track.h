/* j2c v4: Track (de MusicMenu.java) */
#ifndef J2C_TRACK_H
#define J2C_TRACK_H

typedef struct Track {
    int32_t __cls;
    const char * file;
    const char * name;
    bool available;
} Track;


void Track___init(Track *self, const char * file, const char * name, bool available);
Track *Track_new(const char * file, const char * name, bool available);
#endif
