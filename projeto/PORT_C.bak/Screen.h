/* j2c v4: Screen (de MusicMenu.java) */
#ifndef J2C_SCREEN_H
#define J2C_SCREEN_H

typedef struct Screen {
    int32_t __cls;
    Context * ctx;
    const char * current;
    float volume;
    Listener * listener;
    ImageLoader * loader;
    J2CList * tracks;
    J2CList * gallery;
    File * musicDir;
    Overlay * overlay;
    Backdrop * backdrop;
    ListView * list;
    TrackAdapter * adapter;
    TextView * status;
    View * progress;
    int32_t cursor;
    int32_t armed;
    int32_t galleryIndex;
    int32_t token;
    bool done;
    MediaPlayer * player;
    bool previewing;
    int32_t previewStart;
    int32_t previewLen;
    Runnable * tick;
} Screen;


void Screen___init(Screen *self, Context * ctx, const char * current, float volume, Listener * listener);
Screen *Screen_new(Context * ctx, const char * current, float volume, Listener * listener);
void Screen_loadTracks(Screen *self);
bool Screen_trackExists(Screen *self, const char * name);
void Screen_show(Screen *self);
void Screen_build(Screen *self, FrameLayout * root);
void Screen_setStatus(Screen *self, const char * s);
void Screen_moveCursor(Screen *self, int32_t delta);
void Screen_tap(Screen *self, int32_t position);
void Screen_confirm(Screen *self, Track * t);
void Screen_cancel(Screen *self);
void Screen_teardown(Screen *self);
void Screen_startPreview(Screen *self, Track * t);
void Screen_onTick(Screen *self);
void Screen_endPreview(Screen *self);
void Screen_stopPreview(Screen *self);
bool Screen_setSource(Screen *self, MediaPlayer * p, const char * name);
File * Screen_copyAssetToCache(Screen *self, const char * name);
void Screen_shiftGallery(Screen *self, int32_t delta);
void Screen_showGalleryFor(Screen *self, Track * t);
void Screen_loadBackdrop(Screen *self, File * f, bool animate);
#endif
