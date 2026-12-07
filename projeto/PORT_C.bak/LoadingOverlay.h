/* j2c v4: LoadingOverlay (de LoadingOverlay.java) */
#ifndef J2C_LOADINGOVERLAY_H
#define J2C_LOADINGOVERLAY_H

typedef struct LoadingOverlay {
    int32_t __cls;
    Data * d;
    int64_t t0;
    Paint * paint;
    Rect * dst;
} LoadingOverlay;

extern Handler * LoadingOverlay_UI;
extern LoadingOverlay * LoadingOverlay_inst;
extern bool LoadingOverlay_wanted;
extern Data * LoadingOverlay_pending;

void LoadingOverlay___init(LoadingOverlay *self, Context * c);
LoadingOverlay *LoadingOverlay_new(Context * c);
bool LoadingOverlay_prepare(Context * ctx, const char * name);
void LoadingOverlay_show(void);
void LoadingOverlay_hide(void);
void LoadingOverlay_release(void);
Data * LoadingOverlay_decode(int8_t * b);
void LoadingOverlay_set(LoadingOverlay *self, Data * nd);
void LoadingOverlay_onDraw(LoadingOverlay *self, Canvas * c);
void LoadingOverlay__clinit(void);
#endif
