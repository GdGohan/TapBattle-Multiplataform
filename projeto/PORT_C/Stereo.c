/* j2c v4: Stereo */
#include "j2c_all.h"





/* Camera do aparelho no lugar do cenario da luta: tcb_camera.c. O 1o desenho do cenario em cada round mede iBackXSize, e o round so comeca depois disso. */










/* Camera do aparelho no lugar do cenario da luta: tcb_camera.c. O 1o desenho do cenario em cada round mede iBackXSize, e o round so comeca depois disso. */










/* Camera do aparelho no lugar do cenario da luta: tcb_camera.c. O 1o desenho do cenario em cada round mede iBackXSize, e o round so comeca depois disso. */





#include "gles_stereo.h"
#include "tcb_camera.h"

void Stereo___init(Stereo *self) {
    if (!self) return;
}

Stereo *Stereo_new(void) {
    Stereo *self = (Stereo *)J2C_OBJECT_CALLOC(1, sizeof(Stereo));
    if (!self) return NULL;
    self->__cls = Stereo_CLSID;
    Stereo___init(self);
    return self;
}

/* Stereo.layer(prio): profundidade e "mundo" dos proximos desenhos (gles_stereo.c). O lote pendente do Graphics2D sai antes. */
/* Stereo.layer(prio): profundidade e "mundo" dos proximos desenhos (gles_stereo.c). O lote pendente do Graphics2D sai antes. */
void Stereo_layer(int32_t prio) {
    if (!gles_stereo_active()) return;
    float d = gles_stereo_depth_for_prio(prio);
    bool world = tcb_anchor_world(prio);
    if (d == gles_stereo_depth() && world == gles_stereo_world()) return;
    GlobalWork *gw = Utility_GetGlobalWork();
    if (gw) Graphics2D_flash(Graphics2D_getInstance(), gw->gl);
    gles_stereo_set_depth(d);
    gles_stereo_set_world(world);
}

/* Stereo.screen(): proximos desenhos no plano da tela. */
/* Stereo.screen(): proximos desenhos no plano da tela. */
void Stereo_screen(void) {
    if (!gles_stereo_active() || (gles_stereo_depth() == 0.f && !gles_stereo_world())) return;
    GlobalWork *gw = Utility_GetGlobalWork();
    if (gw) Graphics2D_flash(Graphics2D_getInstance(), gw->gl);
    gles_stereo_set_depth(0.f);
    gles_stereo_set_world(false);
}

/* Camera do aparelho no lugar do cenario da luta: tcb_camera.c. O 1o desenho do cenario em cada round mede iBackXSize, e o round so comeca depois disso. */
bool Stereo_coversBack(int32_t prio, int32_t acttype, int32_t flags) { return TCBManajer_iBackXSize != 0 && tcb_camera_covers(prio, acttype, flags); }

int32_t Stereo_cameraMode(void) { return tcb_camera_mode(); }

void Stereo_nextCamera(void) { tcb_camera_next(); }

int32_t Stereo_vrMode(void) { return tcb_vr_mode(); }

void Stereo_nextVr(void) { tcb_vr_next(); }

int32_t Stereo_anchorMode(void) { return tcb_anchor_mode(); }

void Stereo_nextAnchor(void) { tcb_anchor_next(); }

