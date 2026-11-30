/* j2c v4: ObjReq (de ObjReq.java) */
#ifndef J2C_OBJREQ_H
#define J2C_OBJREQ_H

typedef struct ObjReq {
    int32_t __cls;
    int32_t * LinkData;
    int32_t * OptData;
    int32_t * Work;
    int32_t acttype;
    bool pooled;
    const char * dbg;
    int32_t ano;
    int32_t apt;
    int32_t bx;
    int32_t by;
    int32_t * hit;
    int32_t iActPrio;
    int32_t iAlpha;
    int32_t iAlphaAdd;
    int32_t iGlobalAlpha;
    int32_t iHitNum;
    int32_t iLinkNum;
    int32_t iOffsetSprXPos;
    int32_t iOffsetSprXSize;
    int32_t iOffsetSprYPos;
    int32_t iOffsetSprYSize;
    int32_t iRotate;
    int32_t iRotateAdd;
    int32_t iSpriteFlag;
    int32_t * iSpriteStatus;
    int32_t iTaskPrio;
    int32_t iXAccel;
    int32_t iXSpeed;
    int32_t iXZoom;
    int32_t iXZoomAdd;
    int32_t iXZoomObj;
    int32_t iYAccel;
    int32_t iYSpeed;
    int32_t iYZoom;
    int32_t iYZoomAdd;
    int32_t iYZoomObj;
    int32_t img;
    ObjReq * * lnk;
    int32_t mpt;
    ObjReq * next;
    int32_t ox;
    int32_t oxAdd;
    int32_t oxBase;
    int32_t oy;
    int32_t oyAdd;
    int32_t oyBase;
    int32_t pal;
    ObjReq * parent;
    int32_t valueAnchorX;
    int32_t pat;
    ObjReq * prev;
    int32_t prio;
    int32_t se;
    int32_t time;
    int32_t timeMax;
    int32_t wActFlag;
    int32_t wObjFlag;
    int32_t wOptFlag;
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t zoomxBase;
    int32_t zoomyBase;
} ObjReq;


void ObjReq___init(ObjReq *self);
ObjReq *ObjReq_new(void);
#endif
