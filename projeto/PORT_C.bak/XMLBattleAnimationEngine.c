/* j2c v4: XMLBattleAnimationEngine */
#include "j2c_all.h"

bool XMLBattleAnimationEngine_animationShow;
bool XMLBattleAnimationEngine_pausegm;
bool XMLBattleAnimationEngine_blocktouch;
bool XMLBattleAnimationEngine_animationDialogShow;
Handler * XMLBattleAnimationEngine_handler;
Dialog * XMLBattleAnimationEngine_dialog;
FrameLayout * XMLBattleAnimationEngine_rootLayer;
FrameLayout * XMLBattleAnimationEngine_playerLayer;
FrameLayout * XMLBattleAnimationEngine_cpuLayer;
FrameLayout * XMLBattleAnimationEngine_videoLayer;
FrameLayout * XMLBattleAnimationEngine_touchBlockView;
int32_t XMLBattleAnimationEngine_screenWidth;
int32_t XMLBattleAnimationEngine_screenHeight;
J2CMap * XMLBattleAnimationEngine_bitmapCache;
int32_t XMLBattleAnimationEngine_baseWidth;
int32_t XMLBattleAnimationEngine_baseHeight;
float XMLBattleAnimationEngine_offsetX;
float XMLBattleAnimationEngine_offsetY;
const char * XMLBattleAnimationEngine_fitMode;
float XMLBattleAnimationEngine_scaleFactor;
float XMLBattleAnimationEngine_scaleXFactor;
float XMLBattleAnimationEngine_scaleYFactor;
int64_t XMLBattleAnimationEngine_animationStartTime;
int32_t XMLBattleAnimationEngine_animationOffset;
J2CList * XMLBattleAnimationEngine_scheduledRunnables;
Handler * XMLBattleAnimationEngine_animationHandler;
const char * XMLBattleAnimationEngine_currentXmlPath;
int32_t XMLBattleAnimationEngine_currentPlayerIndex;
int32_t XMLBattleAnimationEngine_currentCpuIndex;
VideoView * XMLBattleAnimationEngine_currentVideoView;
AnimEvent * XMLBattleAnimationEngine_currentVideoEvent;
int32_t XMLBattleAnimationEngine_eventAbsoluteStart;
bool XMLBattleAnimationEngine_exclusiveFrames;
J2CMap * XMLBattleAnimationEngine_lastView;
int32_t XMLBattleAnimationEngine_currentAttackerSlot;
bool XMLBattleAnimationEngine_SPRITE_DEBUG;
J2CList * XMLBattleAnimationEngine_reportedSprites;
void XMLBattleAnimationEngine___init(XMLBattleAnimationEngine *self) {
    if (!self) return;
}

XMLBattleAnimationEngine *XMLBattleAnimationEngine_new(void) {
    XMLBattleAnimationEngine *self = (XMLBattleAnimationEngine *)J2C_OBJECT_CALLOC(1, sizeof(XMLBattleAnimationEngine));
    if (!self) return NULL;
    self->__cls = XMLBattleAnimationEngine_CLSID;
    self->interpolator = "linear";
    XMLBattleAnimationEngine___init(self);
    return self;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_play2__0(Context * context, const char * xmlPath, int32_t playerIndex, int32_t cpuIndex) {
    XMLBattleAnimationEngine_play2__1(context, xmlPath, playerIndex, cpuIndex, 0);
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_play2__1(Context * context, const char * xmlPath, int32_t playerIndex, int32_t cpuIndex, int32_t attackerSlot) {
    (XMLBattleAnimationEngine_currentAttackerSlot = ((attackerSlot == 1) ? 1 : 0));
    ExecutorService * executor = Executors_newSingleThreadExecutor();
    Handler * handler = Handler_new(Looper_getMainLooper());
    ExecutorService_execute(executor, (Task)j2c_tramp_Task_run_0, (void *)(XMLBattleAnimationEngine_anon1_new(context, cpuIndex, handler, playerIndex, xmlPath)));
}

/* parcial: 9 TODO */
void XMLBattleAnimationEngine_play(Context * context, const char * xmlPath, int32_t playerIndex, int32_t cpuIndex, bool debug) {
    (XMLBattleAnimationEngine_animationShow = true);
    J2CMap_clear(XMLBattleAnimationEngine_lastView);
    J2CList_clear(XMLBattleAnimationEngine_reportedSprites);
    (XMLBattleAnimationEngine_exclusiveFrames = false);
    (XMLBattleAnimationEngine_currentXmlPath = J2C_strkeep(xmlPath));
    (XMLBattleAnimationEngine_currentPlayerIndex = playerIndex);
    (XMLBattleAnimationEngine_currentCpuIndex = cpuIndex);
    DisplayMetrics * dm = ap_displayMetrics();
    (XMLBattleAnimationEngine_screenWidth = dm->widthPixels);
    (XMLBattleAnimationEngine_screenHeight = dm->heightPixels);
    (XMLBattleAnimationEngine_dialog = Dialog_newTheme(context, 0));
    J2C_TODO("API externa sem esse metodo", "Dialog.requestWindowFeature");
    Window_setBackgroundDrawable(Dialog_getWindow(XMLBattleAnimationEngine_dialog), J2C_TODO("new de classe externa", "ColorDrawable"));
    View_setSystemUiVisibility(Window_getDecorView(Dialog_getWindow(XMLBattleAnimationEngine_dialog)), (((((256 | 512) | 1024) | 2) | 4) | 4096));
    (XMLBattleAnimationEngine_rootLayer = FrameLayout_new());
    View_setLayoutParams(XMLBattleAnimationEngine_rootLayer, LayoutParams_newA(-1, -1));
    (XMLBattleAnimationEngine_playerLayer = FrameLayout_new());
    (XMLBattleAnimationEngine_cpuLayer = FrameLayout_new());
    (XMLBattleAnimationEngine_videoLayer = FrameLayout_new());
    LayoutParams * full = LayoutParams_newA(-1, -1);
    View_setLayoutParams(XMLBattleAnimationEngine_videoLayer, full);
    View_setLayoutParams(XMLBattleAnimationEngine_playerLayer, full);
    View_setLayoutParams(XMLBattleAnimationEngine_cpuLayer, full);
    ViewGroup_addView(XMLBattleAnimationEngine_rootLayer, XMLBattleAnimationEngine_videoLayer, NULL);
    ViewGroup_addView(XMLBattleAnimationEngine_rootLayer, XMLBattleAnimationEngine_playerLayer, NULL);
    ViewGroup_addView(XMLBattleAnimationEngine_rootLayer, XMLBattleAnimationEngine_cpuLayer, NULL);
    Dialog_setContentView(XMLBattleAnimationEngine_dialog, XMLBattleAnimationEngine_rootLayer);
    (XMLBattleAnimationEngine_animationDialogShow = true);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            DocumentBuilder * builder = DocumentBuilderFactory_newDocumentBuilder(DocumentBuilderFactory_newInstance());
            Document * doc = DocumentBuilder_parse(builder, File_new(xmlPath));
            Element * root = Document_getDocumentElement(doc);
            NodeList * settingsList = Element_getElementsByTagName(root, "settings");
            if ((NodeList_getLength(settingsList) > 0)) {
                {
                Element * settings = ((Element *)(NodeList_item(settingsList, 0)));
                (XMLBattleAnimationEngine_pausegm = Str_eq("true", Element_getAttribute(settings, "pause")));
                (XMLBattleAnimationEngine_blocktouch = Str_eq("true", Element_getAttribute(settings, "blockTouch")));
                (XMLBattleAnimationEngine_exclusiveFrames = Str_eq("true", Element_getAttribute(settings, "exclusive")));
                const char * bgAttr = Element_getAttribute(settings, "background");
                if ((((bgAttr != NULL) && (Str_len(bgAttr) > 0)) && (!Str_eqIC("none", bgAttr)))) {
                    {
                    int32_t volatile bgColor = 4278190080;
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    if ((!Str_eqIC("black", bgAttr))) {
                        (bgColor = J2C_TODO("metodo de objeto sem tipo", "parseColor"));
                    }
                    View * bgView = View_new();
                    View_setBackgroundColor(bgView, bgColor);
                    View_setAlpha(bgView, XMLBattleAnimationEngine_getFloat(settings, "bgAlpha", 1.0f));
                    ViewGroup_addView(XMLBattleAnimationEngine_rootLayer, bgView, LayoutParams_newA(-1, -1));
                    }
                }
                (XMLBattleAnimationEngine_fitMode = J2C_strkeep(Element_getAttribute(settings, "fit")));
                if (((XMLBattleAnimationEngine_fitMode == NULL) || (Str_len(XMLBattleAnimationEngine_fitMode) == 0))) {
                    (XMLBattleAnimationEngine_fitMode = "contain");
                }
                (XMLBattleAnimationEngine_baseWidth = XMLBattleAnimationEngine_getInt(settings, "baseWidth", 0));
                (XMLBattleAnimationEngine_baseHeight = XMLBattleAnimationEngine_getInt(settings, "baseHeight", 0));
                if (((XMLBattleAnimationEngine_baseWidth > 0) && (XMLBattleAnimationEngine_baseHeight > 0))) {
                    {
                    float sx = (((float)(XMLBattleAnimationEngine_screenWidth)) / XMLBattleAnimationEngine_baseWidth);
                    float sy = (((float)(XMLBattleAnimationEngine_screenHeight)) / XMLBattleAnimationEngine_baseHeight);
                    if (Str_eq("stretch", XMLBattleAnimationEngine_fitMode)) {
                        {
                        (XMLBattleAnimationEngine_scaleXFactor = sx);
                        (XMLBattleAnimationEngine_scaleYFactor = sy);
                        (XMLBattleAnimationEngine_offsetX = 0.0f);
                        (XMLBattleAnimationEngine_offsetY = 0.0f);
                        }
                    } else if (Str_eq("cover", XMLBattleAnimationEngine_fitMode)) {
                        {
                        (XMLBattleAnimationEngine_scaleFactor = fmaxf(sx, sy));
                        (XMLBattleAnimationEngine_scaleXFactor = XMLBattleAnimationEngine_scaleFactor);
                        (XMLBattleAnimationEngine_scaleYFactor = XMLBattleAnimationEngine_scaleFactor);
                        float scaledWidth = (XMLBattleAnimationEngine_baseWidth * XMLBattleAnimationEngine_scaleFactor);
                        float scaledHeight = (XMLBattleAnimationEngine_baseHeight * XMLBattleAnimationEngine_scaleFactor);
                        (XMLBattleAnimationEngine_offsetX = ((XMLBattleAnimationEngine_screenWidth - scaledWidth) / 2.0f));
                        (XMLBattleAnimationEngine_offsetY = ((XMLBattleAnimationEngine_screenHeight - scaledHeight) / 2.0f));
                        }
                    } else {
                        {
                        (XMLBattleAnimationEngine_scaleFactor = fminf(sx, sy));
                        (XMLBattleAnimationEngine_scaleXFactor = XMLBattleAnimationEngine_scaleFactor);
                        (XMLBattleAnimationEngine_scaleYFactor = XMLBattleAnimationEngine_scaleFactor);
                        float scaledWidth = (XMLBattleAnimationEngine_baseWidth * XMLBattleAnimationEngine_scaleFactor);
                        float scaledHeight = (XMLBattleAnimationEngine_baseHeight * XMLBattleAnimationEngine_scaleFactor);
                        (XMLBattleAnimationEngine_offsetX = ((XMLBattleAnimationEngine_screenWidth - scaledWidth) / 2.0f));
                        (XMLBattleAnimationEngine_offsetY = ((XMLBattleAnimationEngine_screenHeight - scaledHeight) / 2.0f));
                        }
                    }
                    }
                } else {
                    {
                    (XMLBattleAnimationEngine_baseWidth = XMLBattleAnimationEngine_screenWidth);
                    (XMLBattleAnimationEngine_baseHeight = XMLBattleAnimationEngine_screenHeight);
                    (XMLBattleAnimationEngine_scaleXFactor = 1.0f);
                    (XMLBattleAnimationEngine_scaleYFactor = 1.0f);
                    (XMLBattleAnimationEngine_offsetX = 0.0f);
                    (XMLBattleAnimationEngine_offsetY = 0.0f);
                    }
                }
                }
            }
            if (XMLBattleAnimationEngine_blocktouch) {
                {
                Dialog_setCancelable(XMLBattleAnimationEngine_dialog, false);
                Dialog_setCanceledOnTouchOutside(XMLBattleAnimationEngine_dialog, false);
                }
            }
            Window_setLayout(Dialog_getWindow(XMLBattleAnimationEngine_dialog), -1, -1);
            Dialog_show(XMLBattleAnimationEngine_dialog);
            NodeList * timelines = Element_getElementsByTagName(root, "timeline");
            int32_t volatile globalOffset = 0;
            int32_t volatile totalDuration = 0;
            if (debug) {
                {
                for (int32_t t = 0; (t < NodeList_getLength(timelines)); (t++)) {
                    {
                    Element * timeline = ((Element *)(NodeList_item(timelines, t)));
                    int32_t loop = XMLBattleAnimationEngine_getInt(timeline, "loop", 1);
                    J2CList * events = XMLBattleAnimationEngine_parseEvents(timeline);
                    int32_t duration = XMLBattleAnimationEngine_calculateTotalDuration(events);
                    (totalDuration += (duration * loop));
                    }
                }
                XMLBattleAnimationEngine_addTimelineAndCloseButton(context, totalDuration);
                }
            }
            for (int32_t t = 0; (t < NodeList_getLength(timelines)); (t++)) {
                {
                Element * timeline = ((Element *)(NodeList_item(timelines, t)));
                int32_t loop = XMLBattleAnimationEngine_getInt(timeline, "loop", 1);
                J2CList * events = XMLBattleAnimationEngine_parseEvents(timeline);
                (totalDuration = XMLBattleAnimationEngine_calculateTotalDuration(events));
                for (int32_t l = 0; (l < loop); (l++)) {
                    {
                    int32_t offset = (l * totalDuration);
                    for (int32_t i = 0; (i < J2CList_size(events)); (i++)) {
                        {
                        AnimEvent * e = ((AnimEvent *)(J2CList_get(events, i)));
                        (XMLBattleAnimationEngine_eventAbsoluteStart = ((globalOffset + e->start) + offset));
                        Runnable * r = XMLBattleAnimationEngine_anon2_new(context, cpuIndex, e, playerIndex);
                        J2CList_add(XMLBattleAnimationEngine_scheduledRunnables, (void *)(r));
                        Handler_postDelayed(XMLBattleAnimationEngine_handler, (Runnable)j2c_tramp_Runnable_run_0, r, (int64_t)(((globalOffset + e->start) + offset)));
                        }
                    }
                    }
                }
                (globalOffset += (totalDuration * loop));
                }
            }
            XMLBattleAnimationEngine_AnimationTime(globalOffset);
            (XMLBattleAnimationEngine_animationStartTime = SystemClock_uptimeMillis());
            (XMLBattleAnimationEngine_animationOffset = 0);
            J2CList_clear(XMLBattleAnimationEngine_scheduledRunnables);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_addTimelineAndCloseButton(Context * ctx, int32_t totalDuration) {
    LinearLayout * controls = LinearLayout_new(ctx);
    LinearLayout_setOrientation(controls, 1);
    View_setBackgroundColor(controls, 0x88000000);
    LayoutParams * params = LayoutParams_newG(-1, -2, Gravity_BOTTOM);
    View_setLayoutParams(controls, params);
    ViewGroup_addView(XMLBattleAnimationEngine_rootLayer, controls, NULL);
    Button * closeBtn = Button_new(ctx);
    TextView_setText(closeBtn, "Close");
    View_setOnClickListener(closeBtn, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(XMLBattleAnimationEngine_anon3_new()));
    ViewGroup_addView(controls, closeBtn, NULL);
    SeekBar * timeline = SeekBar_new();
    SeekBar_setMax(timeline, totalDuration);
    SeekBar_setProgress(timeline, 0);
    ViewGroup_addView(controls, timeline, NULL);
    Runnable * updateTimeline = XMLBattleAnimationEngine_anon4_new(timeline);
    Handler_post(XMLBattleAnimationEngine_animationHandler, (Runnable)j2c_tramp_Runnable_run_0, updateTimeline);
    SeekBar_setOnSeekBarChangeListener(timeline, (OnSeekBarChangeCb)j2c_tramp_OnSeekBarChangeCb_onProgressChanged_3, (void *)(XMLBattleAnimationEngine_anon5_new()));
}

/* completo: 0 TODO */
int32_t XMLBattleAnimationEngine_getCurrentAnimationPosition(void) {
    if ((!XMLBattleAnimationEngine_animationShow)) {
        return XMLBattleAnimationEngine_animationOffset;
    }
    return ((int32_t)(((SystemClock_uptimeMillis() - XMLBattleAnimationEngine_animationStartTime) + XMLBattleAnimationEngine_animationOffset)));
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_seekAnimationTo(int32_t progress) {
    (XMLBattleAnimationEngine_animationOffset = progress);
    (XMLBattleAnimationEngine_animationStartTime = SystemClock_uptimeMillis());
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(XMLBattleAnimationEngine_scheduledRunnables); j2c_iNone++) {
        Runnable * r = (Runnable *)J2CList_get(XMLBattleAnimationEngine_scheduledRunnables, j2c_iNone);
        {
        Handler_removeCallbacks(XMLBattleAnimationEngine_animationHandler, (Runnable)j2c_tramp_Runnable_run_0, r);
        }
    }
    J2CList_clear(XMLBattleAnimationEngine_scheduledRunnables);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            DocumentBuilder * builder = DocumentBuilderFactory_newDocumentBuilder(DocumentBuilderFactory_newInstance());
            Document * doc = DocumentBuilder_parse(builder, File_new(XMLBattleAnimationEngine_currentXmlPath));
            Element * root = Document_getDocumentElement(doc);
            NodeList * timelines = Element_getElementsByTagName(root, "timeline");
            int32_t volatile globalOffset = 0;
            ViewGroup_removeAllViews(XMLBattleAnimationEngine_playerLayer);
            ViewGroup_removeAllViews(XMLBattleAnimationEngine_cpuLayer);
            for (int32_t t = 0; (t < NodeList_getLength(timelines)); (t++)) {
                {
                Element * timeline = ((Element *)(NodeList_item(timelines, t)));
                int32_t loop = XMLBattleAnimationEngine_getInt(timeline, "loop", 1);
                J2CList * events = XMLBattleAnimationEngine_parseEvents(timeline);
                int32_t totalDuration = XMLBattleAnimationEngine_calculateTotalDuration(events);
                int32_t relativeTime = (progress - globalOffset);
                Utility_showToast__1(J2C_concat("relativeTime: ", Str_valueOfI((int32_t)(relativeTime))));
                for (int32_t l = 0; (l < loop); (l++)) {
                    {
                    int32_t offsetLoop = (l * totalDuration);
                    for (int32_t i = 0; (i < J2CList_size(events)); (i++)) {
                        {
                        AnimEvent * e = ((AnimEvent *)(J2CList_get(events, i)));
                        if (((relativeTime >= e->start) && (relativeTime <= (e->start + e->duration)))) {
                            {
                            if (Str_eq("video", e->type)) {
                                {
                                int32_t volatile videoPos = (relativeTime - e->start);
                                if ((videoPos < 0)) {
                                    (videoPos = 0);
                                } else if ((videoPos > e->duration)) {
                                    (videoPos = e->duration);
                                }
                                if ((XMLBattleAnimationEngine_currentVideoView != NULL)) {
                                    {
                                    VideoView_stopPlayback(XMLBattleAnimationEngine_currentVideoView);
                                    ViewGroup_removeView(XMLBattleAnimationEngine_videoLayer, XMLBattleAnimationEngine_currentVideoView);
                                    (XMLBattleAnimationEngine_currentVideoView = NULL);
                                    }
                                }
                                XMLBattleAnimationEngine_showVideo(Utility_activ, e);
                                VideoView_seekTo(XMLBattleAnimationEngine_currentVideoView, videoPos);
                                }
                            } else {
                                {
                                Runnable * r = XMLBattleAnimationEngine_anon6_new(e);
                                J2CList_add(XMLBattleAnimationEngine_scheduledRunnables, (void *)(r));
                                Handler_postDelayed(XMLBattleAnimationEngine_animationHandler, (Runnable)j2c_tramp_Runnable_run_0, r, (int64_t)((e->start - relativeTime)));
                                }
                            }
                            }
                        }
                        }
                    }
                    }
                }
                (globalOffset += (totalDuration * loop));
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * ex = j2c_te1;
                (void)ex;
                J2C_ex_printStackTrace(ex);
            }
        }
    }
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_AnimationTime(int32_t duration) {
    ExecutorService * executor = Executors_newSingleThreadExecutor();
    Handler * mainHandler = Handler_new(Looper_getMainLooper());
    ExecutorService_execute(executor, (Task)j2c_tramp_Task_run_0, (void *)(XMLBattleAnimationEngine_anon7_new(duration, mainHandler)));
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_addLayeredView(FrameLayout * layer, View * view, LayoutParams * params, int32_t priority) {
    int32_t index = 0;
    for (int32_t i = 0; (i < ViewGroup_getChildCount(layer)); (i++)) {
        {
        View * child = ViewGroup_getChildAt(layer, i);
        void * tag = View_getTag(child);
        if ((!J2C_isinst((const void *)(tag), (int32_t)(AnimEvent_CLSID)))) {
            {
            (index = (i + 1));
            continue;
            }
        }
        AnimEvent * existing = ((AnimEvent *)(tag));
        if ((existing->layer >= priority)) {
            {
            (index = (i + 1));
            }
        } else {
            {
            break;
            }
        }
        }
    }
    ViewGroup_addView(layer, view, params);
}

/* completo: 0 TODO */
J2CList * XMLBattleAnimationEngine_parseEvents(Element * timeline) {
    J2CList * list = J2CList_new();
    NodeList * children = Element_getChildNodes(timeline);
    for (int32_t i = 0; (i < NodeList_getLength(children)); (i++)) {
        {
        if ((!Element_isElement((const void *)(NodeList_item(children, i))))) {
            continue;
        }
        Element * el = ((Element *)(NodeList_item(children, i)));
        AnimEvent * e = AnimEvent_new();
        (e->type = J2C_strkeep(Element_getTagName(el)));
        (e->start = XMLBattleAnimationEngine_getInt(el, "start", 0));
        (e->duration = XMLBattleAnimationEngine_getInt(el, "duration", 0));
        (e->keep = Str_eq("true", Element_getAttribute(el, "keep")));
        (e->damage = XMLBattleAnimationEngine_getInt(el, "damage", 0));
        (e->seId = XMLBattleAnimationEngine_getInt(el, "se", (-1)));
        (e->layer = XMLBattleAnimationEngine_getInt(el, "layer", 0));
        (e->x = XMLBattleAnimationEngine_getFloat(el, "x", 0.5f));
        (e->y = XMLBattleAnimationEngine_getFloat(el, "y", 0.5f));
        (e->moveToX = XMLBattleAnimationEngine_getFloat(el, "moveToX", e->x));
        (e->moveToY = XMLBattleAnimationEngine_getFloat(el, "moveToY", e->y));
        (e->scale = XMLBattleAnimationEngine_getFloat(el, "scale", 1.0f));
        (e->alpha = XMLBattleAnimationEngine_getFloat(el, "alpha", 1.0f));
        (e->rotation = XMLBattleAnimationEngine_getFloat(el, "rotation", 0.0f));
        (e->interpolator = J2C_strkeep(Element_getAttribute(el, "interpolator")));
        if (((e->interpolator == NULL) || (Str_len(e->interpolator) == 0))) {
            (e->interpolator = "linear");
        }
        if ((Str_eq("frame", e->type) || Str_eq("cpuimage", e->type))) {
            (e->image = J2C_strkeep(Element_getAttribute(el, "image")));
        }
        if (Str_eq("video", e->type)) {
            {
            (e->videoFile = J2C_strkeep(Element_getAttribute(el, "file")));
            }
        }
        (e->cropX = XMLBattleAnimationEngine_getInt(el, "cropX", (-1)));
        (e->cropY = XMLBattleAnimationEngine_getInt(el, "cropY", (-1)));
        (e->cropWidth = XMLBattleAnimationEngine_getInt(el, "cropWidth", (-1)));
        (e->cropHeight = XMLBattleAnimationEngine_getInt(el, "cropHeight", (-1)));
        if (Element_hasAttribute(el, "sprimg")) {
            {
            (e->sprIndex = ((int32_t)(J2C_parseIntRadix((const char *)(Element_getAttribute(el, "sprimg")), (int32_t)(10)))));
            }
        }
        if (Element_hasAttribute(el, "sprano")) {
            {
            (e->sprAno = ((int32_t)(J2C_parseIntRadix((const char *)(Element_getAttribute(el, "sprano")), (int32_t)(10)))));
            }
        }
        if (Element_hasAttribute(el, "sprpat")) {
            {
            (e->sprPat = ((int32_t)(J2C_parseIntRadix((const char *)(Element_getAttribute(el, "sprpat")), (int32_t)(10)))));
            }
        }
        if (Element_hasAttribute(el, "sprpac")) {
            {
            (e->sprPac = J2C_strkeep(Element_getAttribute(el, "sprpac")));
            }
        }
        J2CList_add(list, (void *)(e));
        }
    }
    return list;
}

/* parcial: 4 TODO */
void XMLBattleAnimationEngine_execute(Context * ctx, AnimEvent * e, int32_t player, int32_t cpu) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (Str_eq("frame", e->type)) {
                {
                if (((e->sprIndex >= 0) || (e->sprAno >= 0))) {
                    {
                    Bitmap * bmp = XMLBattleAnimationEngine_loadSprite(e, (3 + XMLBattleAnimationEngine_currentAttackerSlot));
                    if ((bmp != NULL)) {
                        XMLBattleAnimationEngine_showImage__1(ctx, XMLBattleAnimationEngine_playerLayer, bmp, e);
                    }
                    }
                } else {
                    {
                    XMLBattleAnimationEngine_showImage__0(ctx, XMLBattleAnimationEngine_playerLayer, J2C_concat(J2C_concat(J2C_concat("char", Utility_InttoString(2, player)), "/"), e->image), e);
                    }
                }
                }
            } else if (Str_eq("cpuimage", e->type)) {
                {
                if ((XMLBattleAnimationEngine_SPRITE_DEBUG && J2CList_addUniqueK(XMLBattleAnimationEngine_reportedSprites, (void *)(J2C_strkeep(J2C_concat("run:", Str_valueOfI((int32_t)(e->layer))))), J2C_K_STR))) {
                    Utility_showToast__0(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("XML cpuimage rodando (layer ", Str_valueOfI((int32_t)(e->layer))), ", cpu="), Str_valueOfI((int32_t)(cpu))), ", spr="), Str_valueOfI((int32_t)(e->sprIndex))), ")"), true);
                }
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if (((e->sprIndex >= 0) || (e->sprAno >= 0))) {
                    {
                    Bitmap * bmp = XMLBattleAnimationEngine_loadSprite(e, (3 + (1 - XMLBattleAnimationEngine_currentAttackerSlot)));
                    if ((bmp != NULL)) {
                        XMLBattleAnimationEngine_showImage__1(ctx, XMLBattleAnimationEngine_cpuLayer, bmp, e);
                    }
                    }
                } else {
                    {
                    XMLBattleAnimationEngine_showImage__0(ctx, XMLBattleAnimationEngine_cpuLayer, J2C_concat(J2C_concat(J2C_concat("char", Utility_InttoString(2, cpu)), "/"), e->image), e);
                    }
                }
                if ((e->damage > 0)) {
                    XMLBattleAnimationEngine_applyDamage(e->damage);
                }
                }
            } else if (Str_eq("video", e->type)) {
                {
                XMLBattleAnimationEngine_showVideo(ctx, e);
                }
            }
            if ((e->seId >= 0)) {
                {
                int32_t i = e->seId;
                Thread_start(Thread_new((Task)j2c_tramp_Task_run_0, (void *)(XMLBattleAnimationEngine_anon8_new(i))));
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * e2 = j2c_te1;
                (void)e2;
                J2C_TODO("metodo de objeto sem tipo", "e");
            }
        }
    }
}

/* parcial: 8 TODO */
Bitmap * XMLBattleAnimationEngine_loadSprite(AnimEvent * e, int32_t slot) {
    const char * quem = ((e->sprPac != NULL) ? J2C_concat(e->sprPac, ".pac") : J2C_concat(J2C_concat(J2C_concat(J2C_concat("slot", Str_valueOfI((int32_t)(slot))), "(char "), Str_valueOfI((int32_t)(TCBManajer_LoadData[slot]))), ")"));
    const char * ref = ((e->sprAno >= 0) ? J2C_concat(J2C_concat(J2C_concat("ano ", Str_valueOfI((int32_t)(e->sprAno))), "/"), Str_valueOfI((int32_t)(e->sprPat))) : J2C_concat("spr ", Str_valueOfI((int32_t)(e->sprIndex))));
    Bitmap * volatile bmp = NULL;
    const char * erro = NULL;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (bmp = ((e->sprPac != NULL) ? PacSpriteReader_getSpriteForPac(e->sprPac, e->sprIndex, e->sprAno, e->sprPat) : PacSpriteReader_getSpriteForSlot(slot, e->sprIndex, e->sprAno, e->sprPat)));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                (erro = J2C_ex_toString(t));
                J2C_TODO("metodo de objeto sem tipo", "e");
            }
        }
    }
    if (XMLBattleAnimationEngine_SPRITE_DEBUG) {
        {
        const char * key = J2C_concat(J2C_concat(J2C_concat(J2C_concat(e->type, ":"), quem), ":"), ref);
        if (J2CList_addUniqueK(XMLBattleAnimationEngine_reportedSprites, (void *)(J2C_strkeep(key)), J2C_K_STR)) {
            {
            Utility_showToast__0(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("XML ", e->type), " "), quem), " "), ref), ": "), ((bmp != NULL) ? J2C_concat(J2C_concat(Str_valueOfI((int32_t)(Bitmap_getWidth(bmp))), "x"), Str_valueOfI((int32_t)(Bitmap_getHeight(bmp)))) : J2C_concat("NULO", ((erro != NULL) ? J2C_concat(J2C_concat(" (", erro), ")") : "")))), true);
            }
        }
        }
    }
    if ((bmp == NULL)) {
        J2C_TODO("metodo de objeto sem tipo", "e");
    }
    return bmp;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_applyDamage(int32_t dmg) {
    int32_t target = (1 - XMLBattleAnimationEngine_currentAttackerSlot);
    J2C_TODO("System.println");
    if (((TCBManajer_iTimer == 0) || (TCBManajer_Life[(1 - target)] <= 0))) {
        return;
    }
    (TCBManajer_OldLifeWait[target] = 1);
    (TCBManajer_Life[target] -= dmg);
    if ((TCBManajer_Life[target] < 0)) {
        (TCBManajer_Life[target] = 0);
    }
    if (((TCBManajer_iPlayMode == 2) && (TCBManajer_Life[target] == 0))) {
        (TCBManajer_Life[target] = 1);
    }
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_showImage__0(Context * ctx, FrameLayout * layer, const char * path, AnimEvent * e) {
    Bitmap * original = XMLBattleAnimationEngine_getBitmap(ctx, path);
    if ((original == NULL)) {
        return;
    }
    Bitmap * bmp = original;
    if (((e->cropWidth > 0) && (e->cropHeight > 0))) {
        {
        (bmp = Bitmap_createBitmapSub(original, e->cropX, e->cropY, e->cropWidth, e->cropHeight));
        }
    }
    XMLBattleAnimationEngine_showImage__1(ctx, layer, bmp, e);
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_showImage__1(Context * ctx, FrameLayout * layer, Bitmap * bmp, AnimEvent * e) {
    ImageView * iv = ImageView_new();
    View_setTag(iv, e);
    ImageView_setImageBitmap(iv, bmp);
    View_setAlpha(iv, e->alpha);
    View_setScaleX(iv, (e->scale * XMLBattleAnimationEngine_scaleXFactor));
    View_setScaleY(iv, (e->scale * XMLBattleAnimationEngine_scaleYFactor));
    View_setVisibility(iv, 4);
    const char * key = J2C_concat(J2C_concat(e->type, ":"), Str_valueOfI((int32_t)(e->layer)));
    RotateAnimation * rotateAnim = RotateAnimation_new(0, e->rotation, Animation_RELATIVE_TO_SELF, 0.5f, Animation_RELATIVE_TO_SELF, 0.5f);
    Animation_setDuration(rotateAnim, e->duration);
    Animation_setFillAfter(rotateAnim, e->keep);
    Animation_setInterpolator(rotateAnim, XMLBattleAnimationEngine_getLegacyInterpolator(e->interpolator));
    LayoutParams * lp = LayoutParams_newA(-2, -2);
    XMLBattleAnimationEngine_addLayeredView(layer, iv, lp, e->layer);
    View_post(iv, (Task)j2c_tramp_Task_run_0, (void *)(XMLBattleAnimationEngine_anon9_new(e, iv, key, layer, rotateAnim)));
}

/* completo: 0 TODO */
Interpolator XMLBattleAnimationEngine_getLegacyInterpolator(const char * name) {
    if ((name == NULL)) {
        return LinearInterpolator_new();
    }
    {
        const char *j2c_switch_string_1 = name;
        int32_t j2c_switch_index_1 = -1;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "easeIn") == 0) j2c_switch_index_1 = 0;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "easeOut") == 0) j2c_switch_index_1 = 1;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "easeInOut") == 0) j2c_switch_index_1 = 2;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "bounce") == 0) j2c_switch_index_1 = 3;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "overshoot") == 0) j2c_switch_index_1 = 4;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "linear") == 0) j2c_switch_index_1 = 5;
        switch (j2c_switch_index_1) {
        case 0:
            return AccelerateInterpolator_new(1.0f);
        case 1:
            return DecelerateInterpolator_new(1.0f);
        case 2:
            return AccelerateDecelerateInterpolator_new();
        case 3:
            return BounceInterpolator_new();
        case 4:
            return OvershootInterpolator_new(2.0f);
        case 5:
            return LinearInterpolator_new();
        }
    }
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_showVideo(Context * ctx, AnimEvent * e) {
    VideoView * vv = VideoView_new();
    (XMLBattleAnimationEngine_currentVideoView = vv);
    (XMLBattleAnimationEngine_currentVideoEvent = e);
    LayoutParams * layoutParams = LayoutParams_newA(-1, -1);
    (layoutParams->gravity = Gravity_CENTER);
    ViewGroup_addView(XMLBattleAnimationEngine_videoLayer, vv, layoutParams);
    File * file = AndroidData_getFile(ctx, J2C_concat("Config/xml/", e->videoFile));
    VideoView_setVideoPath(vv, File_getAbsolutePath(file));
    VideoView_setOnPreparedListener(vv, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onPrepared_1, (void *)(XMLBattleAnimationEngine_anon10_new(vv)));
    VideoView_setOnCompletionListener(vv, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(XMLBattleAnimationEngine_anon11_new(vv)));
}

/* completo: 0 TODO */
Bitmap * XMLBattleAnimationEngine_getBitmap(Context * ctx, const char * path) {
    if (J2CMap_has(XMLBattleAnimationEngine_bitmapCache, ((const void *)(path)))) {
        return ((Bitmap *)(J2CMap_get(XMLBattleAnimationEngine_bitmapCache, ((const void *)(path)))));
    }
    Bitmap * bmp = BitmapFactory_decodeFile(File_getAbsolutePath(AndroidData_getFile(ctx, J2C_concat("Config/xml/", path))), NULL);
    if ((bmp != NULL)) {
        J2CMap_putK(XMLBattleAnimationEngine_bitmapCache, ((const void *)((void *)(J2C_strkeep(path)))), (void *)((void *)(bmp)), J2C_K_STR);
    } else {
        Utility_showToast__1("getBitmap: null");
    }
    return bmp;
}

/* completo: 0 TODO */
void XMLBattleAnimationEngine_playSE(Context * ctx, int32_t id) {
    if ((id > 65535)) {
        {
        const char * path = File_getAbsolutePath(AndroidData_getFile(ctx, J2C_concat(J2C_concat("se_", Str_valueOfI((int32_t)(id))), ".ogg")));
        MediaPlayer * mp = MediaPlayer_create(ctx, Uri_parse(path));
        if ((mp == NULL)) {
            return;
        }
        MediaPlayer_setOnCompletionListener(mp, (MediaPlayer_Listener)j2c_tramp_MediaPlayer_Listener_onCompletion_1, (void *)(XMLBattleAnimationEngine_anon12_new()));
        MediaPlayer_start(mp);
        }
    } else {
        {
        TCBManajer_PlaySE2(GlobalWork_getTCBM(Utility_GetGlobalWork()), Utility_GetGlobalWork(), id);
        }
    }
}

/* completo: 0 TODO */
int32_t XMLBattleAnimationEngine_calculateTotalDuration(J2CList * list) {
    int32_t max = 0;
    for (int32_t i = 0; (i < J2CList_size(list)); (i++)) {
        {
        AnimEvent * e = ((AnimEvent *)(J2CList_get(list, i)));
        (max = J2C_maxI(max, (e->start + e->duration)));
        }
    }
    return max;
}

/* completo: 0 TODO */
int32_t XMLBattleAnimationEngine_getInt(Element * e, const char * a, int32_t d) {
    if (Element_hasAttribute(e, a)) {
        return ((int32_t)(J2C_parseIntRadix((const char *)(Element_getAttribute(e, a)), (int32_t)(10))));
    }
    return d;
}

/* completo: 0 TODO */
float XMLBattleAnimationEngine_getFloat(Element * e, const char * a, float d) {
    if (Element_hasAttribute(e, a)) {
        return ((float)(J2C_parseFloat((const char *)(Element_getAttribute(e, a)))));
    }
    return d;
}

void XMLBattleAnimationEngine__clinit(void) {
    XMLBattleAnimationEngine_animationShow = false;
    XMLBattleAnimationEngine_pausegm = false;
    XMLBattleAnimationEngine_blocktouch = false;
    XMLBattleAnimationEngine_animationDialogShow = false;
    XMLBattleAnimationEngine_handler = Handler_new(Looper_getMainLooper());
    XMLBattleAnimationEngine_bitmapCache = J2CMap_new();
    XMLBattleAnimationEngine_baseWidth = 0;
    XMLBattleAnimationEngine_baseHeight = 0;
    XMLBattleAnimationEngine_offsetX = 0.0f;
    XMLBattleAnimationEngine_offsetY = 0.0f;
    XMLBattleAnimationEngine_fitMode = "contain";
    XMLBattleAnimationEngine_scaleFactor = 1.0f;
    XMLBattleAnimationEngine_scaleXFactor = 1.0f;
    XMLBattleAnimationEngine_scaleYFactor = 1.0f;
    XMLBattleAnimationEngine_animationStartTime = 0;
    XMLBattleAnimationEngine_animationOffset = 0;
    XMLBattleAnimationEngine_scheduledRunnables = J2CList_new();
    XMLBattleAnimationEngine_animationHandler = Handler_new(Looper_getMainLooper());
    XMLBattleAnimationEngine_currentVideoView = NULL;
    XMLBattleAnimationEngine_currentVideoEvent = NULL;
    XMLBattleAnimationEngine_eventAbsoluteStart = 0;
    XMLBattleAnimationEngine_exclusiveFrames = false;
    XMLBattleAnimationEngine_lastView = J2CMap_new();
    XMLBattleAnimationEngine_currentAttackerSlot = 0;
    XMLBattleAnimationEngine_SPRITE_DEBUG = true;
    XMLBattleAnimationEngine_reportedSprites = J2CList_new();
}

