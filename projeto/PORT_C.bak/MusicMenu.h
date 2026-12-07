/* j2c v4: MusicMenu (de MusicMenu.java) */
#ifndef J2C_MUSICMENU_H
#define J2C_MUSICMENU_H

typedef struct MusicMenu {
    int32_t __cls;
} MusicMenu;

extern const char * MusicMenu_TAG;
extern int32_t MusicMenu_PREVIEW_MS;
extern int32_t MusicMenu_FADE_IN_MS;
extern int32_t MusicMenu_FADE_OUT_MS;
extern int32_t MusicMenu_TICK_MS;

void MusicMenu___init(MusicMenu *self);
MusicMenu *MusicMenu_new(void);
void MusicMenu_show(Context * ctx, const char * current, float volume, Listener * listener);
void MusicMenu__clinit(void);
#endif
