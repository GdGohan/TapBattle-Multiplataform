/* j2c v4: XMLBattleAnimationEngine (de XMLBattleAnimationEngine.java) */
#ifndef J2C_XMLBATTLEANIMATIONENGINE_H
#define J2C_XMLBATTLEANIMATIONENGINE_H

typedef struct XMLBattleAnimationEngine {
    int32_t __cls;
    const char * interpolator;
} XMLBattleAnimationEngine;

extern bool XMLBattleAnimationEngine_animationShow;
extern bool XMLBattleAnimationEngine_pausegm;
extern bool XMLBattleAnimationEngine_blocktouch;
extern bool XMLBattleAnimationEngine_animationDialogShow;
extern Handler * XMLBattleAnimationEngine_handler;
extern Dialog * XMLBattleAnimationEngine_dialog;
extern FrameLayout * XMLBattleAnimationEngine_rootLayer;
extern FrameLayout * XMLBattleAnimationEngine_playerLayer;
extern FrameLayout * XMLBattleAnimationEngine_cpuLayer;
extern FrameLayout * XMLBattleAnimationEngine_videoLayer;
extern FrameLayout * XMLBattleAnimationEngine_touchBlockView;
extern int32_t XMLBattleAnimationEngine_screenWidth;
extern int32_t XMLBattleAnimationEngine_screenHeight;
extern J2CMap * XMLBattleAnimationEngine_bitmapCache;
extern int32_t XMLBattleAnimationEngine_baseWidth;
extern int32_t XMLBattleAnimationEngine_baseHeight;
extern float XMLBattleAnimationEngine_offsetX;
extern float XMLBattleAnimationEngine_offsetY;
extern const char * XMLBattleAnimationEngine_fitMode;
extern float XMLBattleAnimationEngine_scaleFactor;
extern float XMLBattleAnimationEngine_scaleXFactor;
extern float XMLBattleAnimationEngine_scaleYFactor;
extern int64_t XMLBattleAnimationEngine_animationStartTime;
extern int32_t XMLBattleAnimationEngine_animationOffset;
extern J2CList * XMLBattleAnimationEngine_scheduledRunnables;
extern Handler * XMLBattleAnimationEngine_animationHandler;
extern const char * XMLBattleAnimationEngine_currentXmlPath;
extern int32_t XMLBattleAnimationEngine_currentPlayerIndex;
extern int32_t XMLBattleAnimationEngine_currentCpuIndex;
extern VideoView * XMLBattleAnimationEngine_currentVideoView;
extern AnimEvent * XMLBattleAnimationEngine_currentVideoEvent;
extern int32_t XMLBattleAnimationEngine_eventAbsoluteStart;
extern bool XMLBattleAnimationEngine_exclusiveFrames;
extern J2CMap * XMLBattleAnimationEngine_lastView;
extern int32_t XMLBattleAnimationEngine_currentAttackerSlot;
extern bool XMLBattleAnimationEngine_SPRITE_DEBUG;
extern J2CList * XMLBattleAnimationEngine_reportedSprites;

void XMLBattleAnimationEngine___init(XMLBattleAnimationEngine *self);
XMLBattleAnimationEngine *XMLBattleAnimationEngine_new(void);
void XMLBattleAnimationEngine_play2__0(Context * context, const char * xmlPath, int32_t playerIndex, int32_t cpuIndex);
void XMLBattleAnimationEngine_play2__1(Context * context, const char * xmlPath, int32_t playerIndex, int32_t cpuIndex, int32_t attackerSlot);
void XMLBattleAnimationEngine_play(Context * context, const char * xmlPath, int32_t playerIndex, int32_t cpuIndex, bool debug);
void XMLBattleAnimationEngine_addTimelineAndCloseButton(Context * ctx, int32_t totalDuration);
int32_t XMLBattleAnimationEngine_getCurrentAnimationPosition(void);
void XMLBattleAnimationEngine_seekAnimationTo(int32_t progress);
void XMLBattleAnimationEngine_AnimationTime(int32_t duration);
void XMLBattleAnimationEngine_addLayeredView(FrameLayout * layer, View * view, LayoutParams * params, int32_t priority);
J2CList * XMLBattleAnimationEngine_parseEvents(Element * timeline);
void XMLBattleAnimationEngine_execute(Context * ctx, AnimEvent * e, int32_t player, int32_t cpu);
Bitmap * XMLBattleAnimationEngine_loadSprite(AnimEvent * e, int32_t slot);
void XMLBattleAnimationEngine_applyDamage(int32_t dmg);
void XMLBattleAnimationEngine_showImage__0(Context * ctx, FrameLayout * layer, const char * path, AnimEvent * e);
void XMLBattleAnimationEngine_showImage__1(Context * ctx, FrameLayout * layer, Bitmap * bmp, AnimEvent * e);
Interpolator XMLBattleAnimationEngine_getLegacyInterpolator(const char * name);
void XMLBattleAnimationEngine_showVideo(Context * ctx, AnimEvent * e);
Bitmap * XMLBattleAnimationEngine_getBitmap(Context * ctx, const char * path);
void XMLBattleAnimationEngine_playSE(Context * ctx, int32_t id);
int32_t XMLBattleAnimationEngine_calculateTotalDuration(J2CList * list);
int32_t XMLBattleAnimationEngine_getInt(Element * e, const char * a, int32_t d);
float XMLBattleAnimationEngine_getFloat(Element * e, const char * a, float d);
void XMLBattleAnimationEngine__clinit(void);
#endif
