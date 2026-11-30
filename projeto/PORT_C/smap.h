/* j2c v4: smap (de smap.java) */
#ifndef J2C_SMAP_H
#define J2C_SMAP_H

typedef struct smap {
    int32_t __cls;
    Timer * _timer;
    Button * button1;
    Button * button10;
    Button * button11;
    Button * button12;
    Button * button13;
    Button * button14;
    Button * button15;
    Button * button16;
    Button * button17;
    Button * button18;
    Button * button19;
    Button * button2;
    Button * button20;
    Button * button3;
    Button * button4;
    Button * button5;
    J2CList * detectm;
    const char * detectmusic;
    LinearLayout * linear2;
    LinearLayout * linear4;
    LinearLayout * linear5;
    MediaPlayer * mp;
    Button * nm;
    double playing;
    SeekBar * seekbar1;
    double song;
    const char * song2;
    J2CMap * song4;
    bool song5;
    TimerTask * t;
    const char * test2cache;
    bool testcache;
} smap;


void smap___init(smap *self);
smap *smap_new(void);
void smap_initialize(smap *self, Bundle * bundle);
void smap_initializeLogic(smap *self);
void smap__MediaPSet(smap *self);
void smap__MediaPlayer(smap *self);
J2CList * smap_getCheckedItemPositionsToArray(smap *self, ListView * listView);
float smap_getDip(smap *self, int32_t i);
int32_t smap_getDisplayHeightPixels(smap *self);
int32_t smap_getDisplayWidthPixels(smap *self);
int32_t smap_getLocationX(smap *self, View * view);
int32_t smap_getLocationY(smap *self, View * view);
int32_t smap_getRandom(smap *self, int32_t i, int32_t i2);
void smap_onCreate(smap *self, Bundle * bundle);
void smap_onStop(smap *self);
void smap_showMessage(smap *self, const char * str);
#endif
