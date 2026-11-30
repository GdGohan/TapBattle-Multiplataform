/* j2c v4: offscreen */
#include "j2c_all.h"

const char * offscreen_TAG;
void offscreen___init(offscreen *self) {
    if (!self) return;
    (self->framebuffers[0] = 0);
    (self->colorbuffers[0] = 0);
    (self->depthbuffers[0] = 0);
    (self->tex[0] = 0);
    (self->width = 0);
    (self->height = 0);
}

offscreen *offscreen_new(void) {
    offscreen *self = (offscreen *)J2C_OBJECT_CALLOC(1, sizeof(offscreen));
    if (!self) return NULL;
    self->__cls = offscreen_CLSID;
    self->__coord = J2C_NEWARR(float, 12);
    self->__vertex = J2C_NEWARR(int32_t, 12);
    self->_base = NULL;
    self->_frameBuffer = NULL;
    self->bFOB = true;
    self->colorbuffers = J2C_NEWARR(int32_t, 1);
    self->depthbuffers = J2C_NEWARR(int32_t, 1);
    self->framebuffers = J2C_NEWARR(int32_t, 1);
    self->framebuffersOld = J2C_NEWARR(int32_t, 1);
    self->tex = J2C_NEWARR(int32_t, 1);
    self->texHeight = 512;
    self->texWidth = 1024;
    self->bNeedReinit = false;
    offscreen___init(self);
    return self;
}

/* parcial: 24 TODO */
bool offscreen_Init(offscreen *self, GL10 * gl10, int32_t i, int32_t i2) {
    bool volatile z;
    if ((i <= 512)) {
        {
        (self->texWidth = 512);
        }
    }
    offscreen_Dispose(self, gl10);
    if ((!offscreen_CreateBitmap(self, gl10, self->texWidth, 512))) {
        {
        return false;
        }
    }
    if ((!AndroidGLRender_isDeviceSupportGLES2())) {
        {
        offscreen_Dispose(self, gl10);
        (self->bFOB = false);
        return false;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (self->width = i);
            (self->height = i2);
            J2C_TODO("metodo de objeto sem tipo", "glGenFramebuffers");
            J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
            J2C_TODO("metodo de objeto sem tipo", "glFramebufferTexture2D");
            if ((J2C_TODO("metodo de objeto sem tipo", "glCheckFramebufferStatus") != J2C_TODO("campo de objeto sem tipo", "GL_FRAMEBUFFER_COMPLETE"))) {
                {
                offscreen_Dispose(self, gl10);
                (self->bFOB = false);
                (z = false);
                }
            } else {
                {
                (z = true);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Log_e(offscreen_TAG, J2C_concat("109:", J2C_ex_toString(e)));
                (self->bFOB = false);
                (z = false);
            }
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
    return z;
}

/* completo: 0 TODO */
void offscreen_invalidateGL(offscreen *self) {
    (self->framebuffers[0] = 0);
    (self->colorbuffers[0] = 0);
    (self->depthbuffers[0] = 0);
    (self->tex[0] = 0);
    (self->bFOB = true);
    (self->bNeedReinit = true);
}

/* parcial: 6 TODO */
void offscreen_bind(offscreen *self, GL10 * gl10, GlobalWork * gw) {
    if (self->bNeedReinit) {
        {
        (self->bNeedReinit = false);
        if (((self->width > 0) && (self->height > 0))) {
            {
            offscreen_Init(self, gl10, self->width, self->height);
            }
        }
        }
    }
    if (self->bFOB) {
        {
        J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
        J2C_TODO("metodo de objeto sem tipo", "glViewport");
        }
    }
}

/* parcial: 6 TODO */
void offscreen_bindClear(offscreen *self, GL10 * gl10, GlobalWork * gw) {
    if (self->bFOB) {
        {
        J2C_TODO("metodo de objeto sem tipo", "glBindFramebuffer");
        J2C_TODO("metodo de objeto sem tipo", "glViewport");
        }
    }
}

/* completo: 0 TODO */
void offscreen_draw(offscreen *self, GL10 * gl10, int32_t i, int32_t i2, int32_t i3, int32_t i4) {
    float f = (self->width / ((float)(self->texWidth)));
    float f2 = (self->height / 512.0f);
    (self->__coord[0] = 0.0f);
    (self->__coord[1] = 0.0f);
    (self->__coord[2] = 0.0f);
    (self->__coord[3] = (0.0f + f2));
    (self->__coord[4] = (0.0f + f));
    (self->__coord[5] = (f2 + 0.0f));
    (self->__coord[8] = (f + 0.0f));
    (self->__coord[9] = 0.0f);
    (self->__vertex[0] = i);
    (self->__vertex[1] = i2);
    (self->__vertex[2] = i);
    (self->__vertex[3] = (i2 + i4));
    (self->__vertex[4] = (i + i3));
    (self->__vertex[5] = (i2 + i4));
    (self->__vertex[8] = (i + i3));
    (self->__vertex[9] = i2);
    Graphics2D_drawMode(Graphics2D_getInstance(), gl10, 3);
    Graphics2D_drawTexture__2(Graphics2D_getInstance(), gl10, self->tex[0], self->__vertex, self->__coord);
    Graphics2D_clearMatrix(Graphics2D_getInstance(), gl10);
    Graphics2D_drawMode(Graphics2D_getInstance(), gl10, 0);
}

/* completo: 0 TODO */
bool offscreen_CreateBitmap(offscreen *self, GL10 * gl10, int32_t i, int32_t i2) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((self->_base != NULL)) {
        {
        Bitmap_recycle(self->_base);
        }
    }
    (self->_base = Bitmap_createBitmap(i, i2, Bitmap_Config_ARGB_8888));
    GL10 * g = AndroidGLTexture_glFor(gl10);
    if ((g == NULL)) {
        return false;
    }
    glGenTextures(1, ((GLuint *)(self->tex) + (0)));
    glBindTexture(3553, self->tex[0]);
    GLUtils_texImage2D(3553, 0, self->_base, 0);
    j2c_virt_glTexParameterf_3((void *)(g), 3553, 10241, 9729);
    j2c_virt_glTexParameterf_3((void *)(g), 3553, 10240, 9729);
    j2c_virt_glTexParameterf_3((void *)(g), 3553, 10242, 33071);
    j2c_virt_glTexParameterf_3((void *)(g), 3553, 10243, 33071);
    return true;
}

/* parcial: 6 TODO */
void offscreen_Dispose(offscreen *self, GL10 * gl10) {
    if (self->bFOB) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if ((self->framebuffers[0] != 0)) {
            {
            J2C_TODO("metodo de objeto sem tipo", "glDeleteFramebuffers");
            (self->framebuffers[0] = 0);
            }
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if ((self->colorbuffers[0] != 0)) {
            {
            J2C_TODO("metodo de objeto sem tipo", "glDeleteRenderbuffers");
            (self->colorbuffers[0] = 0);
            }
        }
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if ((self->depthbuffers[0] != 0)) {
            {
            J2C_TODO("metodo de objeto sem tipo", "glDeleteRenderbuffers");
            (self->depthbuffers[0] = 0);
            }
        }
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((self->tex[0] != 0)) {
        {
        GL10 * g = AndroidGLTexture_glFor(gl10);
        if ((g != NULL)) {
            glDeleteTextures(1, ((const GLuint *)(self->tex) + (0)));
        }
        }
    }
    (self->tex[0] = 0);
    if ((self->_base != NULL)) {
        {
        Bitmap_recycle(self->_base);
        (self->_base = NULL);
        }
    }
}

void offscreen__clinit(void) {
    offscreen_TAG = "offscreen";
}

