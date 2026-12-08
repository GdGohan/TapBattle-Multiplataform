/* j2c v4: GL20 */
#include "j2c_all.h"

const char * GL20_TAG;
int32_t GL20_MAX_LIGHTS;
void GL20___init(GL20 *self) {
    if (!self) return;
    J2C_TODO("API externa sem stub", "Matrix.setIdentityM");
    J2C_TODO("API externa sem stub", "Matrix.setIdentityM");
    J2C_TODO("API externa sem stub", "Matrix.setIdentityM");
    for (int32_t i = 0; (i < GL20_MAX_LIGHTS); (i++)) {
        {
        (self->lightEnabled[i] = false);
        float d = ((i == 0) ? 1.0f : 0.0f);
        (self->lightAmbient[i][3] = 1.0f);
        (self->lightDiffuse[i][0] = (self->lightDiffuse[i][1] = (self->lightDiffuse[i][2] = d)));
        (self->lightDiffuse[i][3] = 1.0f);
        (self->lightSpecular[i][0] = (self->lightSpecular[i][1] = (self->lightSpecular[i][2] = d)));
        (self->lightSpecular[i][3] = 1.0f);
        (self->lightPosition[i][2] = 1.0f);
        }
    }
}

GL20 *GL20_new(void) {
    GL20 *self = (GL20 *)J2C_OBJECT_CALLOC(1, sizeof(GL20));
    if (!self) return NULL;
    self->__cls = GL20_CLSID;
    self->projectionMatrix = J2C_NEWARR(float, 16);
    self->modelViewMatrix = J2C_NEWARR(float, 16);
    self->textureMatrix = J2C_NEWARR(float, 16);
    self->mvpMatrix = J2C_NEWARR(float, 16);
    self->normalMatrix4 = J2C_NEWARR(float, 16);
    self->tmp16 = J2C_NEWARR(float, 16);
    self->normalMat3 = J2C_NEWARR(float, 9);
    self->matrixMode = 5888;
    self->projectionStack = J2CList_new();
    self->modelViewStack = J2CList_new();
    self->textureStack = J2CList_new();
    self->vertexPtr = Ptr_new();
    self->colorPtr = Ptr_new();
    self->normalPtr = Ptr_new();
    self->texPtr = Ptr_new();
    self->vertexEnabled = false;
    self->colorEnabled = false;
    self->normalEnabled = false;
    self->texEnabled = false;
    self->shaderProgram = (-1);
    self->uLightOn = J2C_NEWARR(int32_t, 8);
    self->uLightAmb = J2C_NEWARR(int32_t, 8);
    self->uLightDiff = J2C_NEWARR(int32_t, 8);
    self->uLightPos = J2C_NEWARR(int32_t, 8);
    self->boundTexture = 0;
    self->texture2dEnabled = false;
    self->lightingEnabled = false;
    self->alphaTestEnabled = false;
    self->fogEnabled = false;
    self->alphaFunc = 519;
    self->alphaRef = 0.0f;
    self->pointSize = 1.0f;
    self->lightEnabled = J2C_NEWARR(bool, GL20_MAX_LIGHTS);
    self->lightAmbient = J2C_NEWARR2(float *, GL20_MAX_LIGHTS, 4);
    self->lightDiffuse = J2C_NEWARR2(float *, GL20_MAX_LIGHTS, 4);
    self->lightSpecular = J2C_NEWARR2(float *, GL20_MAX_LIGHTS, 4);
    self->lightPosition = J2C_NEWARR2(float *, GL20_MAX_LIGHTS, 4);
    self->matShininess = 0;
    GL20___init(self);
    return self;
}

/* completo: 0 TODO */
float * GL20_cur(GL20 *self) {
    if ((self->matrixMode == 5888)) {
        return self->modelViewMatrix;
    }
    if ((self->matrixMode == 5889)) {
        return self->projectionMatrix;
    }
    return self->textureMatrix;
}

/* completo: 0 TODO */
J2CList * GL20_curStack(GL20 *self) {
    if ((self->matrixMode == 5888)) {
        return self->modelViewStack;
    }
    if ((self->matrixMode == 5889)) {
        return self->projectionStack;
    }
    return self->textureStack;
}

/* completo: 0 TODO */
void GL20_glMatrixMode(GL20 *self, int32_t mode) {
    (self->matrixMode = mode);
}

/* parcial: 1 TODO */
void GL20_glLoadIdentity(GL20 *self) {
    J2C_TODO("API externa sem stub", "Matrix.setIdentityM");
}

/* completo: 0 TODO */
void GL20_glPushMatrix(GL20 *self) {
    J2CList_addAt(GL20_curStack(self), 0, (void *)(J2C_arrcopyOf(GL20_cur(self), (int32_t)J2C_ALEN(GL20_cur(self)), sizeof(*(GL20_cur(self))))));
}

/* completo: 0 TODO */
void GL20_glPopMatrix(GL20 *self) {
    J2CList * s = GL20_curStack(self);
    if ((!(J2CList_size(s) == 0))) {
        J2C_arraycopy(J2CList_pollFirst(s), 0, GL20_cur(self), 0, 16, sizeof(*(GL20_cur(self))));
    }
}

/* parcial: 1 TODO */
void GL20_glTranslatef(GL20 *self, float x, float y, float z) {
    J2C_TODO("API externa sem stub", "Matrix.translateM");
}

/* parcial: 1 TODO */
void GL20_glRotatef(GL20 *self, float angle, float x, float y, float z) {
    J2C_TODO("API externa sem stub", "Matrix.rotateM");
}

/* parcial: 1 TODO */
void GL20_glScalef(GL20 *self, float x, float y, float z) {
    J2C_TODO("API externa sem stub", "Matrix.scaleM");
}

/* completo: 0 TODO */
void GL20_glLoadMatrixf__0(GL20 *self, float * m, int32_t offset) {
    J2C_arraycopy(m, offset, GL20_cur(self), 0, 16, sizeof(*(GL20_cur(self))));
}

/* completo: 0 TODO */
void GL20_glLoadMatrixf__1(GL20 *self, FloatBuffer * b) {
    int32_t p = FloatBuffer_position(b);
    FloatBuffer_getBuf(b, self->tmp16, 0, 16);
    FloatBuffer_positionSet(b, p);
    GL20_glLoadMatrixf__0(self, self->tmp16, 0);
}

/* parcial: 1 TODO */
void GL20_glMultMatrixf__0(GL20 *self, float * m, int32_t offset) {
    float * c = GL20_cur(self);
    J2C_TODO("API externa sem stub", "Matrix.multiplyMM");
    J2C_arraycopy(self->tmp16, 0, c, 0, 16, sizeof(*(c)));
}

/* completo: 0 TODO */
void GL20_glMultMatrixf__1(GL20 *self, FloatBuffer * b) {
    float * m = J2C_NEWARR(float, 16);
    int32_t p = FloatBuffer_position(b);
    FloatBuffer_getBuf(b, m, 0, 16);
    FloatBuffer_positionSet(b, p);
    GL20_glMultMatrixf__0(self, m, 0);
}

/* parcial: 1 TODO */
void GL20_glOrthof(GL20 *self, float l, float r, float b, float t, float n, float f) {
    float * o = J2C_NEWARR(float, 16);
    J2C_TODO("API externa sem stub", "Matrix.orthoM");
    GL20_glMultMatrixf__0(self, o, 0);
}

/* parcial: 1 TODO */
void GL20_glFrustumf(GL20 *self, float l, float r, float b, float t, float n, float f) {
    float * o = J2C_NEWARR(float, 16);
    J2C_TODO("API externa sem stub", "Matrix.frustumM");
    GL20_glMultMatrixf__0(self, o, 0);
}

/* completo: 0 TODO */
float GL20_fx(int32_t v) {
    return (v / 65536.0f);
}

/* completo: 0 TODO */
void GL20_glTranslatex(GL20 *self, int32_t x, int32_t y, int32_t z) {
    GL20_glTranslatef(self, GL20_fx(x), GL20_fx(y), GL20_fx(z));
}

/* completo: 0 TODO */
void GL20_glRotatex(GL20 *self, int32_t a, int32_t x, int32_t y, int32_t z) {
    GL20_glRotatef(self, GL20_fx(a), GL20_fx(x), GL20_fx(y), GL20_fx(z));
}

/* completo: 0 TODO */
void GL20_glScalex(GL20 *self, int32_t x, int32_t y, int32_t z) {
    GL20_glScalef(self, GL20_fx(x), GL20_fx(y), GL20_fx(z));
}

/* completo: 0 TODO */
void GL20_glOrthox(GL20 *self, int32_t l, int32_t r, int32_t b, int32_t t, int32_t n, int32_t f) {
    GL20_glOrthof(self, GL20_fx(l), GL20_fx(r), GL20_fx(b), GL20_fx(t), GL20_fx(n), GL20_fx(f));
}

/* completo: 0 TODO */
void GL20_glFrustumx(GL20 *self, int32_t l, int32_t r, int32_t b, int32_t t, int32_t n, int32_t f) {
    GL20_glFrustumf(self, GL20_fx(l), GL20_fx(r), GL20_fx(b), GL20_fx(t), GL20_fx(n), GL20_fx(f));
}

/* completo: 0 TODO */
void GL20_glLoadMatrixx__0(GL20 *self, int32_t * m, int32_t o) {
    float * f = J2C_NEWARR(float, 16);
    for (int32_t i = 0; (i < 16); (i++)) {
        (f[i] = GL20_fx(m[(o + i)]));
    }
    GL20_glLoadMatrixf__0(self, f, 0);
}

/* completo: 0 TODO */
void GL20_glLoadMatrixx__1(GL20 *self, IntBuffer * b) {
    float * f = J2C_NEWARR(float, 16);
    int32_t p = IntBuffer_position(b);
    for (int32_t i = 0; (i < 16); (i++)) {
        (f[i] = GL20_fx(IntBuffer_get(b, (p + i))));
    }
    GL20_glLoadMatrixf__0(self, f, 0);
}

/* completo: 0 TODO */
void GL20_glMultMatrixx__0(GL20 *self, int32_t * m, int32_t o) {
    float * f = J2C_NEWARR(float, 16);
    for (int32_t i = 0; (i < 16); (i++)) {
        (f[i] = GL20_fx(m[(o + i)]));
    }
    GL20_glMultMatrixf__0(self, f, 0);
}

/* completo: 0 TODO */
void GL20_glMultMatrixx__1(GL20 *self, IntBuffer * b) {
    float * f = J2C_NEWARR(float, 16);
    int32_t p = IntBuffer_position(b);
    for (int32_t i = 0; (i < 16); (i++)) {
        (f[i] = GL20_fx(IntBuffer_get(b, (p + i))));
    }
    GL20_glMultMatrixf__0(self, f, 0);
}

/* parcial: 4 TODO */
void GL20_setCap(GL20 *self, int32_t cap, bool on) {
    switch (cap) {
    case 3553:
        (self->texture2dEnabled = on);
        return;
    case 2896:
        (self->lightingEnabled = on);
        return;
    case 3008:
        (self->alphaTestEnabled = on);
        return;
    case 2912:
        (self->fogEnabled = on);
        return;
    case 3042:
    case 2884:
    case 2929:
    case 3024:
    case 3089:
    case 2960:
    case 32823:
    case 32926:
    case 32928:
        if (on) {
            J2C_TODO("metodo de objeto sem tipo", "glEnable");
        } else {
            J2C_TODO("metodo de objeto sem tipo", "glDisable");
        }
        return;
    default:
        if (((cap >= 16384) && (cap < (16384 + GL20_MAX_LIGHTS)))) {
            (self->lightEnabled[(cap - 16384)] = on);
        }
    }
}

/* completo: 0 TODO */
void GL20_glEnable(GL20 *self, int32_t cap) {
    GL20_setCap(self, cap, true);
}

/* completo: 0 TODO */
void GL20_glDisable(GL20 *self, int32_t cap) {
    GL20_setCap(self, cap, false);
}

/* parcial: 2 TODO */
void GL20_glBlendFunc(GL20 *self, int32_t sf, int32_t df) {
    J2C_TODO("metodo de objeto sem tipo", "glBlendFunc");
}

/* parcial: 2 TODO */
void GL20_glDepthMask(GL20 *self, bool flag) {
    J2C_TODO("metodo de objeto sem tipo", "glDepthMask");
}

/* parcial: 2 TODO */
void GL20_glDepthFunc(GL20 *self, int32_t f) {
    J2C_TODO("metodo de objeto sem tipo", "glDepthFunc");
}

/* parcial: 2 TODO */
void GL20_glCullFace(GL20 *self, int32_t mode) {
    J2C_TODO("metodo de objeto sem tipo", "glCullFace");
}

/* parcial: 2 TODO */
void GL20_glFrontFace(GL20 *self, int32_t mode) {
    J2C_TODO("metodo de objeto sem tipo", "glFrontFace");
}

/* completo: 0 TODO */
void GL20_glAlphaFunc(GL20 *self, int32_t func, float ref) {
    (self->alphaFunc = func);
    (self->alphaRef = ref);
}

/* completo: 0 TODO */
void GL20_glAlphaFuncx(GL20 *self, int32_t func, int32_t ref) {
    GL20_glAlphaFunc(self, func, GL20_fx(ref));
}

/* parcial: 2 TODO */
void GL20_glColorMask(GL20 *self, bool r, bool g, bool b, bool a) {
    J2C_TODO("metodo de objeto sem tipo", "glColorMask");
}

/* parcial: 2 TODO */
void GL20_glScissor(GL20 *self, int32_t x, int32_t y, int32_t w, int32_t h) {
    J2C_TODO("metodo de objeto sem tipo", "glScissor");
}

/* parcial: 2 TODO */
void GL20_glStencilFunc(GL20 *self, int32_t f, int32_t r, int32_t m) {
    J2C_TODO("metodo de objeto sem tipo", "glStencilFunc");
}

/* parcial: 2 TODO */
void GL20_glStencilMask(GL20 *self, int32_t m) {
    J2C_TODO("metodo de objeto sem tipo", "glStencilMask");
}

/* parcial: 2 TODO */
void GL20_glStencilOp(GL20 *self, int32_t a, int32_t b, int32_t c) {
    J2C_TODO("metodo de objeto sem tipo", "glStencilOp");
}

/* parcial: 2 TODO */
void GL20_glClearStencil(GL20 *self, int32_t s) {
    J2C_TODO("metodo de objeto sem tipo", "glClearStencil");
}

/* parcial: 2 TODO */
void GL20_glLineWidth(GL20 *self, float w) {
    J2C_TODO("metodo de objeto sem tipo", "glLineWidth");
}

/* parcial: 2 TODO */
void GL20_glLineWidthx(GL20 *self, int32_t w) {
    J2C_TODO("metodo de objeto sem tipo", "glLineWidth");
}

/* parcial: 2 TODO */
void GL20_glPolygonOffset(GL20 *self, float f, float u) {
    J2C_TODO("metodo de objeto sem tipo", "glPolygonOffset");
}

/* parcial: 2 TODO */
void GL20_glPolygonOffsetx(GL20 *self, int32_t f, int32_t u) {
    J2C_TODO("metodo de objeto sem tipo", "glPolygonOffset");
}

/* parcial: 2 TODO */
void GL20_glSampleCoverage(GL20 *self, float v, bool inv) {
    J2C_TODO("metodo de objeto sem tipo", "glSampleCoverage");
}

/* parcial: 2 TODO */
void GL20_glSampleCoveragex(GL20 *self, int32_t v, bool inv) {
    J2C_TODO("metodo de objeto sem tipo", "glSampleCoverage");
}

/* parcial: 2 TODO */
void GL20_glDepthRangef(GL20 *self, float n, float f) {
    J2C_TODO("metodo de objeto sem tipo", "glDepthRangef");
}

/* parcial: 2 TODO */
void GL20_glDepthRangex(GL20 *self, int32_t n, int32_t f) {
    J2C_TODO("metodo de objeto sem tipo", "glDepthRangef");
}

/* parcial: 2 TODO */
void GL20_glClearDepthf(GL20 *self, float d) {
    J2C_TODO("metodo de objeto sem tipo", "glClearDepthf");
}

/* parcial: 2 TODO */
void GL20_glClearDepthx(GL20 *self, int32_t d) {
    J2C_TODO("metodo de objeto sem tipo", "glClearDepthf");
}

/* completo: 0 TODO */
void GL20_glPointSize(GL20 *self, float s) {
    (self->pointSize = s);
}

/* completo: 0 TODO */
void GL20_glPointSizex(GL20 *self, int32_t s) {
    (self->pointSize = GL20_fx(s));
}

/* completo: 0 TODO */
void GL20_glShadeModel(GL20 *self, int32_t mode) {
}

/* parcial: 4 TODO */
void GL20_glHint(GL20 *self, int32_t target, int32_t mode) {
    if ((target == J2C_TODO("campo de objeto sem tipo", "GL_GENERATE_MIPMAP_HINT"))) {
        J2C_TODO("metodo de objeto sem tipo", "glHint");
    }
}

/* completo: 0 TODO */
void GL20_glLogicOp(GL20 *self, int32_t op) {
}

/* parcial: 2 TODO */
void GL20_glFlush(GL20 *self) {
    J2C_TODO("metodo de objeto sem tipo", "glFlush");
}

/* parcial: 2 TODO */
void GL20_glFinish(GL20 *self) {
    J2C_TODO("metodo de objeto sem tipo", "glFinish");
}

/* parcial: 2 TODO */
int32_t GL20_glGetError(GL20 *self) {
    return J2C_TODO("metodo de objeto sem tipo", "glGetError");
}

/* parcial: 2 TODO */
const char * GL20_glGetString(GL20 *self, int32_t name) {
    return J2C_TODO("metodo de objeto sem tipo", "glGetString");
}

/* parcial: 2 TODO */
void GL20_glGetIntegerv__0(GL20 *self, int32_t pname, int32_t * params, int32_t offset) {
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
}

/* parcial: 2 TODO */
void GL20_glGetIntegerv__1(GL20 *self, int32_t pname, IntBuffer * params) {
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
}

/* parcial: 2 TODO */
void GL20_glPixelStorei(GL20 *self, int32_t pname, int32_t param) {
    J2C_TODO("metodo de objeto sem tipo", "glPixelStorei");
}

/* completo: 0 TODO */
void GL20_glColor4f(GL20 *self, float r, float g, float b, float a) {
    (self->curColor[0] = r);
    (self->curColor[1] = g);
    (self->curColor[2] = b);
    (self->curColor[3] = a);
}

/* completo: 0 TODO */
void GL20_glColor4x(GL20 *self, int32_t r, int32_t g, int32_t b, int32_t a) {
    GL20_glColor4f(self, GL20_fx(r), GL20_fx(g), GL20_fx(b), GL20_fx(a));
}

/* completo: 0 TODO */
void GL20_glNormal3f(GL20 *self, float x, float y, float z) {
    (self->curNormal[0] = x);
    (self->curNormal[1] = y);
    (self->curNormal[2] = z);
}

/* completo: 0 TODO */
void GL20_glNormal3x(GL20 *self, int32_t x, int32_t y, int32_t z) {
    GL20_glNormal3f(self, GL20_fx(x), GL20_fx(y), GL20_fx(z));
}

/* parcial: 1 TODO */
void GL20_glLightfv__0(GL20 *self, int32_t light, int32_t pname, float * p, int32_t o) {
    int32_t idx = (light - 16384);
    if (((idx < 0) || (idx >= GL20_MAX_LIGHTS))) {
        return;
    }
    switch (pname) {
    case 4608:
        J2C_arraycopy(p, o, self->lightAmbient[idx], 0, 4, sizeof(*(self->lightAmbient[idx])));
        break;
    case 4609:
        J2C_arraycopy(p, o, self->lightDiffuse[idx], 0, 4, sizeof(*(self->lightDiffuse[idx])));
        break;
    case 4610:
        J2C_arraycopy(p, o, self->lightSpecular[idx], 0, 4, sizeof(*(self->lightSpecular[idx])));
        break;
    case 4611:
        {
        float * in = J2C_ARRLIT(float, 4, p[o], p[(o + 1)], p[(o + 2)], p[(o + 3)]);
        J2C_TODO("API externa sem stub", "Matrix.multiplyMV");
        break;
        }
    }
}

/* completo: 0 TODO */
void GL20_glLightfv__1(GL20 *self, int32_t light, int32_t pname, FloatBuffer * b) {
    float * a = J2C_NEWARR(float, 4);
    int32_t p = FloatBuffer_position(b);
    FloatBuffer_getBuf(b, a, 0, J2C_minI(4, FloatBuffer_remaining(b)));
    FloatBuffer_positionSet(b, p);
    GL20_glLightfv__0(self, light, pname, a, 0);
}

/* completo: 0 TODO */
void GL20_glLightf(GL20 *self, int32_t light, int32_t pname, float param) {
}

/* completo: 0 TODO */
void GL20_glLightx(GL20 *self, int32_t light, int32_t pname, int32_t param) {
}

/* completo: 0 TODO */
void GL20_glLightxv__0(GL20 *self, int32_t light, int32_t pname, int32_t * p, int32_t o) {
    float * a = J2C_NEWARR(float, 4);
    for (int32_t i = 0; (i < 4); (i++)) {
        (a[i] = GL20_fx(p[(o + i)]));
    }
    GL20_glLightfv__0(self, light, pname, a, 0);
}

/* completo: 0 TODO */
void GL20_glLightxv__1(GL20 *self, int32_t light, int32_t pname, IntBuffer * b) {
    float * a = J2C_NEWARR(float, 4);
    int32_t p = IntBuffer_position(b);
    for (int32_t i = 0; (i < 4); (i++)) {
        (a[i] = GL20_fx(IntBuffer_get(b, (p + i))));
    }
    GL20_glLightfv__0(self, light, pname, a, 0);
}

/* completo: 0 TODO */
void GL20_glLightModelf(GL20 *self, int32_t pname, float param) {
}

/* completo: 0 TODO */
void GL20_glLightModelx(GL20 *self, int32_t pname, int32_t param) {
}

/* completo: 0 TODO */
void GL20_glLightModelfv__0(GL20 *self, int32_t pname, float * p, int32_t o) {
    if ((pname == 2899)) {
        J2C_arraycopy(p, o, self->globalAmbient, 0, 4, sizeof(*(self->globalAmbient)));
    }
}

/* completo: 0 TODO */
void GL20_glLightModelfv__1(GL20 *self, int32_t pname, FloatBuffer * b) {
    float * a = J2C_NEWARR(float, 4);
    int32_t p = FloatBuffer_position(b);
    FloatBuffer_getBuf(b, a, 0, J2C_minI(4, FloatBuffer_remaining(b)));
    FloatBuffer_positionSet(b, p);
    GL20_glLightModelfv__0(self, pname, a, 0);
}

/* completo: 0 TODO */
void GL20_glLightModelxv__0(GL20 *self, int32_t pname, int32_t * p, int32_t o) {
    float * a = J2C_NEWARR(float, 4);
    for (int32_t i = 0; (i < 4); (i++)) {
        (a[i] = GL20_fx(p[(o + i)]));
    }
    GL20_glLightModelfv__0(self, pname, a, 0);
}

/* completo: 0 TODO */
void GL20_glLightModelxv__1(GL20 *self, int32_t pname, IntBuffer * b) {
    float * a = J2C_NEWARR(float, 4);
    int32_t p = IntBuffer_position(b);
    for (int32_t i = 0; (i < 4); (i++)) {
        (a[i] = GL20_fx(IntBuffer_get(b, (p + i))));
    }
    GL20_glLightModelfv__0(self, pname, a, 0);
}

/* completo: 0 TODO */
void GL20_glMaterialfv__0(GL20 *self, int32_t face, int32_t pname, float * p, int32_t o) {
    switch (pname) {
    case 4608:
        J2C_arraycopy(p, o, self->matAmbient, 0, 4, sizeof(*(self->matAmbient)));
        break;
    case 4609:
        J2C_arraycopy(p, o, self->matDiffuse, 0, 4, sizeof(*(self->matDiffuse)));
        break;
    case 5634:
        J2C_arraycopy(p, o, self->matAmbient, 0, 4, sizeof(*(self->matAmbient)));
        J2C_arraycopy(p, o, self->matDiffuse, 0, 4, sizeof(*(self->matDiffuse)));
        break;
    case 4610:
        J2C_arraycopy(p, o, self->matSpecular, 0, 4, sizeof(*(self->matSpecular)));
        break;
    case 5632:
        J2C_arraycopy(p, o, self->matEmission, 0, 4, sizeof(*(self->matEmission)));
        break;
    }
}

/* completo: 0 TODO */
void GL20_glMaterialfv__1(GL20 *self, int32_t face, int32_t pname, FloatBuffer * b) {
    float * a = J2C_NEWARR(float, 4);
    int32_t p = FloatBuffer_position(b);
    FloatBuffer_getBuf(b, a, 0, J2C_minI(4, FloatBuffer_remaining(b)));
    FloatBuffer_positionSet(b, p);
    GL20_glMaterialfv__0(self, face, pname, a, 0);
}

/* completo: 0 TODO */
void GL20_glMaterialf(GL20 *self, int32_t face, int32_t pname, float param) {
    if ((pname == 5633)) {
        (self->matShininess = param);
    }
}

/* completo: 0 TODO */
void GL20_glMaterialx(GL20 *self, int32_t face, int32_t pname, int32_t param) {
    GL20_glMaterialf(self, face, pname, GL20_fx(param));
}

/* completo: 0 TODO */
void GL20_glMaterialxv__0(GL20 *self, int32_t face, int32_t pname, int32_t * p, int32_t o) {
    float * a = J2C_NEWARR(float, 4);
    for (int32_t i = 0; (i < 4); (i++)) {
        (a[i] = GL20_fx(p[(o + i)]));
    }
    GL20_glMaterialfv__0(self, face, pname, a, 0);
}

/* completo: 0 TODO */
void GL20_glMaterialxv__1(GL20 *self, int32_t face, int32_t pname, IntBuffer * b) {
    float * a = J2C_NEWARR(float, 4);
    int32_t p = IntBuffer_position(b);
    for (int32_t i = 0; (i < 4); (i++)) {
        (a[i] = GL20_fx(IntBuffer_get(b, (p + i))));
    }
    GL20_glMaterialfv__0(self, face, pname, a, 0);
}

/* completo: 0 TODO */
void GL20_glFogf(GL20 *self, int32_t pname, float param) {
}

/* completo: 0 TODO */
void GL20_glFogx(GL20 *self, int32_t pname, int32_t param) {
}

/* completo: 0 TODO */
void GL20_glFogfv__0(GL20 *self, int32_t pname, float * params, int32_t offset) {
}

/* completo: 0 TODO */
void GL20_glFogfv__1(GL20 *self, int32_t pname, FloatBuffer * params) {
}

/* completo: 0 TODO */
void GL20_glFogxv__0(GL20 *self, int32_t pname, int32_t * params, int32_t offset) {
}

/* completo: 0 TODO */
void GL20_glFogxv__1(GL20 *self, int32_t pname, IntBuffer * params) {
}

/* completo: 0 TODO */
void GL20_glEnableClientState(GL20 *self, int32_t cap) {
    GL20_setClient(self, cap, true);
}

/* completo: 0 TODO */
void GL20_glDisableClientState(GL20 *self, int32_t cap) {
    GL20_setClient(self, cap, false);
}

/* completo: 0 TODO */
void GL20_setClient(GL20 *self, int32_t cap, bool on) {
    if ((cap == 32884)) {
        (self->vertexEnabled = on);
    } else if ((cap == 32886)) {
        (self->colorEnabled = on);
    } else if ((cap == 32885)) {
        (self->normalEnabled = on);
    } else if ((cap == 32888)) {
        (self->texEnabled = on);
    }
}

/* completo: 0 TODO */
void GL20_setPtr(Ptr * p, int32_t size, int32_t type, int32_t stride, Buffer * b) {
    (p->size = size);
    (p->type = type);
    (p->stride = stride);
    (p->buf = b);
}

/* completo: 0 TODO */
void GL20_glVertexPointer__0(GL20 *self, int32_t size, int32_t type, int32_t stride, Buffer * b) {
    GL20_setPtr(self->vertexPtr, size, type, stride, b);
}

/* completo: 0 TODO */
void GL20_glVertexPointer__1(GL20 *self, int32_t size, int32_t type, int32_t stride, FloatBuffer * b) {
    GL20_glVertexPointer__0(self, size, type, stride, ((Buffer *)(b)));
}

/* completo: 0 TODO */
void GL20_glColorPointer__0(GL20 *self, int32_t size, int32_t type, int32_t stride, Buffer * b) {
    GL20_setPtr(self->colorPtr, size, type, stride, b);
}

/* completo: 0 TODO */
void GL20_glColorPointer__1(GL20 *self, int32_t size, int32_t type, int32_t stride, FloatBuffer * b) {
    GL20_glColorPointer__0(self, size, type, stride, ((Buffer *)(b)));
}

/* completo: 0 TODO */
void GL20_glNormalPointer__0(GL20 *self, int32_t type, int32_t stride, Buffer * b) {
    GL20_setPtr(self->normalPtr, 3, type, stride, b);
}

/* completo: 0 TODO */
void GL20_glNormalPointer__1(GL20 *self, int32_t type, int32_t stride, FloatBuffer * b) {
    GL20_glNormalPointer__0(self, type, stride, ((Buffer *)(b)));
}

/* completo: 0 TODO */
void GL20_glTexCoordPointer__0(GL20 *self, int32_t size, int32_t type, int32_t stride, Buffer * b) {
    GL20_setPtr(self->texPtr, size, type, stride, b);
}

/* completo: 0 TODO */
void GL20_glTexCoordPointer__1(GL20 *self, int32_t size, int32_t type, int32_t stride, FloatBuffer * b) {
    GL20_glTexCoordPointer__0(self, size, type, stride, ((Buffer *)(b)));
}

/* completo: 0 TODO */
void GL20_glClientActiveTexture(GL20 *self, int32_t texture) {
}

/* completo: 0 TODO */
void GL20_glMultiTexCoord4f(GL20 *self, int32_t target, float s, float t, float r, float q) {
}

/* completo: 0 TODO */
void GL20_glMultiTexCoord4x(GL20 *self, int32_t target, int32_t s, int32_t t, int32_t r, int32_t q) {
}

/* parcial: 2 TODO */
void GL20_glActiveTexture(GL20 *self, int32_t unit) {
    J2C_TODO("metodo de objeto sem tipo", "glActiveTexture");
}

/* parcial: 4 TODO */
void GL20_glBindTexture(GL20 *self, int32_t target, int32_t texture) {
    (self->boundTexture = texture);
    J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
}

/* parcial: 2 TODO */
void GL20_glTexParameterf(GL20 *self, int32_t target, int32_t pname, float param) {
    J2C_TODO("metodo de objeto sem tipo", "glTexParameterf");
}

/* parcial: 2 TODO */
void GL20_glTexParameteri(GL20 *self, int32_t target, int32_t pname, int32_t param) {
    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
}

/* parcial: 2 TODO */
void GL20_glTexParameterx(GL20 *self, int32_t target, int32_t pname, int32_t param) {
    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
}

/* parcial: 2 TODO */
void GL20_glGenTextures__0(GL20 *self, int32_t n, int32_t * textures, int32_t offset) {
    J2C_TODO("metodo de objeto sem tipo", "glGenTextures");
}

/* parcial: 2 TODO */
void GL20_glGenTextures__1(GL20 *self, int32_t n, IntBuffer * textures) {
    J2C_TODO("metodo de objeto sem tipo", "glGenTextures");
}

/* parcial: 2 TODO */
void GL20_glDeleteTextures__0(GL20 *self, int32_t n, int32_t * textures, int32_t offset) {
    J2C_TODO("metodo de objeto sem tipo", "glDeleteTextures");
}

/* parcial: 2 TODO */
void GL20_glDeleteTextures__1(GL20 *self, int32_t n, IntBuffer * textures) {
    J2C_TODO("metodo de objeto sem tipo", "glDeleteTextures");
}

/* parcial: 2 TODO */
void GL20_glTexImage2D(GL20 *self, int32_t target, int32_t level, int32_t internalformat, int32_t w, int32_t h, int32_t border, int32_t format, int32_t type, Buffer * pixels) {
    J2C_TODO("metodo de objeto sem tipo", "glTexImage2D");
}

/* parcial: 2 TODO */
void GL20_glTexSubImage2D(GL20 *self, int32_t target, int32_t level, int32_t xo, int32_t yo, int32_t w, int32_t h, int32_t format, int32_t type, Buffer * pixels) {
    J2C_TODO("metodo de objeto sem tipo", "glTexSubImage2D");
}

/* parcial: 2 TODO */
void GL20_glCopyTexImage2D(GL20 *self, int32_t target, int32_t level, int32_t fmt, int32_t x, int32_t y, int32_t w, int32_t h, int32_t border) {
    J2C_TODO("metodo de objeto sem tipo", "glCopyTexImage2D");
}

/* parcial: 2 TODO */
void GL20_glCopyTexSubImage2D(GL20 *self, int32_t target, int32_t level, int32_t xo, int32_t yo, int32_t x, int32_t y, int32_t w, int32_t h) {
    J2C_TODO("metodo de objeto sem tipo", "glCopyTexSubImage2D");
}

/* parcial: 2 TODO */
void GL20_glCompressedTexImage2D(GL20 *self, int32_t target, int32_t level, int32_t fmt, int32_t w, int32_t h, int32_t border, int32_t size, Buffer * data) {
    J2C_TODO("metodo de objeto sem tipo", "glCompressedTexImage2D");
}

/* parcial: 2 TODO */
void GL20_glCompressedTexSubImage2D(GL20 *self, int32_t target, int32_t level, int32_t xo, int32_t yo, int32_t w, int32_t h, int32_t fmt, int32_t size, Buffer * data) {
    J2C_TODO("metodo de objeto sem tipo", "glCompressedTexSubImage2D");
}

/* parcial: 2 TODO */
void GL20_glReadPixels(GL20 *self, int32_t x, int32_t y, int32_t w, int32_t h, int32_t format, int32_t type, Buffer * pixels) {
    J2C_TODO("metodo de objeto sem tipo", "glReadPixels");
}

/* completo: 0 TODO */
void GL20_glTexEnvf(GL20 *self, int32_t target, int32_t pname, float param) {
}

/* completo: 0 TODO */
void GL20_glTexEnvx(GL20 *self, int32_t target, int32_t pname, int32_t param) {
}

/* completo: 0 TODO */
void GL20_glTexEnvfv__0(GL20 *self, int32_t target, int32_t pname, float * params, int32_t offset) {
}

/* completo: 0 TODO */
void GL20_glTexEnvfv__1(GL20 *self, int32_t target, int32_t pname, FloatBuffer * params) {
}

/* completo: 0 TODO */
void GL20_glTexEnvxv__0(GL20 *self, int32_t target, int32_t pname, int32_t * params, int32_t offset) {
}

/* completo: 0 TODO */
void GL20_glTexEnvxv__1(GL20 *self, int32_t target, int32_t pname, IntBuffer * params) {
}

/* parcial: 44 TODO */
int32_t GL20_loadTexture(GL20 *self, Bitmap * bmp) {
    int32_t * tex = J2C_NEWARR(int32_t, 1);
    J2C_TODO("metodo de objeto sem tipo", "glGenTextures");
    J2C_TODO("metodo de objeto sem tipo", "glBindTexture");
    J2C_TODO("metodo de objeto sem tipo", "texImage2D");
    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
    J2C_TODO("metodo de objeto sem tipo", "glTexParameteri");
    (self->boundTexture = tex[0]);
    return tex[0];
}

/* parcial: 2 TODO */
void GL20_glDrawArrays(GL20 *self, int32_t mode, int32_t first, int32_t count) {
    int32_t * prev = GL20_beginDraw(self);
    J2C_TODO("metodo de objeto sem tipo", "glDrawArrays");
    GL20_endDraw(self, prev);
}

/* parcial: 6 TODO */
void GL20_glDrawElements__0(GL20 *self, int32_t mode, int32_t count, int32_t type, Buffer * indices) {
    if (((indices == NULL) || (count <= 0))) {
        return;
    }
    Buffer * idx = indices;
    int32_t t = type;
    if (J2C_isinst((const void *)(indices), (int32_t)(0))) {
        {
        IntBuffer * ib = ((IntBuffer *)(indices));
        ShortBuffer * sb = J2C_TODO("API externa sem esse metodo", "ByteBuffer.asShortBuffer");
        int32_t p = IntBuffer_position(ib);
        for (int32_t i = 0; (i < count); (i++)) {
            {
            int32_t v = IntBuffer_get(ib, (p + i));
            if (((v < 0) || (v > 0xFFFF))) {
                {
                Log_w(GL20_TAG, "glDrawElements: indice > 65535 ignorado");
                return;
                }
            }
            J2C_TODO("metodo de objeto externo", "ShortBuffer.put");
            }
        }
        J2C_TODO("metodo de objeto externo", "ShortBuffer.position");
        (idx = sb);
        (t = 5123);
        }
    }
    int32_t * prev = GL20_beginDraw(self);
    J2C_TODO("metodo de objeto sem tipo", "glDrawElements");
    GL20_endDraw(self, prev);
}

/* completo: 0 TODO */
void GL20_glDrawElements__1(GL20 *self, int32_t mode, int32_t count, int32_t type, IntBuffer * indices) {
    GL20_glDrawElements__0(self, mode, count, type, ((Buffer *)(indices)));
}

/* parcial: 6 TODO */
int32_t * GL20_beginDraw(GL20 *self) {
    if ((self->shaderProgram == (-1))) {
        GL20_setupShader(self);
    }
    int32_t * prev = J2C_NEWARR(int32_t, 1);
    J2C_TODO("metodo de objeto sem tipo", "glGetIntegerv");
    J2C_TODO("metodo de objeto sem tipo", "glUseProgram");
    GL20_uploadUniforms(self);
    GL20_bindAttribs(self);
    return prev;
}

/* parcial: 10 TODO */
void GL20_endDraw(GL20 *self, int32_t * prev) {
    if ((self->aPos >= 0)) {
        J2C_TODO("metodo de objeto sem tipo", "glDisableVertexAttribArray");
    }
    if ((self->aColor >= 0)) {
        J2C_TODO("metodo de objeto sem tipo", "glDisableVertexAttribArray");
    }
    if ((self->aNormal >= 0)) {
        J2C_TODO("metodo de objeto sem tipo", "glDisableVertexAttribArray");
    }
    if ((self->aTex >= 0)) {
        J2C_TODO("metodo de objeto sem tipo", "glDisableVertexAttribArray");
    }
    J2C_TODO("metodo de objeto sem tipo", "glUseProgram");
}

/* completo: 0 TODO */
bool GL20_isNormalizedType(int32_t type) {
    return ((type != 5126) && (type != 5132));
}

/* parcial: 26 TODO */
void GL20_bindAttribs(GL20 *self) {
    if (((self->vertexEnabled && (self->vertexPtr->buf != NULL)) && (self->aPos >= 0))) {
        {
        J2C_TODO("metodo de objeto externo", "Buffer.position");
        J2C_TODO("metodo de objeto sem tipo", "glEnableVertexAttribArray");
        J2C_TODO("metodo de objeto sem tipo", "glVertexAttribPointer");
        }
    }
    if ((self->aColor >= 0)) {
        {
        if ((self->colorEnabled && (self->colorPtr->buf != NULL))) {
            {
            J2C_TODO("metodo de objeto externo", "Buffer.position");
            J2C_TODO("metodo de objeto sem tipo", "glEnableVertexAttribArray");
            J2C_TODO("metodo de objeto sem tipo", "glVertexAttribPointer");
            }
        } else {
            {
            J2C_TODO("metodo de objeto sem tipo", "glVertexAttrib4f");
            }
        }
        }
    }
    if ((self->aNormal >= 0)) {
        {
        if ((self->normalEnabled && (self->normalPtr->buf != NULL))) {
            {
            J2C_TODO("metodo de objeto externo", "Buffer.position");
            J2C_TODO("metodo de objeto sem tipo", "glEnableVertexAttribArray");
            J2C_TODO("metodo de objeto sem tipo", "glVertexAttribPointer");
            }
        } else {
            {
            J2C_TODO("metodo de objeto sem tipo", "glVertexAttrib3f");
            }
        }
        }
    }
    if ((self->aTex >= 0)) {
        {
        if ((self->texEnabled && (self->texPtr->buf != NULL))) {
            {
            J2C_TODO("metodo de objeto externo", "Buffer.position");
            J2C_TODO("metodo de objeto sem tipo", "glEnableVertexAttribArray");
            J2C_TODO("metodo de objeto sem tipo", "glVertexAttribPointer");
            }
        } else {
            {
            J2C_TODO("metodo de objeto sem tipo", "glVertexAttrib2f");
            }
        }
        }
    }
}

/* parcial: 40 TODO */
void GL20_uploadUniforms(GL20 *self) {
    J2C_TODO("API externa sem stub", "Matrix.multiplyMM");
    J2C_TODO("metodo de objeto sem tipo", "glUniformMatrix4fv");
    J2C_TODO("metodo de objeto sem tipo", "glUniformMatrix4fv");
    if (J2C_TODO("API externa sem stub", "Matrix.invertM")) {
        {
        (self->normalMat3[0] = self->normalMatrix4[0]);
        (self->normalMat3[1] = self->normalMatrix4[4]);
        (self->normalMat3[2] = self->normalMatrix4[8]);
        (self->normalMat3[3] = self->normalMatrix4[1]);
        (self->normalMat3[4] = self->normalMatrix4[5]);
        (self->normalMat3[5] = self->normalMatrix4[9]);
        (self->normalMat3[6] = self->normalMatrix4[2]);
        (self->normalMat3[7] = self->normalMatrix4[6]);
        (self->normalMat3[8] = self->normalMatrix4[10]);
        }
    } else {
        {
        ({ __typeof__(self->normalMat3) j2c_fa = (self->normalMat3); __typeof__(*j2c_fa) j2c_fv = (0.0f); if (j2c_fa) J2C_arrfill(j2c_fa, sizeof(*j2c_fa), (0), (J2C_ALEN(j2c_fa)), &j2c_fv); });
        (self->normalMat3[0] = (self->normalMat3[4] = (self->normalMat3[8] = 1.0f)));
        }
    }
    J2C_TODO("metodo de objeto sem tipo", "glUniformMatrix3fv");
    J2C_TODO("metodo de objeto sem tipo", "glUniform4f");
    J2C_TODO("metodo de objeto sem tipo", "glUniform1i");
    J2C_TODO("metodo de objeto sem tipo", "glUniform1f");
    J2C_TODO("metodo de objeto sem tipo", "glUniform1f");
    J2C_TODO("metodo de objeto sem tipo", "glUniform1f");
    J2C_TODO("metodo de objeto sem tipo", "glUniform1f");
    J2C_TODO("metodo de objeto sem tipo", "glUniform1f");
    bool lit = self->lightingEnabled;
    J2C_TODO("metodo de objeto sem tipo", "glUniform1f");
    if (lit) {
        {
        J2C_TODO("metodo de objeto sem tipo", "glUniform4fv");
        J2C_TODO("metodo de objeto sem tipo", "glUniform4fv");
        J2C_TODO("metodo de objeto sem tipo", "glUniform4fv");
        J2C_TODO("metodo de objeto sem tipo", "glUniform4fv");
        for (int32_t i = 0; (i < GL20_MAX_LIGHTS); (i++)) {
            {
            J2C_TODO("metodo de objeto sem tipo", "glUniform1f");
            if ((!self->lightEnabled[i])) {
                continue;
            }
            J2C_TODO("metodo de objeto sem tipo", "glUniform4fv");
            J2C_TODO("metodo de objeto sem tipo", "glUniform4fv");
            J2C_TODO("metodo de objeto sem tipo", "glUniform4fv");
            }
        }
        }
    }
}

/* parcial: 68 TODO */
void GL20_setupShader(GL20 *self) {
    const char * vShader = J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("uniform mat4 uMVP;\n", "uniform mat4 uMV;\n"), "uniform mat3 uNormalMat;\n"), "uniform vec4 uColor;\n"), "uniform float uLighting;\n"), "uniform float uPointSize;\n"), "uniform vec4 uGlobalAmbient;\n"), "uniform vec4 uMatAmb;\n"), "uniform vec4 uMatDiff;\n"), "uniform vec4 uMatEmis;\n"), "uniform float uLightOn[8];\n"), "uniform vec4 uLightAmb[8];\n"), "uniform vec4 uLightDiff[8];\n"), "uniform vec4 uLightPos[8];\n"), "attribute vec4 aPos;\n"), "attribute vec4 aColor;\n"), "attribute vec3 aNormal;\n"), "attribute vec2 aTex;\n"), "varying vec4 vColor;\n"), "varying vec2 vTex;\n"), "void main(){\n"), "  gl_Position = uMVP * aPos;\n"), "  gl_PointSize = uPointSize;\n"), "  vTex = aTex;\n"), "  if (uLighting > 0.5) {\n"), "    vec3 n = normalize(uNormalMat * aNormal);\n"), "    vec3 eye = (uMV * aPos).xyz;\n"), "    vec3 lit = uMatEmis.rgb + uGlobalAmbient.rgb * uMatAmb.rgb;\n"), "    for (int i = 0; i < 8; i++) {\n"), "      if (uLightOn[i] > 0.5) {\n"), "        vec3 L = (uLightPos[i].w < 0.5) ? normalize(uLightPos[i].xyz) : normalize(uLightPos[i].xyz - eye);\n"), "        float d = max(dot(n, L), 0.0);\n"), "        lit += uLightAmb[i].rgb * uMatAmb.rgb + uLightDiff[i].rgb * uMatDiff.rgb * d;\n"), "      }\n"), "    }\n"), "    vColor = vec4(clamp(lit, 0.0, 1.0), uMatDiff.a);\n"), "  } else {\n"), "    vColor = aColor * uColor;\n"), "  }\n"), "}\n");
    const char * fShader = J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("precision mediump float;\n", "varying vec4 vColor;\n"), "varying vec2 vTex;\n"), "uniform sampler2D uTexture;\n"), "uniform float uUseTex;\n"), "uniform float uAlphaOn;\n"), "uniform float uAlphaFunc;\n"), "uniform float uAlphaRef;\n"), "void main(){\n"), "  vec4 c = vColor;\n"), "  if (uUseTex > 0.5) c *= texture2D(uTexture, vTex);\n"), "  if (uAlphaOn > 0.5) {\n"), "    bool pass = true;\n"), "    if (uAlphaFunc < 512.5) pass = false;\n"), "    else if (uAlphaFunc < 513.5) pass = c.a < uAlphaRef;\n"), "    else if (uAlphaFunc < 514.5) pass = abs(c.a - uAlphaRef) < 0.0001;\n"), "    else if (uAlphaFunc < 515.5) pass = c.a <= uAlphaRef;\n"), "    else if (uAlphaFunc < 516.5) pass = c.a > uAlphaRef;\n"), "    else if (uAlphaFunc < 517.5) pass = abs(c.a - uAlphaRef) >= 0.0001;\n"), "    else if (uAlphaFunc < 518.5) pass = c.a >= uAlphaRef;\n"), "    if (!pass) discard;\n"), "  }\n"), "  gl_FragColor = c;\n"), "}\n");
    int32_t vertex = GL20_loadShader(self, J2C_TODO("campo de objeto sem tipo", "GL_VERTEX_SHADER"), vShader);
    int32_t fragment = GL20_loadShader(self, J2C_TODO("campo de objeto sem tipo", "GL_FRAGMENT_SHADER"), fShader);
    (self->shaderProgram = J2C_TODO("metodo de objeto sem tipo", "glCreateProgram"));
    J2C_TODO("metodo de objeto sem tipo", "glAttachShader");
    J2C_TODO("metodo de objeto sem tipo", "glAttachShader");
    J2C_TODO("metodo de objeto sem tipo", "glLinkProgram");
    int32_t * st = J2C_NEWARR(int32_t, 1);
    J2C_TODO("metodo de objeto sem tipo", "glGetProgramiv");
    if ((st[0] == 0)) {
        Log_e(GL20_TAG, J2C_concat("link: ", Str_valueOfI((int32_t)(J2C_TODO("metodo de objeto sem tipo", "glGetProgramInfoLog")))));
    }
    J2C_TODO("metodo de objeto sem tipo", "glDeleteShader");
    J2C_TODO("metodo de objeto sem tipo", "glDeleteShader");
    (self->aPos = J2C_TODO("metodo de objeto sem tipo", "glGetAttribLocation"));
    (self->aColor = J2C_TODO("metodo de objeto sem tipo", "glGetAttribLocation"));
    (self->aNormal = J2C_TODO("metodo de objeto sem tipo", "glGetAttribLocation"));
    (self->aTex = J2C_TODO("metodo de objeto sem tipo", "glGetAttribLocation"));
    (self->uMVP = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uMV = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uNormalMat = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uColor = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uTexture = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uUseTex = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uLighting = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uGlobalAmbient = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uMatAmb = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uMatDiff = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uMatEmis = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uAlphaOn = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uAlphaFunc = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uAlphaRef = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    (self->uPointSize = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
    for (int32_t i = 0; (i < GL20_MAX_LIGHTS); (i++)) {
        {
        (self->uLightOn[i] = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
        (self->uLightAmb[i] = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
        (self->uLightDiff[i] = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
        (self->uLightPos[i] = J2C_TODO("metodo de objeto sem tipo", "glGetUniformLocation"));
        }
    }
}

/* parcial: 12 TODO */
int32_t GL20_loadShader(GL20 *self, int32_t type, const char * code) {
    int32_t shader = J2C_TODO("metodo de objeto sem tipo", "glCreateShader");
    J2C_TODO("metodo de objeto sem tipo", "glShaderSource");
    J2C_TODO("metodo de objeto sem tipo", "glCompileShader");
    int32_t * st = J2C_NEWARR(int32_t, 1);
    J2C_TODO("metodo de objeto sem tipo", "glGetShaderiv");
    if ((st[0] == 0)) {
        Log_e(GL20_TAG, J2C_concat("shader: ", Str_valueOfI((int32_t)(J2C_TODO("metodo de objeto sem tipo", "glGetShaderInfoLog")))));
    }
    return shader;
}

/* parcial: 2 TODO */
FloatBuffer * GL20_makeFloatBuffer(GL20 *self, float * arr) {
    ByteBuffer * bb = ByteBuffer_allocateDirect((J2C_ALEN(arr) * 4));
    ByteBuffer_order(bb, J2C_TODO("metodo de objeto sem tipo", "nativeOrder"));
    FloatBuffer * fb = ByteBuffer_asFloatBuffer(bb);
    FloatBuffer_putArray(fb, arr);
    FloatBuffer_positionSet(fb, 0);
    return fb;
}

/* parcial: 2 TODO */
void GL20_drawRect(GL20 *self, float x, float y, float w, float h, float r, float g, float b, float a) {
    float * verts = J2C_ARRLIT(float, 12, x, y, 0, (x + w), y, 0, x, (y + h), 0, (x + w), (y + h), 0);
    float * colors = J2C_ARRLIT(float, 16, r, g, b, a, r, g, b, a, r, g, b, a, r, g, b, a);
    GL20_glVertexPointer__1(self, 3, 5126, 0, GL20_makeFloatBuffer(self, verts));
    GL20_glColorPointer__1(self, 4, 5126, 0, GL20_makeFloatBuffer(self, colors));
    GL20_glEnableClientState(self, 32884);
    GL20_glEnableClientState(self, 32886);
    bool t = self->texture2dEnabled;
    (self->texture2dEnabled = false);
    GL20_glDrawArrays(self, J2C_TODO("campo de objeto sem tipo", "GL_TRIANGLE_STRIP"), 0, 4);
    (self->texture2dEnabled = t);
}

/* parcial: 2 TODO */
void GL20_drawLine(GL20 *self, float x1, float y1, float x2, float y2, float r, float g, float b, float a) {
    float * verts = J2C_ARRLIT(float, 6, x1, y1, 0, x2, y2, 0);
    float * colors = J2C_ARRLIT(float, 8, r, g, b, a, r, g, b, a);
    GL20_glVertexPointer__1(self, 3, 5126, 0, GL20_makeFloatBuffer(self, verts));
    GL20_glColorPointer__1(self, 4, 5126, 0, GL20_makeFloatBuffer(self, colors));
    GL20_glEnableClientState(self, 32884);
    GL20_glEnableClientState(self, 32886);
    bool t = self->texture2dEnabled;
    (self->texture2dEnabled = false);
    GL20_glDrawArrays(self, J2C_TODO("campo de objeto sem tipo", "GL_LINES"), 0, 2);
    (self->texture2dEnabled = t);
}

/* parcial: 4 TODO */
void GL20_drawImage(GL20 *self, Bitmap * bmp, float x, float y) {
    int32_t tex = GL20_loadTexture(self, bmp);
    float w = Bitmap_getWidth(bmp);
    float h = Bitmap_getHeight(bmp);
    float * verts = J2C_ARRLIT(float, 12, x, y, 0, (x + w), y, 0, x, (y + h), 0, (x + w), (y + h), 0);
    float * texs = J2C_ARRLIT(float, 8, 0, 0, 1, 0, 0, 1, 1, 1);
    GL20_glVertexPointer__1(self, 3, 5126, 0, GL20_makeFloatBuffer(self, verts));
    GL20_glTexCoordPointer__1(self, 2, 5126, 0, GL20_makeFloatBuffer(self, texs));
    GL20_glEnableClientState(self, 32884);
    GL20_glEnableClientState(self, 32888);
    GL20_glDisableClientState(self, 32886);
    bool t = self->texture2dEnabled;
    (self->texture2dEnabled = true);
    GL20_glDrawArrays(self, J2C_TODO("campo de objeto sem tipo", "GL_TRIANGLE_STRIP"), 0, 4);
    (self->texture2dEnabled = t);
    J2C_TODO("metodo de objeto sem tipo", "glDeleteTextures");
}

/* completo: 0 TODO */
void GL20_drawString(GL20 *self, const char * text, float x, float y, float r, float g, float b, float a) {
    Paint * paint = Paint_new(0);
    Paint_setARGB(paint, ((int32_t)((a * 255))), ((int32_t)((r * 255))), ((int32_t)((g * 255))), ((int32_t)((b * 255))));
    Paint_setTextSize(paint, 32);
    Bitmap * bmp = Bitmap_createBitmap(256, 64, Bitmap_Config_ARGB_8888);
    Canvas * canvas = Canvas_new(bmp);
    Canvas_drawText(canvas, text, 0, 32, paint);
    GL20_drawImage(self, bmp, x, y);
    Bitmap_recycle(bmp);
}

/* parcial: 2 TODO */
void GL20_glClear(GL20 *self, int32_t mask) {
    J2C_TODO("metodo de objeto sem tipo", "glClear");
}

/* parcial: 2 TODO */
void GL20_glClearColor(GL20 *self, float r, float g, float b, float a) {
    J2C_TODO("metodo de objeto sem tipo", "glClearColor");
}

/* parcial: 2 TODO */
void GL20_glClearColorx(GL20 *self, int32_t r, int32_t g, int32_t b, int32_t a) {
    J2C_TODO("metodo de objeto sem tipo", "glClearColor");
}

/* parcial: 2 TODO */
void GL20_glViewport(GL20 *self, int32_t x, int32_t y, int32_t w, int32_t h) {
    J2C_TODO("metodo de objeto sem tipo", "glViewport");
}

void GL20__clinit(void) {
    GL20_TAG = "GL20";
    GL20_MAX_LIGHTS = 8;
}

