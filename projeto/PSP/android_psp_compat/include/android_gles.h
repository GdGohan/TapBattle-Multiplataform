#ifndef ANDROID_GLES_H
#define ANDROID_GLES_H
/* android.opengl.GLES20 / GL10 (subconjunto usado por Graphics2D e GL20) sobre o GU do PSP.
 *
 * O PSP nao tem shaders. Os programas GLSL do jogo sao tratados como "shaders conhecidos":
 *   - Graphics2D : a_position/a_texCoord/a_color, u_mvpMatrix, u_texture, u_glColor, u_useTexture
 *   - GL20       : aPos/aColor/aTex, uMVP, uTexture, uColor, uUseTex
 * glGetUniformLocation/glGetAttribLocation reconhecem esses nomes; a transformacao MVP e feita
 * na CPU e o desenho usa sceGuDrawArray com GU_TRANSFORM_2D. Iluminacao nao e emulada.
 * Qualquer outro nome de uniform/atributo retorna -1 (e e registrado como nao suportado). */

typedef uint32_t GLenum; typedef uint32_t GLuint; typedef int32_t GLint; typedef int32_t GLsizei;
typedef float GLfloat; typedef uint8_t GLboolean;

enum {
  GL_FALSE = 0, GL_TRUE = 1,
  GL_TEXTURE_2D = 0x0DE1, GL_BLEND = 0x0BE2, GL_SCISSOR_TEST = 0x0C11, GL_DEPTH_TEST = 0x0B71,
  GL_CULL_FACE = 0x0B44, GL_LIGHTING = 0x0B50, GL_LIGHT0 = 0x4000, GL_ALPHA_TEST = 0x0BC0,
  GL_SRC_ALPHA = 0x0302, GL_ONE_MINUS_SRC_ALPHA = 0x0303, GL_ONE = 1, GL_ZERO = 0,
  GL_SRC_COLOR = 0x0300, GL_ONE_MINUS_SRC_COLOR = 0x0301, GL_DST_COLOR = 0x0306, GL_DST_ALPHA = 0x0304,
  GL_COLOR_BUFFER_BIT = 0x4000, GL_DEPTH_BUFFER_BIT = 0x0100,
  GL_TEXTURE_MIN_FILTER = 0x2801, GL_TEXTURE_MAG_FILTER = 0x2800,
  GL_TEXTURE_WRAP_S = 0x2802, GL_TEXTURE_WRAP_T = 0x2803,
  GL_NEAREST = 0x2600, GL_LINEAR = 0x2601, GL_CLAMP_TO_EDGE = 0x812F, GL_REPEAT = 0x2901,
  GL_UNSIGNED_BYTE = 0x1401, GL_UNSIGNED_SHORT = 0x1403, GL_SHORT = 0x1402, GL_FLOAT = 0x1406,
  GL_RGBA = 0x1908, GL_RGB = 0x1907, GL_ALPHA = 0x1906,
  GL_POINTS = 0, GL_LINES = 1, GL_LINE_STRIP = 3, GL_TRIANGLES = 4, GL_TRIANGLE_STRIP = 5, GL_TRIANGLE_FAN = 6,
  GL_VERTEX_ARRAY = 0x8074, GL_COLOR_ARRAY = 0x8076, GL_TEXTURE_COORD_ARRAY = 0x8078, GL_NORMAL_ARRAY = 0x8075,
  GL_MODELVIEW = 0x1700, GL_PROJECTION = 0x1701, GL_TEXTURE = 0x1702,
  GL_VERTEX_SHADER = 0x8B31, GL_FRAGMENT_SHADER = 0x8B30, GL_COMPILE_STATUS = 0x8B81, GL_LINK_STATUS = 0x8B82,
  GL_NO_ERROR = 0
};

/* --- Contexto de render: o app informa o framebuffer (480x272 no PSP) --- */
bool GLES_init(int fbWidth, int fbHeight);
void GLES_beginFrame(void);     /* sceGuStart + estado base */
void GLES_endFrame(void);       /* sceGuFinish/Sync/SwapBuffers */
void GLES_shutdown(void);

/* --- GLES20: estado --- */
void glViewport(GLint x, GLint y, GLsizei w, GLsizei h);
void glScissor(GLint x, GLint y, GLsizei w, GLsizei h);
void glClearColor(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
void glClear(uint32_t mask);
void glEnable(GLenum cap);
void glDisable(GLenum cap);
GLboolean glIsEnabled(GLenum cap);
void glBlendFunc(GLenum sfactor, GLenum dfactor);
GLenum glGetError(void);
void glGetIntegerv(GLenum pname, GLint *params);
void glPixelStorei(GLenum pname, GLint param);
void glActiveTexture(GLenum texture);

/* --- texturas (RGBA8888 / ALPHA 8 bits; ate 512x512 - maiores sao reduzidas) --- */
void glGenTextures(GLsizei n, GLuint *ids);
void glDeleteTextures(GLsizei n, const GLuint *ids);
void glBindTexture(GLenum target, GLuint id);
void glTexParameteri(GLenum target, GLenum pname, GLint param);
void glTexImage2D(GLenum target, GLint level, GLint internalFormat, GLsizei w, GLsizei h, GLint border,
                  GLenum format, GLenum type, const void *pixels);
bool GLUtils_texImagePtxc(const uint8_t *d, int len);   /* textura pre-convertida (Tools/tcb_convert_assets.py): recorte + CLUT8 prontos, sem PNG nem quantizacao */
void GLUtils_texImage2D(GLenum target, GLint level, const Bitmap *bmp, GLint border);   /* GLUtils.texImage2D */

/* --- shaders (emulados) --- */
GLuint glCreateShader(GLenum type);
void   glShaderSource(GLuint shader, const char *src);
void   glCompileShader(GLuint shader);
void   glGetShaderiv(GLuint shader, GLenum pname, GLint *out);
void   glDeleteShader(GLuint shader);
GLuint glCreateProgram(void);
void   glAttachShader(GLuint program, GLuint shader);
void   glLinkProgram(GLuint program);
void   glGetProgramiv(GLuint program, GLenum pname, GLint *out);
void   glUseProgram(GLuint program);
void   glDeleteProgram(GLuint program);
GLint  glGetUniformLocation(GLuint program, const char *name);
GLint  glGetAttribLocation(GLuint program, const char *name);
void   glUniform1i(GLint loc, GLint v);
void   glUniform1f(GLint loc, GLfloat v);
void   glUniform4f(GLint loc, GLfloat a, GLfloat b, GLfloat c, GLfloat d);
void   glUniform4fv(GLint loc, GLsizei count, const GLfloat *v);
void   glUniformMatrix4fv(GLint loc, GLsizei count, GLboolean transpose, const GLfloat *m);
void   glEnableVertexAttribArray(GLuint idx);
void   glDisableVertexAttribArray(GLuint idx);
void   glVertexAttribPointer(GLuint idx, GLint size, GLenum type, GLboolean norm, GLsizei stride, const void *ptr);
void   glVertexAttrib4f(GLuint idx, GLfloat x, GLfloat y, GLfloat z, GLfloat w);
void   glDrawArrays(GLenum mode, GLint first, GLsizei count);
void   glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *indices);

/* --- GL10 (pipeline fixo) - funcoes com prefixo GL10_ para nao colidir com GLES20 --- */
void GL10_glMatrixMode(GLenum m);
void GL10_glLoadIdentity(void);
void GL10_glPushMatrix(void);
void GL10_glPopMatrix(void);
void GL10_glTranslatef(GLfloat x, GLfloat y, GLfloat z);
void GL10_glScalef(GLfloat x, GLfloat y, GLfloat z);
void GL10_glRotatef(GLfloat a, GLfloat x, GLfloat y, GLfloat z);
void GL10_glOrthof(GLfloat l, GLfloat r, GLfloat b, GLfloat t, GLfloat n, GLfloat f);
void GL10_glColor4f(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
void GL10_glEnableClientState(GLenum a);
void GL10_glDisableClientState(GLenum a);
void GL10_glVertexPointer(GLint size, GLenum type, GLsizei stride, const void *p);
void GL10_glTexCoordPointer(GLint size, GLenum type, GLsizei stride, const void *p);
void GL10_glColorPointer(GLint size, GLenum type, GLsizei stride, const void *p);
void GL10_glNormalPointer(GLenum type, GLsizei stride, const void *p);   /* aceito e ignorado */
void GL10_glLightfv(GLenum light, GLenum pname, const GLfloat *params);    /* sem iluminacao: no-op registrado */
static inline void GL10_glLightfvOffset(GLenum light, GLenum pname, const GLfloat *params, int offset) { (void)offset; GL10_glLightfv(light, pname, params); }
void GL10_glDrawArrays(GLenum mode, GLint first, GLsizei count);
void GL10_glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *indices);

/* --- parte portavel e testavel no host: preparo de textura e montagem de vertices --- */
/* pw/ph = potencia de 2 (<=512). Normal: `data` ABGR8888 (pw*ph). Compactada (so se o backend declarar `compact`):
 * `idx` (pw*ph indices de 8 bits) + `clut` (nclut cores ABGR8888, entrada 0 = transparente) e `data` = NULL. */
typedef struct { uint32_t *data; int w, h, pw, ph; uint8_t *idx; uint32_t *clut; int nclut; } GLTexImage;
bool GLTex_prepare(GLTexImage *out, const void *pixels, int w, int h, GLenum format);  /* RGBA->ABGR do GU */
void GLTex_free(GLTexImage *t);
typedef struct { float u, v; uint32_t color; float x, y, z; } GLVertex;     /* layout do GU (tex,cor,pos) */
/* Aplica mvp (column-major) e viewport/scissor: gera vertices em coords de tela (origem no topo-esquerdo). */
void GLVert_project(GLVertex *out, const float *pos, int posSize, const float *mvp,
                    int vpX, int vpY, int vpW, int vpH, int fbH);
#endif
