/* j2c v4: PacBuilder_anon2 (de PacBuilder.java) */
#ifndef J2C_PACBUILDER_ANON2_H
#define J2C_PACBUILDER_ANON2_H

typedef struct PacBuilder_anon2 {
    int32_t __cls;
    const char * * errorHolder;
} PacBuilder_anon2;


void PacBuilder_anon2___init(PacBuilder_anon2 *self);
PacBuilder_anon2 *PacBuilder_anon2_new(const char * * j2c_cap_errorHolder);
void PacBuilder_anon2_onBuildStart(PacBuilder_anon2 *self, const char * p, int32_t idx, int32_t t);
void PacBuilder_anon2_onSegmentPacked(PacBuilder_anon2 *self, const char * p, int32_t idx, const char * f, int32_t s);
void PacBuilder_anon2_onBuildDone(PacBuilder_anon2 *self, const char * p);
void PacBuilder_anon2_onError(PacBuilder_anon2 *self, const char * e);
#endif
