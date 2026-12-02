/* j2c v4: Effects */
#include "j2c_all.h"

const char * Effects_TAG;
int32_t Effects_check;
J2CList * Effects_animations;
J2CMap * Effects_textureCache;
float * Effects_UV;
bool Effects_ready;
EffectAnimation * Effects_activeAnim;
EffectFrame * Effects_runtimeFrame;
void Effects___init(Effects *self) {
    if (!self) return;
}

Effects *Effects_new(void) {
    Effects *self = (Effects *)J2C_OBJECT_CALLOC(1, sizeof(Effects));
    if (!self) return NULL;
    self->__cls = Effects_CLSID;
    Effects___init(self);
    return self;
}

/* completo: 0 TODO */
void Effects_load(GlobalWork * gw, int32_t backId) {
    Effects_unloadAll();
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Context * ctx = ((gw->context == NULL) ? Utility_activ : gw->context);
            J2CList_addAll(Effects_animations, Effects_parseXml(ctx, backId));
            if ((!(J2CList_size(Effects_animations) == 0))) {
                (Effects_activeAnim = ((EffectAnimation *)(J2CList_get(Effects_animations, 0))));
            }
            Effects_createTextures(gw);
            Effects_precalcFrames();
            (Effects_ready = (!(J2CList_size(Effects_animations) == 0)));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_ef(Effects_TAG, "load failed", e);
                (Effects_ready = false);
            }
        }
    }
}

/* completo: 0 TODO */
void Effects_precalcFrames(void) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(Effects_animations); j2c_iNone++) {
        EffectAnimation * anim = (EffectAnimation *)J2CList_get(Effects_animations, j2c_iNone);
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(anim->frames); j2c_iNone++) {
            EffectFrame * f = (EffectFrame *)J2CList_get(anim->frames, j2c_iNone);
            {
            int32_t w = ((int32_t)((f->width * f->xscale)));
            int32_t h = ((int32_t)((f->height * f->yscale)));
            int32_t x0 = f->xoffset;
            int32_t y0 = f->yoffset;
            int32_t x1 = f->xoffset;
            int32_t y1 = (f->yoffset + h);
            int32_t x2 = (f->xoffset + w);
            int32_t y2 = (f->yoffset + h);
            int32_t x3 = (f->xoffset + w);
            int32_t y3 = f->yoffset;
            if ((f->angle != 0.0f)) {
                {
                double r = ((f->angle) * 0.017453292519943295);
                float cos = ((float)(cosf(r)));
                float sin = ((float)(sinf(r)));
                float px = (f->xoffset + (w * 0.5f));
                float py = (f->yoffset + (h * 0.5f));
                int32_t * ox = J2C_ARRLIT(int32_t, 4, x0, x1, x2, x3);
                int32_t * oy = J2C_ARRLIT(int32_t, 4, y0, y1, y2, y3);
                for (int32_t i = 0; (i < 4); (i++)) {
                    {
                    int32_t rx = ((int32_t)((((cos * (ox[i] - px)) - (sin * (oy[i] - py))) + px)));
                    int32_t ry = ((int32_t)((((sin * (ox[i] - px)) + (cos * (oy[i] - py))) + py)));
                    (ox[i] = rx);
                    (oy[i] = ry);
                    }
                }
                (x0 = ox[0]);
                (y0 = oy[0]);
                (x1 = ox[1]);
                (y1 = oy[1]);
                (x2 = ox[2]);
                (y2 = oy[2]);
                (x3 = ox[3]);
                (y3 = oy[3]);
                }
            }
            (f->localVertex = J2C_NEWARR(int32_t, 10));
            GlobalWork * gw = Utility_GetGlobalWork();
            int32_t x = (gw->iScreenDrawOffsetX - (f->width - 480));
            int32_t y = (gw->iScreenDrawOffsetY - (f->height - gw->iScreenScalHeight));
            (f->localVertex[0] = (x0 + x));
            (f->localVertex[1] = ((-y0) - y));
            (f->localVertex[2] = (x1 + x));
            (f->localVertex[3] = ((-y1) - y));
            (f->localVertex[4] = (x2 + x));
            (f->localVertex[5] = ((-y2) - y));
            (f->localVertex[8] = (x3 + x));
            (f->localVertex[9] = ((-y3) - y));
            }
        }
        }
    }
}

/* completo: 0 TODO */
void Effects_run(GlobalWork * gw, int64_t now) {
    if ((!Effects_ready)) {
        return;
    }
    (Effects_check ^= 1);
    if ((Effects_check == 1)) {
        {
        Effects_update(now);
        Effects_draw(gw, gw->gl);
        }
    }
}

/* completo: 0 TODO */
bool Effects_update(int64_t now) {
    if (((Effects_activeAnim == NULL) || (J2CList_size(Effects_activeAnim->frames) == 0))) {
        return false;
    }
    EffectFrame * f = ((EffectFrame *)(J2CList_get(Effects_activeAnim->frames, Effects_activeAnim->currentFrame)));
    if ((Effects_activeAnim->lastFrameTime == 0)) {
        (Effects_activeAnim->lastFrameTime = now);
    }
    if (((now - Effects_activeAnim->lastFrameTime) >= f->duration)) {
        {
        (Effects_activeAnim->currentFrame++);
        (Effects_activeAnim->lastFrameTime = now);
        if ((Effects_activeAnim->currentFrame >= J2CList_size(Effects_activeAnim->frames))) {
            {
            if ((Effects_activeAnim->loop == 1)) {
                (Effects_activeAnim->currentFrame = 0);
            } else {
                (Effects_activeAnim->currentFrame = (J2CList_size(Effects_activeAnim->frames) - 1));
            }
            }
        }
        (Effects_runtimeFrame = ((EffectFrame *)(J2CList_get(Effects_activeAnim->frames, Effects_activeAnim->currentFrame))));
        return true;
        }
    }
    return false;
}

/* completo: 0 TODO */
void Effects_draw(GlobalWork * gw, GL10 * gl) {
    if (Effects_ready) {
        (Effects_ready = (!(J2CList_size(Effects_animations) == 0)));
    }
    if ((!Effects_ready)) {
        return;
    }
    Graphics2D * g2d = Graphics2D_getInstance();
    if ((Effects_runtimeFrame != NULL)) {
        {
        Graphics2D_drawMode(g2d, gl, Effects_mapBlendMode(Effects_runtimeFrame->blendMode));
        Graphics2D_setColor(g2d, gl, Effects_runtimeFrame->colorR, Effects_runtimeFrame->colorG, Effects_runtimeFrame->colorB, Effects_runtimeFrame->colorA);
        Graphics2D_drawTexture__2(g2d, gl, Effects_runtimeFrame->textureId, Effects_runtimeFrame->localVertex, Effects_UV);
        }
    }
    Graphics2D_drawMode(g2d, gl, 0);
}

/* completo: 0 TODO */
J2CList * Effects_parseXml(Context * ctx, int32_t backId) {
    J2CList * list = J2CList_new();
    const char * dir = J2C_concat("effects/Back", Utility_InttoString(2, backId));
    File * xml = AndroidData_getFile(ctx, J2C_concat(dir, "/effects.xml"));
    if (((xml == NULL) || (!File_exists(xml)))) {
        return list;
    }
    BufferedReader * br = BufferedReader_newFileReader(FileReader_new(xml));
    const char * line = NULL;
    EffectAnimation * anim = NULL;
    EffectFrame * frame = NULL;
    while (((line = BufferedReader_readLine(br)) != NULL)) {
        {
        (line = Str_trim(line));
        if (Str_startsWith(line, "<animation")) {
            {
            (anim = EffectAnimation_new());
            const char * loop = Effects_findAttr(line, "loop");
            (anim->loop = ((loop != NULL) ? ((int32_t)(J2C_parseIntRadix((const char *)(loop), (int32_t)(10)))) : 1));
            J2CList_add(list, (void *)(anim));
            }
        } else if ((Str_startsWith(line, "<frame") && (anim != NULL))) {
            {
            (frame = EffectFrame_new());
            (frame->imageName = J2C_strkeep(J2C_concat(J2C_concat(dir, "/"), Effects_findAttr(line, "image"))));
            (frame->xoffset = Effects_parseInt(line, "xoffset", 0));
            (frame->yoffset = Effects_parseInt(line, "yoffset", 0));
            (frame->duration = Effects_parseInt(line, "duration", 1));
            J2CList_add(anim->frames, (void *)(frame));
            }
        }
        }
    }
    BufferedReader_close(br);
    return list;
}

/* completo: 0 TODO */
void Effects_createTextures(GlobalWork * gw) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(Effects_animations); j2c_iNone++) {
        EffectAnimation * anim = (EffectAnimation *)J2CList_get(Effects_animations, j2c_iNone);
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(anim->frames); j2c_iNone++) {
            EffectFrame * f = (EffectFrame *)J2CList_get(anim->frames, j2c_iNone);
            {
            if (J2CMap_has(Effects_textureCache, ((const void *)(f->imageName)))) {
                {
                AndroidGLTexture * t = ((AndroidGLTexture *)(J2CMap_get(Effects_textureCache, ((const void *)(f->imageName)))));
                (f->texture = t);
                (f->textureId = AndroidGLTexture_GetImage(t));
                (f->width = AndroidGLTexture_GetWidth(t));
                (f->height = AndroidGLTexture_GetHeight(t));
                continue;
                }
            }
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_Exception };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    int8_t * data = Utility_readDataRaw(gw->context, f->imageName);
                    if (data == NULL) {
                        Log_w("Effects", J2C_concat("frame de efeito ausente: ", f->imageName));
                        J2C_ex_pop(&j2c_tf1);
                        continue;
                    }
                    AndroidGLTexture * tex = AndroidGLTexture_new__1();
                    AndroidGLTexture_loadTexture__4(tex, gw->gl, data, 0, J2C_ALEN(data), false);
                    (f->texture = tex);
                    (f->textureId = AndroidGLTexture_GetImage(tex));
                    (f->width = AndroidGLTexture_GetWidth(tex));
                    (f->height = AndroidGLTexture_GetHeight(tex));
                    J2CMap_putK(Effects_textureCache, ((const void *)((void *)(J2C_strkeep(f->imageName)))), (void *)((void *)(tex)), J2C_K_STR);
                    J2C_ex_pop(&j2c_tf1);
                } else {
                    void *j2c_te1 = j2c_tf1.exc;
                    if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                        void * e = j2c_te1;
                        (void)e;
                    }
                }
            }
            }
        }
        }
    }
}

/* completo: 0 TODO */
int32_t Effects_mapBlendMode(int32_t m) {
    return (((m >= 0) && (m <= 3)) ? m : 0);
}

/* completo: 0 TODO */
const char * Effects_findAttr(const char * s, const char * a) {
    const char * k = J2C_concat(a, "=\"");
    int32_t i = Str_indexOf(s, k);
    if ((i < 0)) {
        return NULL;
    }
    int32_t e = Str_indexOfCharFrom(s, '"', (i + Str_len(k)));
    return Str_sub2(s, (i + Str_len(k)), e);
}

/* completo: 0 TODO */
int32_t Effects_parseInt(const char * s, const char * a, int32_t d) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * v = Effects_findAttr(s, a);
            int32_t j2c_return_2 = ((v == NULL) ? d : ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return d;
            }
        }
    }
}

/* completo: 0 TODO */
void Effects_unloadAll(void) {
    J2CMap_clear(Effects_textureCache);
    J2CList_clear(Effects_animations);
    (Effects_activeAnim = NULL);
    (Effects_runtimeFrame = NULL);
    (Effects_ready = false);
}

void Effects__clinit(void) {
    Effects_TAG = "Effects";
    Effects_animations = J2CList_new();
    Effects_textureCache = J2CMap_new();
    Effects_UV = J2C_ARRLIT(float, 10, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f);
}

