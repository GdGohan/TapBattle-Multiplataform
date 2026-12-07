/* j2c v4: Stereo (de Stereo.java) */
#ifndef J2C_STEREO_H
#define J2C_STEREO_H

typedef struct Stereo {
    int32_t __cls;
} Stereo;


void Stereo___init(Stereo *self);
Stereo *Stereo_new(void);
void Stereo_layer(int32_t prio);
void Stereo_screen(void);
bool Stereo_coversBack(int32_t prio, int32_t acttype, int32_t flags);
int32_t Stereo_cameraMode(void);
void Stereo_nextCamera(void);
int32_t Stereo_vrMode(void);
void Stereo_nextVr(void);
int32_t Stereo_anchorMode(void);
void Stereo_nextAnchor(void);
#endif
