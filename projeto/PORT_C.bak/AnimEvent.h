/* j2c v4: AnimEvent (de XMLBattleAnimationEngine.java) */
#ifndef J2C_ANIMEVENT_H
#define J2C_ANIMEVENT_H

typedef struct AnimEvent {
    int32_t __cls;
    const char * type;
    const char * image;
    const char * videoFile;
    const char * interpolator;
    int32_t start;
    int32_t duration;
    int32_t damage;
    int32_t seId;
    bool keep;
    float x;
    float y;
    float moveToX;
    float moveToY;
    float scale;
    float alpha;
    float rotation;
    int32_t layer;
    int32_t cropX;
    int32_t cropY;
    int32_t cropWidth;
    int32_t cropHeight;
    int32_t sprIndex;
    int32_t sprAno;
    int32_t sprPat;
    const char * sprPac;
} AnimEvent;


void AnimEvent___init(AnimEvent *self);
AnimEvent *AnimEvent_new(void);
#endif
