/* j2c v4: ShadowBlob */
#include "j2c_all.h"

bool ShadowBlob_battle;
bool ShadowBlob_loaded;
bool ShadowBlob_use;
bool ShadowBlob_reflection;
int32_t ShadowBlob_width;
int32_t ShadowBlob_height;
int32_t ShadowBlob_alpha;
int32_t ShadowBlob_yOffset;
int32_t ShadowBlob_fadeDist;
int32_t ShadowBlob_minScale;
const char * ShadowBlob_image;
AndroidGLTexture * ShadowBlob_tex;
int32_t ShadowBlob_texW;
int32_t ShadowBlob_texH;
int32_t ShadowBlob_frame;
int32_t * ShadowBlob_drawnFrame;
void ShadowBlob___init(ShadowBlob *self) {
    if (!self) return;
}

ShadowBlob *ShadowBlob_new(void) {
    ShadowBlob *self = (ShadowBlob *)J2C_OBJECT_CALLOC(1, sizeof(ShadowBlob));
    if (!self) return NULL;
    self->__cls = ShadowBlob_CLSID;
    ShadowBlob___init(self);
    return self;
}

/* parcial: 2 TODO */
void ShadowBlob_load(void) {
    if (ShadowBlob_loaded) {
        return;
    }
    (ShadowBlob_loaded = true);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * f = Utility_getFile("Config/NewShadow.dac");
            if ((!File_exists(f))) {
                J2C_ex_pop(&j2c_tf1);
                return;
            }
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(f));
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                (line = Str_trim(line));
                if (((((Str_len(line) == 0) || Str_startsWith(line, "//")) || Str_startsWith(line, ";")) || Str_startsWith(line, "#"))) {
                    continue;
                }
                int32_t eq = Str_indexOfC(line, '=');
                if ((eq < 0)) {
                    continue;
                }
                const char * k = Str_toLower(Str_trim(Str_sub2(line, 0, eq)));
                const char * v = Str_trim(Str_sub(line, (eq + 1)));
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_NumberFormatException };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        if (Str_eq(k, "useshadow")) {
                            (ShadowBlob_use = Str_eqIC(v, "true"));
                        } else if (Str_eq(k, "shadowmode")) {
                            (ShadowBlob_reflection = Str_eqIC(v, "reflection"));
                        } else if (Str_eq(k, "shadowwidth")) {
                            (ShadowBlob_width = J2C_maxI(4, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
                        } else if (Str_eq(k, "shadowheight")) {
                            (ShadowBlob_height = J2C_maxI(2, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
                        } else if (Str_eq(k, "shadowalpha")) {
                            (ShadowBlob_alpha = J2C_maxI(0, J2C_minI(255, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))))));
                        } else if (Str_eq(k, "shadowyoffset")) {
                            (ShadowBlob_yOffset = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                        } else if (Str_eq(k, "shadowfadedist")) {
                            (ShadowBlob_fadeDist = J2C_maxI(1, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
                        } else if (Str_eq(k, "shadowminscale")) {
                            (ShadowBlob_minScale = J2C_maxI(0, J2C_minI(100, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))))));
                        } else if (Str_eq(k, "shadowimage")) {
                            (ShadowBlob_image = J2C_strkeep(v));
                        }
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        if (J2C_ex_is(j2c_te2, J2C_EX_NumberFormatException)) {
                            void * ignored = j2c_te2;
                            (void)ignored;
                        }
                    }
                }
                }
            }
            BufferedReader_close(br);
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
bool ShadowBlob_reflectionMode(void) {
    ShadowBlob_load();
    return (ShadowBlob_use && ShadowBlob_reflection);
}

/* completo: 0 TODO */
bool ShadowBlob_enabled(void) {
    ShadowBlob_load();
    return (ShadowBlob_use && (!ShadowBlob_reflection));
}

/* completo: 0 TODO */
void ShadowBlob_newFrame(void) {
    (ShadowBlob_frame++);
}

/* O port nunca perde o contexto GL; GLES20.glIsTexture nao existe aqui (era um J2C_TODO que dava false), o que recriava a textura da sombra
 * (bitmap 64x32 + textura) TODO quadro: vazamento de ~17 KB/quadro e custo extra. So confere se a textura existe. */
/* O port nunca perde o contexto GL; GLES20.glIsTexture nao existe aqui (era um J2C_TODO que dava false), o que recriava a textura da sombra
 * (bitmap 64x32 + textura) TODO quadro: vazamento de ~17 KB/quadro e custo extra. So confere se a textura existe. */
bool ShadowBlob_texValid(void) {
    return (ShadowBlob_tex != NULL) && (AndroidGLTexture_GetImage(ShadowBlob_tex) != 0);
}

/* parcial: 4 TODO */
void ShadowBlob_ensureTexture(GL10 * gl) {
    if (ShadowBlob_texValid()) {
        return;
    }
    Bitmap * bmp = NULL;
    if ((Str_len(ShadowBlob_image) > 0)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        File * f = Utility_getFile(ShadowBlob_image);
        if (File_exists(f)) {
            (bmp = J2C_TODO("metodo de objeto sem tipo", "decodeFile"));
        }
        }
    }
    if ((bmp == NULL)) {
        (bmp = ShadowBlob_makeEllipse(64, 32));
    }
    (ShadowBlob_texW = Bitmap_getWidth(bmp));
    (ShadowBlob_texH = Bitmap_getHeight(bmp));
    (ShadowBlob_tex = AndroidGLTexture_new__1());
    AndroidGLTexture_loadTexture__1(ShadowBlob_tex, gl, bmp, true);
    Bitmap_recycle(bmp);
}

/* parcial: 1 TODO */
Bitmap * ShadowBlob_makeEllipse(int32_t w, int32_t h) {
    Bitmap * b = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888);
    float cx = ((w - 1) / 2.0f);
    float cy = ((h - 1) / 2.0f);
    int32_t * px = J2C_NEWARR(int32_t, (w * h));
    for (int32_t y = 0; (y < h); (y++)) {
        {
        for (int32_t x = 0; (x < w); (x++)) {
            {
            float dx = ((x - cx) / (w / 2.0f));
            float dy = ((y - cy) / (h / 2.0f));
            float r = ((float)(sqrt(((dx * dx) + (dy * dy)))));
            float a = ((r >= 1.0f) ? 0.0f : ((r < 0.55f) ? 1.0f : ((1.0f - r) / 0.45f)));
            (px[((y * w) + x)] = J2C_TODO("API externa sem stub", "Color.argb"));
            }
        }
        }
    }
    Bitmap_setPixels(b, px, 0, w, 0, 0, w, h);
    return b;
}

/* completo: 0 TODO */
void ShadowBlob_draw(GlobalWork * gw, int32_t p) {
    if ((((((p < 0) || (p > 1)) || (!ShadowBlob_battle)) || (!ShadowBlob_enabled())) || (ShadowBlob_drawnFrame[p] == ShadowBlob_frame))) {
        return;
    }
    (ShadowBlob_drawnFrame[p] = ShadowBlob_frame);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((TCBManajer_PlayerYLimit[p] == 0)) {
                J2C_ex_pop(&j2c_tf1);
                return;
            }
            ShadowBlob_ensureTexture(gw->gl);
            if ((!ShadowBlob_texValid())) {
                J2C_ex_pop(&j2c_tf1);
                return;
            }
            int32_t volatile air = ((TCBManajer_PlayerYPos[p] - TCBManajer_PlayerYLimit[p]) >> 16);
            if ((air < 0)) {
                (air = 0);
            }
            float t = fminf(1.0f, (air / ((float)(ShadowBlob_fadeDist))));
            float k = (1.0f - (t * (1.0f - (ShadowBlob_minScale / 100.0f))));
            int32_t w = J2C_maxI(2, ((int32_t)((ShadowBlob_width * k))));
            int32_t h = J2C_maxI(1, ((int32_t)((ShadowBlob_height * k))));
            int32_t a = J2C_maxI(0, J2C_minI(255, ((int32_t)((ShadowBlob_alpha * k)))));
            int32_t gx = (((TCBManajer_PlayerXPos[p] - TCBManajer_iBackXPos) >> 16) + gw->iScreenDrawOffsetX);
            int32_t gy = ((((TCBManajer_PlayerYLimit[p] - TCBManajer_iBackYPos) >> 16) + gw->iScreenDrawOffsetY) + ShadowBlob_yOffset);
            Graphics2D * g = Graphics2D_getInstance();
            Graphics2D_drawMode(g, gw->gl, ((a >= 255) ? 3 : 0));
            Graphics2D_setColorGl(g, gw->gl, 255, 255, 255, a);
            Graphics2D_drawTexture__0(g, gw->gl, AndroidGLTexture_GetImage(ShadowBlob_tex), (gx - (w / 2)), (gy - (h / 2)), w, h, 0.0f, 0.0f, 1.0f, 1.0f);
            Graphics2D_setColorGl(g, gw->gl, 255, 255, 255, 255);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
            }
        }
    }
}

void ShadowBlob__clinit(void) {
    ShadowBlob_battle = false;
    ShadowBlob_loaded = false;
    ShadowBlob_use = false;
    ShadowBlob_reflection = false;
    ShadowBlob_width = 64;
    ShadowBlob_height = 16;
    ShadowBlob_alpha = 110;
    ShadowBlob_yOffset = 0;
    ShadowBlob_fadeDist = 120;
    ShadowBlob_minScale = 40;
    ShadowBlob_image = "";
    ShadowBlob_tex = NULL;
    ShadowBlob_texW = 64;
    ShadowBlob_texH = 32;
    ShadowBlob_frame = 0;
    ShadowBlob_drawnFrame = J2C_ARRLIT(int32_t, 2, (-1), (-1));
}

