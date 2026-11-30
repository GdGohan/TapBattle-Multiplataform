package javax.microedition.khronos.opengles;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.opengl.GLES20;
import android.opengl.Matrix;
import android.util.Log;

import java.nio.*;
import java.util.*;

/**
 * Adaptador GL10 (OpenGL ES 1.x, pipeline fixo) -> GLES 2.0 (shaders).
 *
 * O jogo continua chamando a interface GL10; quando o aparelho tem ES 2.0 o AndroidGLRender entrega uma
 * instancia desta classe no lugar do GL10 "cru" e cada chamada e traduzida:
 *  - pilhas de matrizes (modelview/projection) ficam na CPU e sobem como uniform;
 *  - glEnableClientState/glXxxPointer viram atributos de vertice;
 *  - iluminacao do ES 1 (luzes 0..7, material, ambiente global) e feita no vertex shader;
 *  - GL_TEXTURE_2D, glColor4f e alpha test sao tratados no fragment shader;
 *  - o resto (blend, depth, cull, scissor, viewport, texturas...) vai direto para o GLES20.
 *
 * Importante: TODAS as sobrecargas da interface GL10 (as de Buffer) estao implementadas. Quem chama por uma
 * referencia GL10 so enxerga essas; as sobrecargas com FloatBuffer/IntBuffer sao apenas atalhos.
 *
 * Uma instancia vale para UM contexto EGL: se o contexto for recriado, crie outra instancia.
 */
public class GL20 implements GL10 {

  private static final String TAG = "GL20";

  // ---------------- MATRIZES ----------------
  private final float[] projectionMatrix = new float[16];
  private final float[] modelViewMatrix = new float[16];
  private final float[] textureMatrix = new float[16];   // ignorada no desenho (so absorve chamadas)
  private final float[] mvpMatrix = new float[16];
  private final float[] normalMatrix4 = new float[16];
  private final float[] tmp16 = new float[16];
  private final float[] normalMat3 = new float[9];
  private int matrixMode = GL10.GL_MODELVIEW;
  private final Stack<float[]> projectionStack = new Stack<>();
  private final Stack<float[]> modelViewStack = new Stack<>();
  private final Stack<float[]> textureStack = new Stack<>();

  // ---------------- PONTEIROS DE VERTICE ----------------
  private static final class Ptr {
    Buffer buf; int size = 4; int type = GL10.GL_FLOAT; int stride = 0;
  }
  private final Ptr vertexPtr = new Ptr(), colorPtr = new Ptr(), normalPtr = new Ptr(), texPtr = new Ptr();
  private boolean vertexEnabled = false, colorEnabled = false, normalEnabled = false, texEnabled = false;

  // ---------------- SHADER ----------------
  private int shaderProgram = -1;
  private int aPos, aColor, aNormal, aTex;
  private int uMVP, uMV, uNormalMat, uColor, uTexture, uUseTex, uLighting, uGlobalAmbient;
  private int uMatAmb, uMatDiff, uMatEmis, uAlphaOn, uAlphaFunc, uAlphaRef, uPointSize;
  private int[] uLightOn = new int[8], uLightAmb = new int[8], uLightDiff = new int[8], uLightPos = new int[8];

  // ---------------- TEXTURAS ----------------
  private int boundTexture = 0;

  // ---------------- ESTADOS ----------------
  private boolean texture2dEnabled = false;
  private boolean lightingEnabled = false;
  private boolean alphaTestEnabled = false;
  private boolean fogEnabled = false;
  private int alphaFunc = GL10.GL_ALWAYS;
  private float alphaRef = 0f;
  private final float[] curColor = {1, 1, 1, 1};
  private final float[] curNormal = {0, 0, 1};
  private float pointSize = 1f;

  // ---------------- LUZ ----------------
  private static final int MAX_LIGHTS = 8;
  private final boolean[] lightEnabled = new boolean[MAX_LIGHTS];
  private final float[][] lightAmbient = new float[MAX_LIGHTS][4];
  private final float[][] lightDiffuse = new float[MAX_LIGHTS][4];
  private final float[][] lightSpecular = new float[MAX_LIGHTS][4];
  private final float[][] lightPosition = new float[MAX_LIGHTS][4]; // ja em coordenadas de olho
  private final float[] globalAmbient = {0.2f, 0.2f, 0.2f, 1f};

  // ---------------- MATERIAL (defaults do ES 1.x) ----------------
  private final float[] matAmbient = {0.2f, 0.2f, 0.2f, 1f};
  private final float[] matDiffuse = {0.8f, 0.8f, 0.8f, 1f};
  private final float[] matSpecular = {0f, 0f, 0f, 1f};
  private final float[] matEmission = {0f, 0f, 0f, 1f};
  private float matShininess = 0;

  // ---------------- CONSTRUTOR ----------------
  public GL20() {
    Matrix.setIdentityM(projectionMatrix, 0);
    Matrix.setIdentityM(modelViewMatrix, 0);
    Matrix.setIdentityM(textureMatrix, 0);
    for (int i = 0; i < MAX_LIGHTS; i++) {
      lightEnabled[i] = false;
      float d = (i == 0) ? 1f : 0f; // defaults do ES 1: so a luz 0 tem difusa/especular brancas
      lightAmbient[i][3] = 1f;
      lightDiffuse[i][0] = lightDiffuse[i][1] = lightDiffuse[i][2] = d; lightDiffuse[i][3] = 1f;
      lightSpecular[i][0] = lightSpecular[i][1] = lightSpecular[i][2] = d; lightSpecular[i][3] = 1f;
      lightPosition[i][2] = 1f; // (0,0,1,0)
    }
  }

  // =====================================================================
  // MATRIZES
  // =====================================================================
  private float[] cur() {
    if (matrixMode == GL10.GL_MODELVIEW) return modelViewMatrix;
    if (matrixMode == GL10.GL_PROJECTION) return projectionMatrix;
    return textureMatrix;
  }
  private Stack<float[]> curStack() {
    if (matrixMode == GL10.GL_MODELVIEW) return modelViewStack;
    if (matrixMode == GL10.GL_PROJECTION) return projectionStack;
    return textureStack;
  }

  public void glMatrixMode(int mode) { matrixMode = mode; }
  public void glLoadIdentity() { Matrix.setIdentityM(cur(), 0); }
  public void glPushMatrix() { curStack().push(cur().clone()); }
  public void glPopMatrix() {
    Stack<float[]> s = curStack();
    if (!s.isEmpty()) System.arraycopy(s.pop(), 0, cur(), 0, 16);
  }
  public void glTranslatef(float x, float y, float z) { Matrix.translateM(cur(), 0, x, y, z); }
  public void glRotatef(float angle, float x, float y, float z) { Matrix.rotateM(cur(), 0, angle, x, y, z); }
  public void glScalef(float x, float y, float z) { Matrix.scaleM(cur(), 0, x, y, z); }
  public void glLoadMatrixf(float[] m, int offset) { System.arraycopy(m, offset, cur(), 0, 16); }
  public void glLoadMatrixf(FloatBuffer b) { int p = b.position(); b.get(tmp16, 0, 16); b.position(p); glLoadMatrixf(tmp16, 0); }
  public void glMultMatrixf(float[] m, int offset) {
    float[] c = cur();
    Matrix.multiplyMM(tmp16, 0, c, 0, m, offset);
    System.arraycopy(tmp16, 0, c, 0, 16);
  }
  public void glMultMatrixf(FloatBuffer b) {
    float[] m = new float[16]; int p = b.position(); b.get(m, 0, 16); b.position(p); glMultMatrixf(m, 0);
  }
  public void glOrthof(float l, float r, float b, float t, float n, float f) {
    float[] o = new float[16];
    Matrix.orthoM(o, 0, l, r, b, t, n, f);
    glMultMatrixf(o, 0); // ES 1: multiplica a matriz corrente (normalmente identidade)
  }
  public void glFrustumf(float l, float r, float b, float t, float n, float f) {
    float[] o = new float[16];
    Matrix.frustumM(o, 0, l, r, b, t, n, f);
    glMultMatrixf(o, 0);
  }
  // ponto fixo (16.16)
  private static float fx(int v) { return v / 65536f; }
  public void glTranslatex(int x, int y, int z) { glTranslatef(fx(x), fx(y), fx(z)); }
  public void glRotatex(int a, int x, int y, int z) { glRotatef(fx(a), fx(x), fx(y), fx(z)); }
  public void glScalex(int x, int y, int z) { glScalef(fx(x), fx(y), fx(z)); }
  public void glOrthox(int l, int r, int b, int t, int n, int f) { glOrthof(fx(l), fx(r), fx(b), fx(t), fx(n), fx(f)); }
  public void glFrustumx(int l, int r, int b, int t, int n, int f) { glFrustumf(fx(l), fx(r), fx(b), fx(t), fx(n), fx(f)); }
  public void glLoadMatrixx(int[] m, int o) { float[] f = new float[16]; for (int i = 0; i < 16; i++) f[i] = fx(m[o + i]); glLoadMatrixf(f, 0); }
  public void glLoadMatrixx(IntBuffer b) { float[] f = new float[16]; int p = b.position(); for (int i = 0; i < 16; i++) f[i] = fx(b.get(p + i)); glLoadMatrixf(f, 0); }
  public void glMultMatrixx(int[] m, int o) { float[] f = new float[16]; for (int i = 0; i < 16; i++) f[i] = fx(m[o + i]); glMultMatrixf(f, 0); }
  public void glMultMatrixx(IntBuffer b) { float[] f = new float[16]; int p = b.position(); for (int i = 0; i < 16; i++) f[i] = fx(b.get(p + i)); glMultMatrixf(f, 0); }

  // =====================================================================
  // ESTADOS
  // =====================================================================
  /** Habilita/desabilita: o que o ES 2.0 nao conhece (texture_2d, lighting, light n, alpha test...) fica no adaptador. */
  private void setCap(int cap, boolean on) {
    switch (cap) {
      case GL10.GL_TEXTURE_2D: texture2dEnabled = on; return;
      case GL10.GL_LIGHTING: lightingEnabled = on; return;
      case GL10.GL_ALPHA_TEST: alphaTestEnabled = on; return;
      case GL10.GL_FOG: fogEnabled = on; return;
      // validos no ES 2.0 -> vao para o driver
      case GL10.GL_BLEND: case GL10.GL_CULL_FACE: case GL10.GL_DEPTH_TEST: case GL10.GL_DITHER:
      case GL10.GL_SCISSOR_TEST: case GL10.GL_STENCIL_TEST: case GL10.GL_POLYGON_OFFSET_FILL:
      case GL10.GL_SAMPLE_ALPHA_TO_COVERAGE: case GL10.GL_SAMPLE_COVERAGE:
        if (on) GLES20.glEnable(cap); else GLES20.glDisable(cap);
        return;
      default:
        if (cap >= GL10.GL_LIGHT0 && cap < GL10.GL_LIGHT0 + MAX_LIGHTS) lightEnabled[cap - GL10.GL_LIGHT0] = on;
        // demais (GL_NORMALIZE, GL_COLOR_MATERIAL, GL_LINE_SMOOTH, ...) nao existem no ES 2.0: ignorados
    }
  }
  public void glEnable(int cap) { setCap(cap, true); }
  public void glDisable(int cap) { setCap(cap, false); }
  public void glBlendFunc(int sf, int df) { GLES20.glBlendFunc(sf, df); }
  public void glDepthMask(boolean flag) { GLES20.glDepthMask(flag); }
  public void glDepthFunc(int f) { GLES20.glDepthFunc(f); }
  public void glCullFace(int mode) { GLES20.glCullFace(mode); }
  public void glFrontFace(int mode) { GLES20.glFrontFace(mode); }
  public void glAlphaFunc(int func, float ref) { alphaFunc = func; alphaRef = ref; }
  public void glAlphaFuncx(int func, int ref) { glAlphaFunc(func, fx(ref)); }
  public void glColorMask(boolean r, boolean g, boolean b, boolean a) { GLES20.glColorMask(r, g, b, a); }
  public void glScissor(int x, int y, int w, int h) { GLES20.glScissor(x, y, w, h); }
  public void glStencilFunc(int f, int r, int m) { GLES20.glStencilFunc(f, r, m); }
  public void glStencilMask(int m) { GLES20.glStencilMask(m); }
  public void glStencilOp(int a, int b, int c) { GLES20.glStencilOp(a, b, c); }
  public void glClearStencil(int s) { GLES20.glClearStencil(s); }
  public void glLineWidth(float w) { GLES20.glLineWidth(w); }
  public void glLineWidthx(int w) { GLES20.glLineWidth(fx(w)); }
  public void glPolygonOffset(float f, float u) { GLES20.glPolygonOffset(f, u); }
  public void glPolygonOffsetx(int f, int u) { GLES20.glPolygonOffset(fx(f), fx(u)); }
  public void glSampleCoverage(float v, boolean inv) { GLES20.glSampleCoverage(v, inv); }
  public void glSampleCoveragex(int v, boolean inv) { GLES20.glSampleCoverage(fx(v), inv); }
  public void glDepthRangef(float n, float f) { GLES20.glDepthRangef(n, f); }
  public void glDepthRangex(int n, int f) { GLES20.glDepthRangef(fx(n), fx(f)); }
  public void glClearDepthf(float d) { GLES20.glClearDepthf(d); }
  public void glClearDepthx(int d) { GLES20.glClearDepthf(fx(d)); }
  public void glPointSize(float s) { pointSize = s; }
  public void glPointSizex(int s) { pointSize = fx(s); }
  public void glShadeModel(int mode) { /* so existe sombreamento suave */ }
  public void glHint(int target, int mode) { if (target == GLES20.GL_GENERATE_MIPMAP_HINT) GLES20.glHint(target, mode); }
  public void glLogicOp(int op) { }
  public void glFlush() { GLES20.glFlush(); }
  public void glFinish() { GLES20.glFinish(); }
  public int glGetError() { return GLES20.glGetError(); }
  public String glGetString(int name) { return GLES20.glGetString(name); }
  public void glGetIntegerv(int pname, int[] params, int offset) { GLES20.glGetIntegerv(pname, params, offset); }
  public void glGetIntegerv(int pname, IntBuffer params) { GLES20.glGetIntegerv(pname, params); }
  public void glPixelStorei(int pname, int param) { GLES20.glPixelStorei(pname, param); }

  // =====================================================================
  // COR / NORMAL CORRENTES
  // =====================================================================
  public void glColor4f(float r, float g, float b, float a) { curColor[0] = r; curColor[1] = g; curColor[2] = b; curColor[3] = a; }
  public void glColor4x(int r, int g, int b, int a) { glColor4f(fx(r), fx(g), fx(b), fx(a)); }
  public void glNormal3f(float x, float y, float z) { curNormal[0] = x; curNormal[1] = y; curNormal[2] = z; }
  public void glNormal3x(int x, int y, int z) { glNormal3f(fx(x), fx(y), fx(z)); }

  // =====================================================================
  // LUZ / MATERIAL / FOG
  // =====================================================================
  public void glLightfv(int light, int pname, float[] p, int o) {
    int idx = light - GL10.GL_LIGHT0;
    if (idx < 0 || idx >= MAX_LIGHTS) return;
    switch (pname) {
      case GL10.GL_AMBIENT: System.arraycopy(p, o, lightAmbient[idx], 0, 4); break;
      case GL10.GL_DIFFUSE: System.arraycopy(p, o, lightDiffuse[idx], 0, 4); break;
      case GL10.GL_SPECULAR: System.arraycopy(p, o, lightSpecular[idx], 0, 4); break;
      case GL10.GL_POSITION: { // ES 1: a posicao e multiplicada pela modelview corrente no momento da chamada
        float[] in = {p[o], p[o + 1], p[o + 2], p[o + 3]};
        Matrix.multiplyMV(lightPosition[idx], 0, modelViewMatrix, 0, in, 0);
        break;
      }
    }
  }
  public void glLightfv(int light, int pname, FloatBuffer b) {
    float[] a = new float[4]; int p = b.position(); b.get(a, 0, Math.min(4, b.remaining())); b.position(p); glLightfv(light, pname, a, 0);
  }
  public void glLightf(int light, int pname, float param) { }
  public void glLightx(int light, int pname, int param) { }
  public void glLightxv(int light, int pname, int[] p, int o) { float[] a = new float[4]; for (int i = 0; i < 4; i++) a[i] = fx(p[o + i]); glLightfv(light, pname, a, 0); }
  public void glLightxv(int light, int pname, IntBuffer b) { float[] a = new float[4]; int p = b.position(); for (int i = 0; i < 4; i++) a[i] = fx(b.get(p + i)); glLightfv(light, pname, a, 0); }
  public void glLightModelf(int pname, float param) { }
  public void glLightModelx(int pname, int param) { }
  public void glLightModelfv(int pname, float[] p, int o) { if (pname == GL10.GL_LIGHT_MODEL_AMBIENT) System.arraycopy(p, o, globalAmbient, 0, 4); }
  public void glLightModelfv(int pname, FloatBuffer b) { float[] a = new float[4]; int p = b.position(); b.get(a, 0, Math.min(4, b.remaining())); b.position(p); glLightModelfv(pname, a, 0); }
  public void glLightModelxv(int pname, int[] p, int o) { float[] a = new float[4]; for (int i = 0; i < 4; i++) a[i] = fx(p[o + i]); glLightModelfv(pname, a, 0); }
  public void glLightModelxv(int pname, IntBuffer b) { float[] a = new float[4]; int p = b.position(); for (int i = 0; i < 4; i++) a[i] = fx(b.get(p + i)); glLightModelfv(pname, a, 0); }

  public void glMaterialfv(int face, int pname, float[] p, int o) {
    switch (pname) {
      case GL10.GL_AMBIENT: System.arraycopy(p, o, matAmbient, 0, 4); break;
      case GL10.GL_DIFFUSE: System.arraycopy(p, o, matDiffuse, 0, 4); break;
      case GL10.GL_AMBIENT_AND_DIFFUSE:
        System.arraycopy(p, o, matAmbient, 0, 4); System.arraycopy(p, o, matDiffuse, 0, 4); break;
      case GL10.GL_SPECULAR: System.arraycopy(p, o, matSpecular, 0, 4); break;
      case GL10.GL_EMISSION: System.arraycopy(p, o, matEmission, 0, 4); break;
    }
  }
  public void glMaterialfv(int face, int pname, FloatBuffer b) {
    float[] a = new float[4]; int p = b.position(); b.get(a, 0, Math.min(4, b.remaining())); b.position(p); glMaterialfv(face, pname, a, 0);
  }
  public void glMaterialf(int face, int pname, float param) { if (pname == GL10.GL_SHININESS) matShininess = param; }
  public void glMaterialx(int face, int pname, int param) { glMaterialf(face, pname, fx(param)); }
  public void glMaterialxv(int face, int pname, int[] p, int o) { float[] a = new float[4]; for (int i = 0; i < 4; i++) a[i] = fx(p[o + i]); glMaterialfv(face, pname, a, 0); }
  public void glMaterialxv(int face, int pname, IntBuffer b) { float[] a = new float[4]; int p = b.position(); for (int i = 0; i < 4; i++) a[i] = fx(b.get(p + i)); glMaterialfv(face, pname, a, 0); }

  public void glFogf(int pname, float param) { }
  public void glFogx(int pname, int param) { }
  public void glFogfv(int pname, float[] params, int offset) { }
  public void glFogfv(int pname, FloatBuffer params) { }
  public void glFogxv(int pname, int[] params, int offset) { }
  public void glFogxv(int pname, IntBuffer params) { }

  // =====================================================================
  // CLIENT STATE / PONTEIROS
  // =====================================================================
  public void glEnableClientState(int cap) { setClient(cap, true); }
  public void glDisableClientState(int cap) { setClient(cap, false); }
  private void setClient(int cap, boolean on) {
    if (cap == GL10.GL_VERTEX_ARRAY) vertexEnabled = on;
    else if (cap == GL10.GL_COLOR_ARRAY) colorEnabled = on;
    else if (cap == GL10.GL_NORMAL_ARRAY) normalEnabled = on;
    else if (cap == GL10.GL_TEXTURE_COORD_ARRAY) texEnabled = on;
  }
  private static void setPtr(Ptr p, int size, int type, int stride, Buffer b) { p.size = size; p.type = type; p.stride = stride; p.buf = b; }
  public void glVertexPointer(int size, int type, int stride, Buffer b) { setPtr(vertexPtr, size, type, stride, b); }
  public void glColorPointer(int size, int type, int stride, Buffer b) { setPtr(colorPtr, size, type, stride, b); }
  public void glNormalPointer(int type, int stride, Buffer b) { setPtr(normalPtr, 3, type, stride, b); }
  public void glTexCoordPointer(int size, int type, int stride, Buffer b) { setPtr(texPtr, size, type, stride, b); }
  public void glVertexPointer(int size, int type, int stride, FloatBuffer b) { glVertexPointer(size, type, stride, (Buffer) b); }
  public void glColorPointer(int size, int type, int stride, FloatBuffer b) { glColorPointer(size, type, stride, (Buffer) b); }
  public void glNormalPointer(int type, int stride, FloatBuffer b) { glNormalPointer(type, stride, (Buffer) b); }
  public void glTexCoordPointer(int size, int type, int stride, FloatBuffer b) { glTexCoordPointer(size, type, stride, (Buffer) b); }
  public void glClientActiveTexture(int texture) { }
  public void glMultiTexCoord4f(int target, float s, float t, float r, float q) { }
  public void glMultiTexCoord4x(int target, int s, int t, int r, int q) { }

  // =====================================================================
  // TEXTURAS
  // =====================================================================
  public void glActiveTexture(int unit) { GLES20.glActiveTexture(unit); }
  public void glBindTexture(int target, int texture) { boundTexture = texture; GLES20.glBindTexture(GLES20.GL_TEXTURE_2D, texture); }
  public void glTexParameterf(int target, int pname, float param) { GLES20.glTexParameterf(target, pname, param); }
  public void glTexParameteri(int target, int pname, int param) { GLES20.glTexParameteri(target, pname, param); }
  public void glTexParameterx(int target, int pname, int param) { GLES20.glTexParameteri(target, pname, param); }
  public void glGenTextures(int n, int[] textures, int offset) { GLES20.glGenTextures(n, textures, offset); }
  public void glGenTextures(int n, IntBuffer textures) { GLES20.glGenTextures(n, textures); }
  public void glDeleteTextures(int n, int[] textures, int offset) { GLES20.glDeleteTextures(n, textures, offset); }
  public void glDeleteTextures(int n, IntBuffer textures) { GLES20.glDeleteTextures(n, textures); }
  public void glTexImage2D(int target, int level, int internalformat, int w, int h, int border, int format, int type, Buffer pixels) {
    GLES20.glTexImage2D(target, level, internalformat, w, h, border, format, type, pixels);
  }
  public void glTexSubImage2D(int target, int level, int xo, int yo, int w, int h, int format, int type, Buffer pixels) {
    GLES20.glTexSubImage2D(target, level, xo, yo, w, h, format, type, pixels);
  }
  public void glCopyTexImage2D(int target, int level, int fmt, int x, int y, int w, int h, int border) {
    GLES20.glCopyTexImage2D(target, level, fmt, x, y, w, h, border);
  }
  public void glCopyTexSubImage2D(int target, int level, int xo, int yo, int x, int y, int w, int h) {
    GLES20.glCopyTexSubImage2D(target, level, xo, yo, x, y, w, h);
  }
  public void glCompressedTexImage2D(int target, int level, int fmt, int w, int h, int border, int size, Buffer data) {
    GLES20.glCompressedTexImage2D(target, level, fmt, w, h, border, size, data);
  }
  public void glCompressedTexSubImage2D(int target, int level, int xo, int yo, int w, int h, int fmt, int size, Buffer data) {
    GLES20.glCompressedTexSubImage2D(target, level, xo, yo, w, h, fmt, size, data);
  }
  public void glReadPixels(int x, int y, int w, int h, int format, int type, Buffer pixels) {
    GLES20.glReadPixels(x, y, w, h, format, type, pixels);
  }
  // modulate e o unico modo usado: ja e o que o fragment shader faz
  public void glTexEnvf(int target, int pname, float param) { }
  public void glTexEnvx(int target, int pname, int param) { }
  public void glTexEnvfv(int target, int pname, float[] params, int offset) { }
  public void glTexEnvfv(int target, int pname, FloatBuffer params) { }
  public void glTexEnvxv(int target, int pname, int[] params, int offset) { }
  public void glTexEnvxv(int target, int pname, IntBuffer params) { }

  public int loadTexture(Bitmap bmp) {
    int[] tex = new int[1];
    GLES20.glGenTextures(1, tex, 0);
    GLES20.glBindTexture(GLES20.GL_TEXTURE_2D, tex[0]);
    android.opengl.GLUtils.texImage2D(GLES20.GL_TEXTURE_2D, 0, bmp, 0);
    GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_MIN_FILTER, GLES20.GL_LINEAR);
    GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_MAG_FILTER, GLES20.GL_LINEAR);
    GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_WRAP_S, GLES20.GL_CLAMP_TO_EDGE);
    GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D, GLES20.GL_TEXTURE_WRAP_T, GLES20.GL_CLAMP_TO_EDGE);
    boundTexture = tex[0];
    return tex[0];
  }

  // =====================================================================
  // DESENHO
  // =====================================================================
  public void glDrawArrays(int mode, int first, int count) {
    int[] prev = beginDraw();
    GLES20.glDrawArrays(mode, first, count);
    endDraw(prev);
  }

  public void glDrawElements(int mode, int count, int type, Buffer indices) {
    if (indices == null || count <= 0) return;
    Buffer idx = indices;
    int t = type;
    if (indices instanceof IntBuffer) {
      // ES 2.0 so garante indices de 8/16 bits: converte se couber
      IntBuffer ib = (IntBuffer) indices;
      ShortBuffer sb = ByteBuffer.allocateDirect(count * 2).order(ByteOrder.nativeOrder()).asShortBuffer();
      int p = ib.position();
      for (int i = 0; i < count; i++) {
        int v = ib.get(p + i);
        if (v < 0 || v > 0xFFFF) { Log.w(TAG, "glDrawElements: indice > 65535 ignorado"); return; }
        sb.put((short) v);
      }
      sb.position(0);
      idx = sb;
      t = GL10.GL_UNSIGNED_SHORT;
    }
    int[] prev = beginDraw();
    GLES20.glDrawElements(mode, count, t, idx);
    endDraw(prev);
  }
  public void glDrawElements(int mode, int count, int type, IntBuffer indices) { glDrawElements(mode, count, type, (Buffer) indices); }

  /** Prepara programa + uniforms + atributos. Devolve o programa que estava ativo, para restaurar depois. */
  private int[] beginDraw() {
    if (shaderProgram == -1) setupShader();
    int[] prev = new int[1];
    GLES20.glGetIntegerv(GLES20.GL_CURRENT_PROGRAM, prev, 0);
    GLES20.glUseProgram(shaderProgram);
    uploadUniforms();
    bindAttribs();
    return prev;
  }
  private void endDraw(int[] prev) {
    if (aPos >= 0) GLES20.glDisableVertexAttribArray(aPos);
    if (aColor >= 0) GLES20.glDisableVertexAttribArray(aColor);
    if (aNormal >= 0) GLES20.glDisableVertexAttribArray(aNormal);
    if (aTex >= 0) GLES20.glDisableVertexAttribArray(aTex);
    GLES20.glUseProgram(prev[0]); // devolve o programa ao Graphics2D (ou a quem estava usando)
  }

  private static boolean isNormalizedType(int type) { return type != GL10.GL_FLOAT && type != GL10.GL_FIXED; }

  private void bindAttribs() {
    if (vertexEnabled && vertexPtr.buf != null && aPos >= 0) {
      vertexPtr.buf.position(0);
      GLES20.glEnableVertexAttribArray(aPos);
      GLES20.glVertexAttribPointer(aPos, vertexPtr.size, vertexPtr.type, false, vertexPtr.stride, vertexPtr.buf);
    }
    if (aColor >= 0) {
      if (colorEnabled && colorPtr.buf != null) {
        colorPtr.buf.position(0);
        GLES20.glEnableVertexAttribArray(aColor);
        GLES20.glVertexAttribPointer(aColor, colorPtr.size, colorPtr.type, isNormalizedType(colorPtr.type), colorPtr.stride, colorPtr.buf);
      } else {
        GLES20.glVertexAttrib4f(aColor, 1f, 1f, 1f, 1f); // cor vem so do uniform uColor
      }
    }
    if (aNormal >= 0) {
      if (normalEnabled && normalPtr.buf != null) {
        normalPtr.buf.position(0);
        GLES20.glEnableVertexAttribArray(aNormal);
        GLES20.glVertexAttribPointer(aNormal, 3, normalPtr.type, isNormalizedType(normalPtr.type), normalPtr.stride, normalPtr.buf);
      } else {
        GLES20.glVertexAttrib3f(aNormal, curNormal[0], curNormal[1], curNormal[2]);
      }
    }
    if (aTex >= 0) {
      if (texEnabled && texPtr.buf != null) {
        texPtr.buf.position(0);
        GLES20.glEnableVertexAttribArray(aTex);
        GLES20.glVertexAttribPointer(aTex, texPtr.size, texPtr.type, false, texPtr.stride, texPtr.buf);
      } else {
        GLES20.glVertexAttrib2f(aTex, 0f, 0f);
      }
    }
  }

  private void uploadUniforms() {
    Matrix.multiplyMM(mvpMatrix, 0, projectionMatrix, 0, modelViewMatrix, 0);
    GLES20.glUniformMatrix4fv(uMVP, 1, false, mvpMatrix, 0);
    GLES20.glUniformMatrix4fv(uMV, 1, false, modelViewMatrix, 0);

    // matriz normal = transposta da inversa da 3x3 da modelview
    if (Matrix.invertM(normalMatrix4, 0, modelViewMatrix, 0)) {
      normalMat3[0] = normalMatrix4[0]; normalMat3[1] = normalMatrix4[4]; normalMat3[2] = normalMatrix4[8];
      normalMat3[3] = normalMatrix4[1]; normalMat3[4] = normalMatrix4[5]; normalMat3[5] = normalMatrix4[9];
      normalMat3[6] = normalMatrix4[2]; normalMat3[7] = normalMatrix4[6]; normalMat3[8] = normalMatrix4[10];
    } else {
      Arrays.fill(normalMat3, 0f); normalMat3[0] = normalMat3[4] = normalMat3[8] = 1f;
    }
    GLES20.glUniformMatrix3fv(uNormalMat, 1, false, normalMat3, 0);

    GLES20.glUniform4f(uColor, curColor[0], curColor[1], curColor[2], curColor[3]);
    GLES20.glUniform1i(uTexture, 0);
    GLES20.glUniform1f(uUseTex, (texture2dEnabled && texEnabled && texPtr.buf != null) ? 1f : 0f);
    GLES20.glUniform1f(uPointSize, pointSize);
    GLES20.glUniform1f(uAlphaOn, alphaTestEnabled ? 1f : 0f);
    GLES20.glUniform1f(uAlphaFunc, alphaFunc);
    GLES20.glUniform1f(uAlphaRef, alphaRef);

    boolean lit = lightingEnabled;
    GLES20.glUniform1f(uLighting, lit ? 1f : 0f);
    if (lit) {
      GLES20.glUniform4fv(uGlobalAmbient, 1, globalAmbient, 0);
      GLES20.glUniform4fv(uMatAmb, 1, matAmbient, 0);
      GLES20.glUniform4fv(uMatDiff, 1, matDiffuse, 0);
      GLES20.glUniform4fv(uMatEmis, 1, matEmission, 0);
      for (int i = 0; i < MAX_LIGHTS; i++) {
        GLES20.glUniform1f(uLightOn[i], lightEnabled[i] ? 1f : 0f);
        if (!lightEnabled[i]) continue;
        GLES20.glUniform4fv(uLightAmb[i], 1, lightAmbient[i], 0);
        GLES20.glUniform4fv(uLightDiff[i], 1, lightDiffuse[i], 0);
        GLES20.glUniform4fv(uLightPos[i], 1, lightPosition[i], 0);
      }
    }
  }

  private void setupShader() {
    String vShader =
        "uniform mat4 uMVP;\n" +
        "uniform mat4 uMV;\n" +
        "uniform mat3 uNormalMat;\n" +
        "uniform vec4 uColor;\n" +
        "uniform float uLighting;\n" +
        "uniform float uPointSize;\n" +
        "uniform vec4 uGlobalAmbient;\n" +
        "uniform vec4 uMatAmb;\n" +
        "uniform vec4 uMatDiff;\n" +
        "uniform vec4 uMatEmis;\n" +
        "uniform float uLightOn[8];\n" +
        "uniform vec4 uLightAmb[8];\n" +
        "uniform vec4 uLightDiff[8];\n" +
        "uniform vec4 uLightPos[8];\n" +
        "attribute vec4 aPos;\n" +
        "attribute vec4 aColor;\n" +
        "attribute vec3 aNormal;\n" +
        "attribute vec2 aTex;\n" +
        "varying vec4 vColor;\n" +
        "varying vec2 vTex;\n" +
        "void main(){\n" +
        "  gl_Position = uMVP * aPos;\n" +
        "  gl_PointSize = uPointSize;\n" +
        "  vTex = aTex;\n" +
        "  if (uLighting > 0.5) {\n" +
        "    vec3 n = normalize(uNormalMat * aNormal);\n" +
        "    vec3 eye = (uMV * aPos).xyz;\n" +
        "    vec3 lit = uMatEmis.rgb + uGlobalAmbient.rgb * uMatAmb.rgb;\n" +
        "    for (int i = 0; i < 8; i++) {\n" +
        "      if (uLightOn[i] > 0.5) {\n" +
        "        vec3 L = (uLightPos[i].w < 0.5) ? normalize(uLightPos[i].xyz) : normalize(uLightPos[i].xyz - eye);\n" +
        "        float d = max(dot(n, L), 0.0);\n" +
        "        lit += uLightAmb[i].rgb * uMatAmb.rgb + uLightDiff[i].rgb * uMatDiff.rgb * d;\n" +
        "      }\n" +
        "    }\n" +
        "    vColor = vec4(clamp(lit, 0.0, 1.0), uMatDiff.a);\n" +
        "  } else {\n" +
        "    vColor = aColor * uColor;\n" +
        "  }\n" +
        "}\n";
    String fShader =
        "precision mediump float;\n" +
        "varying vec4 vColor;\n" +
        "varying vec2 vTex;\n" +
        "uniform sampler2D uTexture;\n" +
        "uniform float uUseTex;\n" +
        "uniform float uAlphaOn;\n" +
        "uniform float uAlphaFunc;\n" +
        "uniform float uAlphaRef;\n" +
        "void main(){\n" +
        "  vec4 c = vColor;\n" +
        "  if (uUseTex > 0.5) c *= texture2D(uTexture, vTex);\n" +
        "  if (uAlphaOn > 0.5) {\n" +
        "    bool pass = true;\n" +
        "    if (uAlphaFunc < 512.5) pass = false;\n" +                                   // GL_NEVER
        "    else if (uAlphaFunc < 513.5) pass = c.a < uAlphaRef;\n" +                    // GL_LESS
        "    else if (uAlphaFunc < 514.5) pass = abs(c.a - uAlphaRef) < 0.0001;\n" +      // GL_EQUAL
        "    else if (uAlphaFunc < 515.5) pass = c.a <= uAlphaRef;\n" +                   // GL_LEQUAL
        "    else if (uAlphaFunc < 516.5) pass = c.a > uAlphaRef;\n" +                    // GL_GREATER
        "    else if (uAlphaFunc < 517.5) pass = abs(c.a - uAlphaRef) >= 0.0001;\n" +     // GL_NOTEQUAL
        "    else if (uAlphaFunc < 518.5) pass = c.a >= uAlphaRef;\n" +                   // GL_GEQUAL
        "    if (!pass) discard;\n" +
        "  }\n" +
        "  gl_FragColor = c;\n" +
        "}\n";

    int vertex = loadShader(GLES20.GL_VERTEX_SHADER, vShader);
    int fragment = loadShader(GLES20.GL_FRAGMENT_SHADER, fShader);
    shaderProgram = GLES20.glCreateProgram();
    GLES20.glAttachShader(shaderProgram, vertex);
    GLES20.glAttachShader(shaderProgram, fragment);
    GLES20.glLinkProgram(shaderProgram);
    int[] st = new int[1];
    GLES20.glGetProgramiv(shaderProgram, GLES20.GL_LINK_STATUS, st, 0);
    if (st[0] == 0) Log.e(TAG, "link: " + GLES20.glGetProgramInfoLog(shaderProgram));
    GLES20.glDeleteShader(vertex);
    GLES20.glDeleteShader(fragment);

    aPos = GLES20.glGetAttribLocation(shaderProgram, "aPos");
    aColor = GLES20.glGetAttribLocation(shaderProgram, "aColor");
    aNormal = GLES20.glGetAttribLocation(shaderProgram, "aNormal");
    aTex = GLES20.glGetAttribLocation(shaderProgram, "aTex");
    uMVP = GLES20.glGetUniformLocation(shaderProgram, "uMVP");
    uMV = GLES20.glGetUniformLocation(shaderProgram, "uMV");
    uNormalMat = GLES20.glGetUniformLocation(shaderProgram, "uNormalMat");
    uColor = GLES20.glGetUniformLocation(shaderProgram, "uColor");
    uTexture = GLES20.glGetUniformLocation(shaderProgram, "uTexture");
    uUseTex = GLES20.glGetUniformLocation(shaderProgram, "uUseTex");
    uLighting = GLES20.glGetUniformLocation(shaderProgram, "uLighting");
    uGlobalAmbient = GLES20.glGetUniformLocation(shaderProgram, "uGlobalAmbient");
    uMatAmb = GLES20.glGetUniformLocation(shaderProgram, "uMatAmb");
    uMatDiff = GLES20.glGetUniformLocation(shaderProgram, "uMatDiff");
    uMatEmis = GLES20.glGetUniformLocation(shaderProgram, "uMatEmis");
    uAlphaOn = GLES20.glGetUniformLocation(shaderProgram, "uAlphaOn");
    uAlphaFunc = GLES20.glGetUniformLocation(shaderProgram, "uAlphaFunc");
    uAlphaRef = GLES20.glGetUniformLocation(shaderProgram, "uAlphaRef");
    uPointSize = GLES20.glGetUniformLocation(shaderProgram, "uPointSize");
    for (int i = 0; i < MAX_LIGHTS; i++) {
      uLightOn[i] = GLES20.glGetUniformLocation(shaderProgram, "uLightOn[" + i + "]");
      uLightAmb[i] = GLES20.glGetUniformLocation(shaderProgram, "uLightAmb[" + i + "]");
      uLightDiff[i] = GLES20.glGetUniformLocation(shaderProgram, "uLightDiff[" + i + "]");
      uLightPos[i] = GLES20.glGetUniformLocation(shaderProgram, "uLightPos[" + i + "]");
    }
  }

  private int loadShader(int type, String code) {
    int shader = GLES20.glCreateShader(type);
    GLES20.glShaderSource(shader, code);
    GLES20.glCompileShader(shader);
    int[] st = new int[1];
    GLES20.glGetShaderiv(shader, GLES20.GL_COMPILE_STATUS, st, 0);
    if (st[0] == 0) Log.e(TAG, "shader: " + GLES20.glGetShaderInfoLog(shader));
    return shader;
  }

  // =====================================================================
  // GRAFICOS 2D AUXILIARES (mantidos da versao anterior)
  // =====================================================================
  private FloatBuffer makeFloatBuffer(float[] arr) {
    ByteBuffer bb = ByteBuffer.allocateDirect(arr.length * 4);
    bb.order(ByteOrder.nativeOrder());
    FloatBuffer fb = bb.asFloatBuffer();
    fb.put(arr);
    fb.position(0);
    return fb;
  }
  public void drawRect(float x, float y, float w, float h, float r, float g, float b, float a) {
    float[] verts = {x, y, 0, x + w, y, 0, x, y + h, 0, x + w, y + h, 0};
    float[] colors = {r, g, b, a, r, g, b, a, r, g, b, a, r, g, b, a};
    glVertexPointer(3, GL10.GL_FLOAT, 0, makeFloatBuffer(verts));
    glColorPointer(4, GL10.GL_FLOAT, 0, makeFloatBuffer(colors));
    glEnableClientState(GL10.GL_VERTEX_ARRAY);
    glEnableClientState(GL10.GL_COLOR_ARRAY);
    boolean t = texture2dEnabled; texture2dEnabled = false;
    glDrawArrays(GLES20.GL_TRIANGLE_STRIP, 0, 4);
    texture2dEnabled = t;
  }
  public void drawLine(float x1, float y1, float x2, float y2, float r, float g, float b, float a) {
    float[] verts = {x1, y1, 0, x2, y2, 0};
    float[] colors = {r, g, b, a, r, g, b, a};
    glVertexPointer(3, GL10.GL_FLOAT, 0, makeFloatBuffer(verts));
    glColorPointer(4, GL10.GL_FLOAT, 0, makeFloatBuffer(colors));
    glEnableClientState(GL10.GL_VERTEX_ARRAY);
    glEnableClientState(GL10.GL_COLOR_ARRAY);
    boolean t = texture2dEnabled; texture2dEnabled = false;
    glDrawArrays(GLES20.GL_LINES, 0, 2);
    texture2dEnabled = t;
  }
  public void drawImage(Bitmap bmp, float x, float y) {
    int tex = loadTexture(bmp);
    float w = bmp.getWidth(), h = bmp.getHeight();
    float[] verts = {x, y, 0, x + w, y, 0, x, y + h, 0, x + w, y + h, 0};
    float[] texs = {0, 0, 1, 0, 0, 1, 1, 1};
    glVertexPointer(3, GL10.GL_FLOAT, 0, makeFloatBuffer(verts));
    glTexCoordPointer(2, GL10.GL_FLOAT, 0, makeFloatBuffer(texs));
    glEnableClientState(GL10.GL_VERTEX_ARRAY);
    glEnableClientState(GL10.GL_TEXTURE_COORD_ARRAY);
    glDisableClientState(GL10.GL_COLOR_ARRAY);
    boolean t = texture2dEnabled; texture2dEnabled = true;
    glDrawArrays(GLES20.GL_TRIANGLE_STRIP, 0, 4);
    texture2dEnabled = t;
    GLES20.glDeleteTextures(1, new int[]{tex}, 0);
  }
  public void drawString(String text, float x, float y, float r, float g, float b, float a) {
    Paint paint = new Paint();
    paint.setARGB((int) (a * 255), (int) (r * 255), (int) (g * 255), (int) (b * 255));
    paint.setTextSize(32);
    Bitmap bmp = Bitmap.createBitmap(256, 64, Bitmap.Config.ARGB_8888);
    Canvas canvas = new Canvas(bmp);
    canvas.drawText(text, 0, 32, paint);
    drawImage(bmp, x, y);
    bmp.recycle();
  }

  // =====================================================================
  // CLEAR / VIEWPORT
  // =====================================================================
  public void glClear(int mask) { GLES20.glClear(mask); }
  public void glClearColor(float r, float g, float b, float a) { GLES20.glClearColor(r, g, b, a); }
  public void glClearColorx(int r, int g, int b, int a) { GLES20.glClearColor(fx(r), fx(g), fx(b), fx(a)); }
  public void glViewport(int x, int y, int w, int h) { GLES20.glViewport(x, y, w, h); }
}
