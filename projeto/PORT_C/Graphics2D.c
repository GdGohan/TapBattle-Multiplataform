/* j2c v4: Graphics2D */
#include "j2c_all.h"

int32_t Graphics2D_DRAW_FLIP_H;
int32_t Graphics2D_DRAW_FLIP_V;
int32_t Graphics2D_DRAW_MODE_NORMAL;
int32_t Graphics2D_DRAW_MODE_ADD;
int32_t Graphics2D_DRAW_MODE_SUB;
int32_t Graphics2D_DRAW_MODE_NORMAL_ADD;
Graphics2D * Graphics2D_Instance;
int32_t Graphics2D_PRIMITIVE_TYPE_RECT;
int32_t Graphics2D_PRIMITIVE_TYPE_FILLRECT;
int32_t Graphics2D_PRIMITIVE_TYPE_TRIANGLE;
int32_t Graphics2D_PRIMITIVE_TYPE_TEXURE;
int32_t Graphics2D_BUFFER_PLAN_MAX;
int32_t Graphics2D_BUFFER_SIZE_MAX;
float Graphics2D_PI;
const char * Graphics2D_VERTEX_SHADER;
const char * Graphics2D_FRAGMENT_SHADER;
int32_t Graphics2D_MATRIX_STACK_DEPTH;
void Graphics2D___init(Graphics2D *self) {
    if (!self) return;
}

Graphics2D *Graphics2D_new(void) {
    Graphics2D *self = (Graphics2D *)J2C_OBJECT_CALLOC(1, sizeof(Graphics2D));
    if (!self) return NULL;
    self->__cls = Graphics2D_CLSID;
    self->_Init = false;
    self->_vertex = NULL;
    self->_vertexBuffer = NULL;
    self->_coord = NULL;
    self->_coordBuffer = NULL;
    self->_color = NULL;
    self->_colorBuffer = NULL;
    self->_vertexindex = NULL;
    self->_indexBuffer = NULL;
    self->_vertexWork = NULL;
    self->iVertexCount = 0;
    self->iCoordCount = 0;
    self->iColorCount = 0;
    self->iIndexCount = 0;
    self->iIndexPos = 0;
    self->iPrimitiveType = (-1);
    self->iDrawMode = (-1);
    self->blendSrc = GL_SRC_ALPHA;
    self->blendDst = GL_ONE_MINUS_SRC_ALPHA;
    self->iBindID = (-1);
    self->iFlashCount = 0;
    self->iRed = 0;
    self->iGreen = 0;
    self->iBlue = 0;
    self->iAlpha = 0;
    self->iGlRed = 0;
    self->iGlGreen = 0;
    self->iGlBlue = 0;
    self->iGlAlpha = 0;
    self->_viewport = J2C_NEWARR(int32_t, 4);
    self->_scal = J2C_NEWARR(int32_t, 3);
    self->_translate = J2C_NEWARR(int32_t, 3);
    self->_pushMatrix = 0;
    self->_program = 0;
    self->_aPosition = (-1);
    self->_aTexCoord = (-1);
    self->_aColor = (-1);
    self->_uMvpMatrix = (-1);
    self->_uTexture = (-1);
    self->_uGlColor = (-1);
    self->_uUseTexture = (-1);
    self->_orthoMatrix = J2C_NEWARR(float, 16);
    self->_currentModelMatrix = J2C_NEWARR(float, 16);
    self->_mvpMatrix = J2C_NEWARR(float, 16);
    self->_matrixStack = J2C_NEWARR2(float *, Graphics2D_MATRIX_STACK_DEPTH, 16);
    self->_matrixStackPtr = 0;
    self->_fixed = false;
    Graphics2D___init(self);
    return self;
}

/* completo: 0 TODO */
Graphics2D * Graphics2D_getInstance(void) {
    if ((Graphics2D_Instance == NULL)) {
        {
        (Graphics2D_Instance = Graphics2D_new());
        }
    }
    Graphics2D_Init(Graphics2D_Instance);
    return Graphics2D_Instance;
}

/* completo: 0 TODO */
void Graphics2D_Graphics2D(Graphics2D *self) {
    Graphics2D_dispose(self);
    Graphics2D_Init(self);
}

/* completo: 0 TODO */
void Graphics2D_setFixedFunction(Graphics2D *self, bool fixed) {
    (self->_fixed = fixed);
}

/* completo: 0 TODO */
bool Graphics2D_isFixedFunction(Graphics2D *self) {
    return self->_fixed;
}

/* completo: 0 TODO */
void Graphics2D_applyFixedOrtho(Graphics2D *self, GL10 * gl) {
    GL10_glMatrixMode(5889);
    GL10_glLoadIdentity();
    GL10_glOrthof(self->_fOrthoL, self->_fOrthoR, self->_fOrthoB, self->_fOrthoT, (-100.0f), 100.0f);
    GL10_glMatrixMode(5888);
    GL10_glLoadIdentity();
}

/* completo: 0 TODO */
void Graphics2D_InitFixed(Graphics2D *self, GlobalWork * gw, GL10 * gl) {
    Graphics2D_Init(self);
    (self->_fixed = true);
    (self->iGlRed = (self->iGlGreen = (self->iGlBlue = (self->iGlAlpha = 255))));
    (self->iDrawMode = (-1));
    (self->iBindID = (-1));
    (self->iPrimitiveType = (-1));
    (self->iVertexCount = 0);
    (self->iCoordCount = 0);
    (self->iColorCount = 0);
    (self->iIndexCount = 0);
    (self->iIndexPos = 0);
    (self->_pushMatrix = 0);
    (self->_scal[0] = (self->_scal[1] = (self->_scal[2] = 100)));
    (self->_translate[0] = (self->_translate[1] = (self->_translate[2] = 0)));
    if (((gw != NULL) && (gw->iScreenScalWidth > 0))) {
        {
        (self->_fOrthoL = (-(gw->iScreenScalWidth / 2.0f)));
        (self->_fOrthoR = (gw->iScreenScalWidth / 2.0f));
        (self->_fOrthoB = (-(gw->iScreenScalHeight / 2.0f)));
        (self->_fOrthoT = (gw->iScreenScalHeight / 2.0f));
        }
    }
    if ((gl != NULL)) {
        {
        Graphics2D_applyFixedOrtho(self, gl);
        GL10_glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        glEnable(GL_BLEND);
        glBlendFunc(self->blendSrc, self->blendDst);
        }
    }
}

/* parcial: 2 TODO */
void Graphics2D_flashFixed(Graphics2D *self, GL10 * gl) {
    /* Java: _vertexBuffer[0].put(_vertex[0]); position(0). Sem isto todos os vertices ficavam em 0. */
    ShortBuffer_positionSet(self->_vertexBuffer[0], 0);
    ShortBuffer_putArray(self->_vertexBuffer[0], self->_vertex[0]);
    ShortBuffer_positionSet(self->_vertexBuffer[0], 0);
    ByteBuffer_clear(self->_indexBuffer);
    ByteBuffer_putBuf(self->_indexBuffer, (const uint8_t *)self->_vertexindex, 0, self->iIndexCount);
    ByteBuffer_positionSet(self->_indexBuffer, 0);
    GL10_glEnableClientState(32884);
    GL10_glVertexPointer(2, GL_SHORT, 0, self->_vertexBuffer[0]->d);
    switch (self->iPrimitiveType) {
    case 1:
        FloatBuffer_positionSet(self->_colorBuffer[0], 0);
        FloatBuffer_putArray(self->_colorBuffer[0], self->_color[0]);
        FloatBuffer_positionSet(self->_colorBuffer[0], 0);
        glDisable(GL_TEXTURE_2D);
        GL10_glDisableClientState(32888);
        GL10_glEnableClientState(32886);
        GL10_glColorPointer(4, GL_FLOAT, 0, self->_colorBuffer[0]->d);
        GL10_glDrawElements(GL_TRIANGLES, self->iIndexCount, GL_UNSIGNED_BYTE, self->_indexBuffer->d);
        break;
    case 3:
        FloatBuffer_positionSet(self->_coordBuffer[0], 0);
        FloatBuffer_putArray(self->_coordBuffer[0], self->_coord[0]);
        FloatBuffer_positionSet(self->_coordBuffer[0], 0);
        glEnable(GL_TEXTURE_2D);
        GL10_glDisableClientState(32886);
        GL10_glEnableClientState(32888);
        glBindTexture(GL_TEXTURE_2D, (GLuint)(self->iBindID > 0 ? self->iBindID : 0));
        GL10_glTexCoordPointer(2, GL_FLOAT, 0, self->_coordBuffer[0]->d);
        GL10_glDrawElements(GL_TRIANGLES, self->iIndexCount, GL_UNSIGNED_BYTE, self->_indexBuffer->d);
        break;
    }
}

/* parcial: 2 TODO */
void Graphics2D_dispose(Graphics2D *self) {
    if ((self->_program != 0)) {
        {
        glDeleteProgram(self->_program);
        (self->_program = 0);
        }
    }
    if ((self->_vertexBuffer != NULL)) {
        {
        for (int32_t i = 0; (i < Graphics2D_BUFFER_PLAN_MAX); (i++)) {
            {
            (self->_vertexBuffer[i] = NULL);
            (self->_coordBuffer[i] = NULL);
            (self->_colorBuffer[i] = NULL);
            }
        }
        }
    }
    (self->_vertex = NULL);
    (self->_vertexBuffer = NULL);
    (self->_coord = NULL);
    (self->_coordBuffer = NULL);
    (self->_color = NULL);
    (self->_colorBuffer = NULL);
    (self->_vertexWork = NULL);
    (self->_scal = NULL);
    (self->_translate = NULL);
    (self->_viewport = NULL);
    (Graphics2D_Instance = NULL);
    (self->_Init = false);
}

/* parcial: 19 TODO */
void Graphics2D_Init(Graphics2D *self) {
    if ((!self->_Init)) {
        {
        (self->iBindID = (-1));
        (self->iRed = 0);
        (self->iGreen = 0);
        (self->iBlue = 0);
        (self->iAlpha = 0);
        (self->iGlRed = 0);
        (self->iGlGreen = 0);
        (self->iGlBlue = 0);
        (self->iGlAlpha = 0);
        (self->iIndexCount = 0);
        (self->iIndexPos = 0);
        (self->_vertexindex = J2C_NEWARR(int8_t, 190));
        (self->_indexBuffer = ByteBuffer_allocateDirect(190));
        (self->_vertex = J2C_NEWARR2(int16_t, Graphics2D_BUFFER_PLAN_MAX, Graphics2D_BUFFER_SIZE_MAX));
        (self->_vertexBuffer = J2C_NEWARR(ShortBuffer *, Graphics2D_BUFFER_PLAN_MAX));
        (self->_coord = J2C_NEWARR2(float, Graphics2D_BUFFER_PLAN_MAX, Graphics2D_BUFFER_SIZE_MAX));
        (self->_coordBuffer = J2C_NEWARR(FloatBuffer *, Graphics2D_BUFFER_PLAN_MAX));
        (self->_color = J2C_NEWARR2(float, Graphics2D_BUFFER_PLAN_MAX, Graphics2D_BUFFER_SIZE_MAX));
        (self->_colorBuffer = J2C_NEWARR(FloatBuffer *, Graphics2D_BUFFER_PLAN_MAX));
        (self->_vertexWork = J2C_NEWARR(float, 8));
        (self->iVertexCount = 0);
        (self->iCoordCount = 0);
        (self->iColorCount = 0);
        (self->iPrimitiveType = (-1));
        (self->iDrawMode = (-1));
        (self->_scal = J2C_NEWARR(int32_t, 3));
        (self->_translate = J2C_NEWARR(int32_t, 3));
        (self->_pushMatrix = 0);
        (self->_viewport = J2C_NEWARR(int32_t, 4));
        for (int32_t i = 0; (i < Graphics2D_BUFFER_PLAN_MAX); (i++)) {
            {
            if ((self->_vertexBuffer[i] == NULL)) {
                {
                ByteBuffer * bb = ByteBuffer_allocateDirect((J2C_ALEN(self->_vertex[i]) * 2));
                ByteBuffer_order(bb, 0);
                (self->_vertexBuffer[i] = ByteBuffer_asShortBuffer(bb));
                self->_vertexBuffer[i]->pos = 0;
                }
            }
            if ((self->_coordBuffer[i] == NULL)) {
                {
                ByteBuffer * bb2 = ByteBuffer_allocateDirect((J2C_ALEN(self->_coord[i]) * 4));
                ByteBuffer_order(bb2, 0);
                (self->_coordBuffer[i] = ByteBuffer_asFloatBuffer(bb2));
                FloatBuffer_positionSet(self->_coordBuffer[i], 0);
                }
            }
            if ((self->_colorBuffer[i] == NULL)) {
                {
                ByteBuffer * bb3 = ByteBuffer_allocateDirect((J2C_ALEN(self->_color[i]) * 4));
                ByteBuffer_order(bb3, 0);
                (self->_colorBuffer[i] = ByteBuffer_asFloatBuffer(bb3));
                FloatBuffer_positionSet(self->_colorBuffer[i], 0);
                }
            }
            }
        }
        (self->_scal[0] = 100);
        (self->_scal[1] = 100);
        (self->_scal[2] = 100);
        (self->_translate[0] = 0);
        (self->_translate[1] = 0);
        (self->_translate[2] = 0);
        (self->_viewport[0] = 0);
        (self->_viewport[1] = 0);
        (self->_viewport[2] = 0);
        (self->_viewport[3] = 0);
        GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
        GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
        GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
        (self->_Init = true);
        }
    }
}

/* parcial: 55 TODO */
void Graphics2D_InitGL(Graphics2D *self, GlobalWork * gw) {
    if ((self->_program != 0)) {
        {
        glDeleteProgram(self->_program);
        (self->_program = 0);
        }
    }
    int32_t vs = Graphics2D_compileShader(self, GL_VERTEX_SHADER, Graphics2D_VERTEX_SHADER);
    int32_t fs = Graphics2D_compileShader(self, GL_FRAGMENT_SHADER, Graphics2D_FRAGMENT_SHADER);
    GLint stat = 0;
    glGetShaderiv((GLuint)vs, GL_COMPILE_STATUS, &stat);
    glGetShaderiv((GLuint)fs, GL_COMPILE_STATUS, &stat);
    (self->_program = (int32_t)glCreateProgram());
    glAttachShader((GLuint)self->_program, (GLuint)vs);
    glAttachShader((GLuint)self->_program, (GLuint)fs);
    glLinkProgram((GLuint)self->_program);
    glGetProgramiv((GLuint)self->_program, GL_LINK_STATUS, &stat);
    glDeleteShader((GLuint)vs);
    glDeleteShader((GLuint)fs);
    glUseProgram((GLuint)self->_program);
    (self->_aPosition = glGetAttribLocation((GLuint)self->_program, "a_position"));
    (self->_aTexCoord = glGetAttribLocation((GLuint)self->_program, "a_texCoord"));
    (self->_aColor = glGetAttribLocation((GLuint)self->_program, "a_color"));
    (self->_uMvpMatrix = glGetUniformLocation((GLuint)self->_program, "u_mvpMatrix"));
    (self->_uTexture = glGetUniformLocation((GLuint)self->_program, "u_texture"));
    (self->_uGlColor = glGetUniformLocation((GLuint)self->_program, "u_glColor"));
    (self->_uUseTexture = glGetUniformLocation((GLuint)self->_program, "u_useTexture"));
    glUniform1i(self->_uTexture, 0);
    glUniform4f(self->_uGlColor, 1.0f, 1.0f, 1.0f, 1.0f);
    glUniform1f(self->_uUseTexture, 0.0f);
    (self->iGlRed = (self->iGlGreen = (self->iGlBlue = (self->iGlAlpha = 255))));
    (self->iDrawMode = (-1));
    (self->iBindID = (-1));
    (self->iPrimitiveType = (-1));
    (self->iVertexCount = 0);
    (self->iCoordCount = 0);
    (self->iColorCount = 0);
    (self->iIndexCount = 0);
    (self->iIndexPos = 0);
    (self->_matrixStackPtr = 0);
    (self->_pushMatrix = 0);
    GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
    if (((gw != NULL) && (gw->iScreenScalWidth > 0))) {
        {
        float l = (-(gw->iScreenScalWidth / 2.0f));
        float r = (gw->iScreenScalWidth / 2.0f);
        float b = (-(gw->iScreenScalHeight / 2.0f));
        float t = (gw->iScreenScalHeight / 2.0f);
        GLMatrix_orthoM(self->_orthoMatrix, 0, l, r, b, t, -100.0f, 100.0f);
        }
    } else {
        {
        GLMatrix_setIdentityM(self->_currentModelMatrix, 0);
        }
    }
    Graphics2D_uploadMVP(self);
}

/* parcial: 6 TODO */
int32_t Graphics2D_compileShader(Graphics2D *self, int32_t type, const char * source) {
    (void)self;
    GLuint shader = glCreateShader((GLenum)type);
    if (shader != 0) {
        glShaderSource(shader, source);
        glCompileShader(shader);
    }
    return (int32_t)shader;
}

/* completo: 0 TODO */
void Graphics2D_matrixPush(Graphics2D *self) {
    if ((self->_matrixStackPtr < Graphics2D_MATRIX_STACK_DEPTH)) {
        J2C_arraycopy(self->_currentModelMatrix, 0, self->_matrixStack[self->_matrixStackPtr], 0, 16, sizeof(float));
        self->_matrixStackPtr++;
    }
}

/* completo: 0 TODO */
void Graphics2D_matrixPop(Graphics2D *self) {
    if ((self->_matrixStackPtr > 0)) {
        self->_matrixStackPtr--;
        J2C_arraycopy(self->_matrixStack[self->_matrixStackPtr], 0, self->_currentModelMatrix, 0, 16, sizeof(float));
    }
}

/* parcial: 3 TODO */
void Graphics2D_uploadMVP(Graphics2D *self) {
    GLMatrix_multiplyMM(self->_mvpMatrix, 0, self->_orthoMatrix, 0, self->_currentModelMatrix, 0);
    if (self->_uMvpMatrix >= 0) glUniformMatrix4fv(self->_uMvpMatrix, 1, GL_FALSE, self->_mvpMatrix);
}

/* parcial: 2 TODO */
void Graphics2D_viewport(Graphics2D *self, GL10 * gl, int32_t x, int32_t y, int32_t width, int32_t height) {
    if (((((self->_viewport[0] != x) || (self->_viewport[1] != y)) || (self->_viewport[2] != width)) || (self->_viewport[3] != height))) {
        {
        Graphics2D_flash(self, gl);
        (self->_viewport[0] = x);
        (self->_viewport[1] = y);
        (self->_viewport[2] = width);
        (self->_viewport[3] = height);
        if (self->_fixed) {
            {
            glViewport(x, y, width, height);
            Graphics2D_applyFixedOrtho(self, gl);
            return;
            }
        }
        glViewport(x, y, width, height);
        }
    }
}

/* parcial: 8 TODO */
void Graphics2D_clear(Graphics2D *self, GL10 * gl) {
    if (self->_fixed) {
        {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }
    } else {
        {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }
    }
    (self->iBindID = (-1));
    (self->iPrimitiveType = (-1));
    (self->iIndexCount = 0);
    (self->iIndexPos = 0);
    (self->iVertexCount = 0);
    (self->iCoordCount = 0);
    (self->iColorCount = 0);
}

/* completo: 0 TODO */
void Graphics2D_invalidateGLState(Graphics2D *self) {
    (self->iDrawMode = (-1));
    (self->iBindID = (-1));
    (self->iPrimitiveType = (-1));
    Graphics2D_rebind(self);
}

/* parcial: 2 TODO */
void Graphics2D_rebind(Graphics2D *self) {
    if ((self->_program != 0)) {
        {
        glUseProgram(self->_program);
        }
    }
}

/* completo: 0 TODO */
void Graphics2D_clearMatrix(Graphics2D *self, GL10 * gl) {
    if ((self->_pushMatrix > 0)) {
        {
        Graphics2D_flash(self, gl);
        }
    }
    for (int32_t i = 0; (i < self->_pushMatrix); (i++)) {
        {
        if (self->_fixed) {
            GL10_glPopMatrix();
        } else {
            Graphics2D_matrixPop(self);
        }
        }
    }
    (self->_pushMatrix = 0);
    (self->_scal[0] = 100);
    (self->_scal[1] = 100);
    (self->_scal[2] = 100);
    (self->_translate[0] = 0);
    (self->_translate[1] = 0);
    (self->_translate[2] = 0);
}

/* parcial: 2 TODO */
void Graphics2D_setMatrix(Graphics2D *self, GL10 * gl, int32_t sx, int32_t sy, int32_t sz, int32_t x, int32_t y, int32_t z) {
    if (((((((self->_scal[0] != sx) || (self->_scal[1] != sy)) || (self->_scal[2] != sz)) || (self->_translate[0] != x)) || (self->_translate[1] != y)) || (self->_translate[2] != z))) {
        {
        Graphics2D_flash(self, gl);
        (self->_translate[0] = x);
        (self->_translate[1] = y);
        (self->_translate[2] = z);
        (self->_scal[0] = sx);
        (self->_scal[1] = sy);
        (self->_scal[2] = sz);
        if (self->_fixed) {
            {
            GL10_glPushMatrix();
            GL10_glTranslatef(x, y, z);
            GL10_glScalef((sx / 100.0f), (sy / 100.0f), (sz / 100.0f));
            }
        } else {
            {
            Graphics2D_matrixPush(self);
            GLMatrix_translateM(self->_currentModelMatrix, 0, (float)x, (float)y, (float)z);
            GLMatrix_scaleM(self->_currentModelMatrix, 0, sx / 100.0f, sy / 100.0f, sz / 100.0f);
            }
        }
        (self->_pushMatrix++);
        }
    }
}

/* parcial: 1 TODO */
void Graphics2D_scal(Graphics2D *self, GL10 * gl, int32_t sx, int32_t sy, int32_t sz) {
    if ((((self->_scal[0] != sx) || (self->_scal[1] != sy)) || (self->_scal[2] != sz))) {
        {
        Graphics2D_flash(self, gl);
        (self->_scal[0] = sx);
        (self->_scal[1] = sy);
        (self->_scal[2] = sz);
        if (self->_fixed) {
            {
            GL10_glPushMatrix();
            GL10_glScalef((sx / 100.0f), (sy / 100.0f), (sz / 100.0f));
            }
        } else {
            {
            Graphics2D_matrixPush(self);
            GLMatrix_scaleM(self->_currentModelMatrix, 0, sx / 100.0f, sy / 100.0f, sz / 100.0f);
            }
        }
        (self->_pushMatrix++);
        }
    }
}

/* parcial: 1 TODO */
void Graphics2D_translate(Graphics2D *self, GL10 * gl, int32_t x, int32_t y, int32_t z) {
    if ((((self->_translate[0] != x) || (self->_translate[1] != y)) || (self->_translate[2] != z))) {
        {
        Graphics2D_flash(self, gl);
        (self->_translate[0] = x);
        (self->_translate[1] = y);
        (self->_translate[2] = z);
        if (self->_fixed) {
            {
            GL10_glPushMatrix();
            GL10_glTranslatef(x, y, z);
            }
        } else {
            {
            Graphics2D_matrixPush(self);
            GLMatrix_translateM(self->_currentModelMatrix, 0, (float)x, (float)y, 0.0f);
            }
        }
        (self->_pushMatrix++);
        }
    }
}

/* completo: 0 TODO */
void Graphics2D_bindTexture(Graphics2D *self, GL10 * gl, int32_t id) {
    if ((self->iPrimitiveType != Graphics2D_PRIMITIVE_TYPE_TEXURE)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = id);
        return;
        }
    }
    if ((self->iBindID != id)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = id);
        }
    }
}

/* Envia o lote acumulado ao backend GLES emulado do PSP. */
void Graphics2D_flash(Graphics2D *self, GL10 * gl) {
    (void)gl;
    if ((self == NULL) || (self->iVertexCount <= 0)) {
        if (self) self->iVertexCount = 0;
        return;
    }
    (self->iFlashCount++);
    if (self->_fixed) {
        Graphics2D_flashFixed(self, gl);
        self->iIndexCount = self->iIndexPos = self->iVertexCount = self->iCoordCount = self->iColorCount = 0;
        return;
    }
    Graphics2D_uploadMVP(self);
    /* Java: copia vertices, indices, cores e UVs do lote para os buffers antes do draw. */
    ShortBuffer_positionSet(self->_vertexBuffer[0], 0);
    ShortBuffer_putArray(self->_vertexBuffer[0], self->_vertex[0]);
    ShortBuffer_positionSet(self->_vertexBuffer[0], 0);
    ByteBuffer_clear(self->_indexBuffer);
    ByteBuffer_putBuf(self->_indexBuffer, (const uint8_t *)self->_vertexindex, 0, self->iIndexCount);
    if (self->_aPosition >= 0 && self->_vertexBuffer[0] != NULL) {
        glEnableVertexAttribArray((GLuint)self->_aPosition);
        glVertexAttribPointer((GLuint)self->_aPosition, 2, GL_SHORT, GL_FALSE, 0, self->_vertexBuffer[0]->d);
    }
    ByteBuffer_positionSet(self->_indexBuffer, 0);
    if (self->iPrimitiveType == 1) {
        FloatBuffer_positionSet(self->_colorBuffer[0], 0);
        FloatBuffer_putArray(self->_colorBuffer[0], self->_color[0]);
        FloatBuffer_positionSet(self->_colorBuffer[0], 0);
        if (self->_aColor >= 0) {
            glEnableVertexAttribArray((GLuint)self->_aColor);
            glVertexAttribPointer((GLuint)self->_aColor, 4, GL_FLOAT, GL_FALSE, 0, self->_colorBuffer[0]->d);
        }
        glUniform1f(self->_uUseTexture, 0.0f);
    } else if (self->iPrimitiveType == 3) {
        FloatBuffer_positionSet(self->_coordBuffer[0], 0);
        FloatBuffer_putArray(self->_coordBuffer[0], self->_coord[0]);
        FloatBuffer_positionSet(self->_coordBuffer[0], 0);
        if (self->_aTexCoord >= 0) {
            glEnableVertexAttribArray((GLuint)self->_aTexCoord);
            glVertexAttribPointer((GLuint)self->_aTexCoord, 2, GL_FLOAT, GL_FALSE, 0, self->_coordBuffer[0]->d);
        }
        glUniform1f(self->_uUseTexture, 1.0f);
        glActiveTexture(0x84C0);
        glBindTexture(GL_TEXTURE_2D, (GLuint)(self->iBindID > 0 ? self->iBindID : 0));
    }
    glDrawElements(GL_TRIANGLES, self->iIndexCount, GL_UNSIGNED_BYTE, self->_indexBuffer->d);
    if (self->_aPosition >= 0) glDisableVertexAttribArray((GLuint)self->_aPosition);
    if (self->_aColor >= 0) glDisableVertexAttribArray((GLuint)self->_aColor);
    if (self->_aTexCoord >= 0) glDisableVertexAttribArray((GLuint)self->_aTexCoord);
    self->iIndexCount = self->iIndexPos = self->iVertexCount = self->iCoordCount = self->iColorCount = 0;
}

/* completo: 0 TODO */
void Graphics2D_drawTexture__0(Graphics2D *self, GL10 * gl, int32_t id, int32_t x, int32_t y, int32_t width, int32_t height, float ux, float uy, float uw, float uh) {
    if ((self->iPrimitiveType != Graphics2D_PRIMITIVE_TYPE_TEXURE)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = id);
        }
    }
    if ((self->iBindID != id)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = id);
        }
    } else if ((self->iVertexCount > 115)) {
        {
        Graphics2D_flash(self, gl);
        }
    }
    (self->iPrimitiveType = Graphics2D_PRIMITIVE_TYPE_TEXURE);
    int8_t * vi = self->_vertexindex;
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 1))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 3))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (self->iIndexPos += 4);
    int16_t * v = self->_vertex[0];
    (v[(self->iVertexCount++)] = ((int16_t)(x)));
    (v[(self->iVertexCount++)] = ((int16_t)((-y))));
    (v[(self->iVertexCount++)] = ((int16_t)(x)));
    (v[(self->iVertexCount++)] = ((int16_t)((-(y + height)))));
    (v[(self->iVertexCount++)] = ((int16_t)((x + width))));
    (v[(self->iVertexCount++)] = ((int16_t)((-(y + height)))));
    (v[(self->iVertexCount++)] = ((int16_t)((x + width))));
    (v[(self->iVertexCount++)] = ((int16_t)((-y))));
    float * c = self->_coord[0];
    (c[(self->iCoordCount++)] = ux);
    (c[(self->iCoordCount++)] = uy);
    (c[(self->iCoordCount++)] = ux);
    (c[(self->iCoordCount++)] = (uy + uh));
    (c[(self->iCoordCount++)] = (ux + uw));
    (c[(self->iCoordCount++)] = (uy + uh));
    (c[(self->iCoordCount++)] = (ux + uw));
    (c[(self->iCoordCount++)] = uy);
}

/* completo: 0 TODO */
void Graphics2D_drawTexture__1(Graphics2D *self, GL10 * gl, int32_t textureId, int32_t drawX, int32_t drawY, int32_t srcX, int32_t srcY, int32_t srcWidth, int32_t srcHeight, float u, float v, float uSize, float vSize, int32_t drawFlags, int32_t rotate, float scaleX, float scaleY) {
    if (((srcWidth == 0) || (srcHeight == 0))) {
        return;
    }
    if ((self->iPrimitiveType != Graphics2D_PRIMITIVE_TYPE_TEXURE)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = textureId);
        }
    }
    if ((self->iBindID != textureId)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = textureId);
        }
    } else if ((self->iVertexCount > 115)) {
        {
        Graphics2D_flash(self, gl);
        }
    }
    (self->iPrimitiveType = Graphics2D_PRIMITIVE_TYPE_TEXURE);
    if ((((drawFlags & Graphics2D_DRAW_FLIP_H) != 0) && ((drawFlags & Graphics2D_DRAW_FLIP_V) != 0))) {
        {
        (self->_vertexWork[0] = (srcX + (srcWidth * scaleX)));
        (self->_vertexWork[1] = (srcY + (srcHeight * scaleY)));
        (self->_vertexWork[2] = (srcX + (srcWidth * scaleX)));
        (self->_vertexWork[3] = srcY);
        (self->_vertexWork[4] = srcX);
        (self->_vertexWork[5] = srcY);
        (self->_vertexWork[6] = srcX);
        (self->_vertexWork[7] = (srcY + (srcHeight * scaleY)));
        }
    } else if (((drawFlags & Graphics2D_DRAW_FLIP_H) != 0)) {
        {
        (self->_vertexWork[0] = (srcX + (srcWidth * scaleX)));
        (self->_vertexWork[1] = srcY);
        (self->_vertexWork[2] = (srcX + (srcWidth * scaleX)));
        (self->_vertexWork[3] = (srcY + (srcHeight * scaleY)));
        (self->_vertexWork[4] = srcX);
        (self->_vertexWork[5] = (srcY + (srcHeight * scaleY)));
        (self->_vertexWork[6] = srcX);
        (self->_vertexWork[7] = srcY);
        }
    } else if (((drawFlags & Graphics2D_DRAW_FLIP_V) != 0)) {
        {
        (self->_vertexWork[0] = srcX);
        (self->_vertexWork[1] = (srcY + (srcHeight * scaleY)));
        (self->_vertexWork[2] = srcX);
        (self->_vertexWork[3] = srcY);
        (self->_vertexWork[4] = (srcX + (srcWidth * scaleX)));
        (self->_vertexWork[5] = srcY);
        (self->_vertexWork[6] = (srcX + (srcWidth * scaleX)));
        (self->_vertexWork[7] = (srcY + (srcHeight * scaleY)));
        }
    } else {
        {
        (self->_vertexWork[0] = srcX);
        (self->_vertexWork[1] = srcY);
        (self->_vertexWork[2] = srcX);
        (self->_vertexWork[3] = (srcY + (srcHeight * scaleY)));
        (self->_vertexWork[4] = (srcX + (srcWidth * scaleX)));
        (self->_vertexWork[5] = (srcY + (srcHeight * scaleY)));
        (self->_vertexWork[6] = (srcX + (srcWidth * scaleX)));
        (self->_vertexWork[7] = srcY);
        }
    }
    if ((rotate != 0)) {
        {
        int32_t rotatedAngle = (((drawFlags & Graphics2D_DRAW_FLIP_H) != 0) ? (360 - (rotate % 360)) : (rotate % 360));
        float rad = (rotatedAngle * Graphics2D_PI);
        float sin = ((float)(sinf(rad)));
        float cos = ((float)(cosf(rad)));
        for (int32_t idx = 0; (idx < 4); (idx++)) {
            {
            float px = self->_vertexWork[(idx << 1)];
            float py = self->_vertexWork[((idx << 1) + 1)];
            if (((drawFlags & Graphics2D_DRAW_FLIP_H) != 0)) {
                (px -= (srcWidth * scaleX));
            }
            if (((drawFlags & Graphics2D_DRAW_FLIP_V) != 0)) {
                (py -= (srcHeight * scaleY));
            }
            (self->_vertexWork[(idx << 1)] = ((px * cos) - (py * sin)));
            (self->_vertexWork[((idx << 1) + 1)] = ((py * cos) + (px * sin)));
            if (((drawFlags & Graphics2D_DRAW_FLIP_H) != 0)) {
                (self->_vertexWork[(idx << 1)] += (srcWidth * scaleX));
            }
            if (((drawFlags & Graphics2D_DRAW_FLIP_V) != 0)) {
                (self->_vertexWork[((idx << 1) + 1)] += (srcHeight * scaleY));
            }
            }
        }
        }
    }
    int8_t * idxBuf = self->_vertexindex;
    (idxBuf[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (idxBuf[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 1))));
    (idxBuf[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (idxBuf[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (idxBuf[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 3))));
    (idxBuf[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (self->iIndexPos += 4);
    int16_t * vert = self->_vertex[0];
    (vert[(self->iVertexCount++)] = ((int16_t)((drawX + self->_vertexWork[0]))));
    (vert[(self->iVertexCount++)] = ((int16_t)((-(drawY + self->_vertexWork[1])))));
    (vert[(self->iVertexCount++)] = ((int16_t)((drawX + self->_vertexWork[2]))));
    (vert[(self->iVertexCount++)] = ((int16_t)((-(drawY + self->_vertexWork[3])))));
    (vert[(self->iVertexCount++)] = ((int16_t)((drawX + self->_vertexWork[4]))));
    (vert[(self->iVertexCount++)] = ((int16_t)((-(drawY + self->_vertexWork[5])))));
    (vert[(self->iVertexCount++)] = ((int16_t)((drawX + self->_vertexWork[6]))));
    (vert[(self->iVertexCount++)] = ((int16_t)((-(drawY + self->_vertexWork[7])))));
    float * uvBuf = self->_coord[0];
    (uvBuf[(self->iCoordCount++)] = u);
    (uvBuf[(self->iCoordCount++)] = v);
    (uvBuf[(self->iCoordCount++)] = u);
    (uvBuf[(self->iCoordCount++)] = (v + vSize));
    (uvBuf[(self->iCoordCount++)] = (u + uSize));
    (uvBuf[(self->iCoordCount++)] = (v + vSize));
    (uvBuf[(self->iCoordCount++)] = (u + uSize));
    (uvBuf[(self->iCoordCount++)] = v);
}

/* completo: 0 TODO */
void Graphics2D_drawTexture__2(Graphics2D *self, GL10 * gl, int32_t id, int32_t * iArr, float * fArr) {
    if ((self->iPrimitiveType != Graphics2D_PRIMITIVE_TYPE_TEXURE)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = id);
        }
    }
    if ((self->iBindID != id)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = id);
        }
    } else if ((self->iVertexCount > 115)) {
        {
        Graphics2D_flash(self, gl);
        }
    }
    (self->iPrimitiveType = Graphics2D_PRIMITIVE_TYPE_TEXURE);
    int8_t * vi = self->_vertexindex;
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 1))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 3))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (self->iIndexPos += 4);
    int16_t * sArr = self->_vertex[0];
    (sArr[(self->iVertexCount++)] = ((int16_t)(iArr[0])));
    (sArr[(self->iVertexCount++)] = ((int16_t)(iArr[1])));
    (sArr[(self->iVertexCount++)] = ((int16_t)(iArr[2])));
    (sArr[(self->iVertexCount++)] = ((int16_t)(iArr[3])));
    (sArr[(self->iVertexCount++)] = ((int16_t)(iArr[4])));
    (sArr[(self->iVertexCount++)] = ((int16_t)(iArr[5])));
    (sArr[(self->iVertexCount++)] = ((int16_t)(iArr[8])));
    (sArr[(self->iVertexCount++)] = ((int16_t)(iArr[9])));
    float * cArr = self->_coord[0];
    (cArr[(self->iCoordCount++)] = fArr[0]);
    (cArr[(self->iCoordCount++)] = fArr[1]);
    (cArr[(self->iCoordCount++)] = fArr[2]);
    (cArr[(self->iCoordCount++)] = fArr[3]);
    (cArr[(self->iCoordCount++)] = fArr[4]);
    (cArr[(self->iCoordCount++)] = fArr[5]);
    (cArr[(self->iCoordCount++)] = fArr[8]);
    (cArr[(self->iCoordCount++)] = fArr[9]);
}

/* completo: 0 TODO */
void Graphics2D_drawFillRect(Graphics2D *self, GL10 * gl, int32_t x, int32_t y, int32_t width, int32_t height) {
    if ((self->iPrimitiveType != Graphics2D_PRIMITIVE_TYPE_FILLRECT)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = (-1));
        }
    } else if ((self->iVertexCount > 109)) {
        {
        Graphics2D_flash(self, gl);
        }
    }
    (self->iPrimitiveType = Graphics2D_PRIMITIVE_TYPE_FILLRECT);
    int8_t * vi = self->_vertexindex;
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 1))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 3))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (self->iIndexPos += 4);
    int16_t * v = self->_vertex[0];
    (v[(self->iVertexCount++)] = ((int16_t)(x)));
    (v[(self->iVertexCount++)] = ((int16_t)((-y))));
    (v[(self->iVertexCount++)] = ((int16_t)(x)));
    (v[(self->iVertexCount++)] = ((int16_t)((-(y + height)))));
    (v[(self->iVertexCount++)] = ((int16_t)((x + width))));
    (v[(self->iVertexCount++)] = ((int16_t)((-(y + height)))));
    (v[(self->iVertexCount++)] = ((int16_t)((x + width))));
    (v[(self->iVertexCount++)] = ((int16_t)((-y))));
    float r = (self->iRed / 255.0f);
    float g = (self->iGreen / 255.0f);
    float b = (self->iBlue / 255.0f);
    float a = (self->iAlpha / 255.0f);
    float * col = self->_color[0];
    for (int32_t i = 0; (i < 4); (i++)) {
        {
        (col[(self->iColorCount++)] = r);
        (col[(self->iColorCount++)] = g);
        (col[(self->iColorCount++)] = b);
        (col[(self->iColorCount++)] = a);
        }
    }
}

/* completo: 0 TODO */
void Graphics2D_drawRect(Graphics2D *self, GL10 * gl, int32_t x, int32_t y, int32_t width, int32_t height) {
    if ((self->iPrimitiveType != Graphics2D_PRIMITIVE_TYPE_RECT)) {
        {
        Graphics2D_flash(self, gl);
        (self->iBindID = (-1));
        }
    } else if ((self->iVertexCount > 109)) {
        {
        Graphics2D_flash(self, gl);
        }
    }
    (self->iPrimitiveType = Graphics2D_PRIMITIVE_TYPE_RECT);
    int8_t * vi = self->_vertexindex;
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 1))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 0))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 3))));
    (vi[(self->iIndexCount++)] = ((int8_t)((self->iIndexPos + 2))));
    (self->iIndexPos += 4);
    int16_t * v = self->_vertex[0];
    (v[(self->iVertexCount++)] = ((int16_t)(x)));
    (v[(self->iVertexCount++)] = ((int16_t)((-y))));
    (v[(self->iVertexCount++)] = ((int16_t)(x)));
    (v[(self->iVertexCount++)] = ((int16_t)((-(y + height)))));
    (v[(self->iVertexCount++)] = ((int16_t)((x + width))));
    (v[(self->iVertexCount++)] = ((int16_t)((-(y + height)))));
    (v[(self->iVertexCount++)] = ((int16_t)((x + width))));
    (v[(self->iVertexCount++)] = ((int16_t)((-y))));
    float r = (self->iRed / 255.0f);
    float g = (self->iGreen / 255.0f);
    float b = (self->iBlue / 255.0f);
    float a = (self->iAlpha / 255.0f);
    float * col = self->_color[0];
    for (int32_t i = 0; (i < 4); (i++)) {
        {
        (col[(self->iColorCount++)] = r);
        (col[(self->iColorCount++)] = g);
        (col[(self->iColorCount++)] = b);
        (col[(self->iColorCount++)] = a);
        }
    }
}

/* parcial: 2 TODO */
void Graphics2D_blendFunc(Graphics2D *self, GL10 * gl, int32_t src, int32_t dst) {
    if (self->_fixed) {
        glBlendFunc(self->blendSrc, self->blendDst);
    } else {
        glBlendFunc((GLenum)src, (GLenum)dst);
    }
}

/* parcial: 12 TODO */
void Graphics2D_drawMode(Graphics2D *self, GL10 * gl, int32_t mode) {
    if ((self->iDrawMode != mode)) {
        {
        Graphics2D_flash(self, gl);
        if ((self->iDrawMode == Graphics2D_DRAW_MODE_SUB)) {
            {
            (self->iDrawMode = mode);
            }
        } else {
            {
            (self->iDrawMode = mode);
            }
        }
        switch (mode) {
        case 0:
            (self->blendSrc = GL_SRC_ALPHA);
            (self->blendDst = GL_ONE_MINUS_SRC_ALPHA);
            Graphics2D_blendFunc(self, gl, self->blendSrc, self->blendDst);
            break;
        case 1:
            (self->blendSrc = GL_SRC_ALPHA);
            (self->blendDst = GL_ONE);
            Graphics2D_blendFunc(self, gl, self->blendSrc, self->blendDst);
            break;
        case 3:
            (self->blendSrc = GL_ONE);
            (self->blendDst = GL_ONE_MINUS_SRC_ALPHA);
            Graphics2D_blendFunc(self, gl, self->blendSrc, self->blendDst);
            break;
        }
        }
    }
}

/* parcial: 2 TODO */
void Graphics2D_setColorGl(Graphics2D *self, GL10 * gl, int32_t r, int32_t g, int32_t b, int32_t a) {
    if (((((self->iGlRed != r) || (self->iGlGreen != g)) || (self->iGlBlue != b)) || (self->iGlAlpha != a))) {
        {
        Graphics2D_flash(self, gl);
        if (self->_fixed) {
            {
            GL10_glColor4f((r / 255.0f), (g / 255.0f), (b / 255.0f), (a / 255.0f));
            }
        } else {
            {
            glUniform4f(self->_uGlColor, r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
            }
        }
        (self->iGlRed = r);
        (self->iGlGreen = g);
        (self->iGlBlue = b);
        (self->iGlAlpha = a);
        }
    }
}

/* completo: 0 TODO */
void Graphics2D_setColor(Graphics2D *self, GL10 * gl, int32_t r, int32_t g, int32_t b, int32_t a) {
    (self->iRed = r);
    (self->iGreen = g);
    (self->iBlue = b);
    (self->iAlpha = a);
}

void Graphics2D__clinit(void) {
    Graphics2D_DRAW_FLIP_H = 1;
    Graphics2D_DRAW_FLIP_V = 2;
    Graphics2D_DRAW_MODE_NORMAL = 0;
    Graphics2D_DRAW_MODE_ADD = 1;
    Graphics2D_DRAW_MODE_SUB = 2;
    Graphics2D_DRAW_MODE_NORMAL_ADD = 3;
    Graphics2D_Instance = NULL;
    Graphics2D_PRIMITIVE_TYPE_RECT = 0;
    Graphics2D_PRIMITIVE_TYPE_FILLRECT = 1;
    Graphics2D_PRIMITIVE_TYPE_TRIANGLE = 2;
    Graphics2D_PRIMITIVE_TYPE_TEXURE = 3;
    Graphics2D_BUFFER_PLAN_MAX = 1;
    Graphics2D_BUFFER_SIZE_MAX = 127;
    Graphics2D_PI = 0.017453292f;
    Graphics2D_VERTEX_SHADER = J2C_strkeep(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("attribute vec2 a_position;\n", "attribute vec2 a_texCoord;\n"), "attribute vec4 a_color;\n"), "uniform mat4 u_mvpMatrix;\n"), "varying vec2 v_texCoord;\n"), "varying vec4 v_color;\n"), "void main() {\n"), "    gl_Position = u_mvpMatrix * vec4(a_position, 0.0, 1.0);\n"), "    v_texCoord  = a_texCoord;\n"), "    v_color     = a_color;\n"), "}\n"));
    Graphics2D_FRAGMENT_SHADER = J2C_strkeep(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("precision mediump float;\n", "uniform sampler2D u_texture;\n"), "uniform vec4      u_glColor;\n"), "uniform float     u_useTexture;\n"), "varying vec2 v_texCoord;\n"), "varying vec4 v_color;\n"), "void main() {\n"), "    if (u_useTexture > 0.5) {\n"), "        gl_FragColor = texture2D(u_texture, v_texCoord) * u_glColor;\n"), "    } else {\n"), "        gl_FragColor = v_color;\n"), "    }\n"), "}\n"));
    Graphics2D_MATRIX_STACK_DEPTH = 16;
}

