/* j2c v4: ActNode (de DacExtractor.java) */
#ifndef J2C_ACTNODE_H
#define J2C_ACTNODE_H

typedef struct ActNode {
    int32_t __cls;
    int32_t flags;
    int32_t optFlag;
    ActNode * * subPoints;
    int32_t mptBase;
    int32_t priority;
    int32_t alpha;
    int32_t hitCount;
    int32_t linkCount;
    int32_t rot;
    int32_t accelX;
    int32_t speedX;
    int32_t xzoom;
    int32_t accelY;
    int32_t speedY;
    int32_t yzoom;
    int32_t jr;
    int32_t img;
    int32_t mptCount;
    int32_t midX;
    int32_t midY;
    int32_t se;
    int32_t time;
    int32_t timeBackup;
    int32_t * linkFlags;
    int32_t * optData;
    int32_t * jd;
    int32_t * hits;
    int32_t * jl;
    ActNode * * jt;
} ActNode;


void ActNode___init(ActNode *self);
ActNode *ActNode_new(void);
#endif
