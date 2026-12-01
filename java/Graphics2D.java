package com.gdgohan.tapbattle.apk;

import android.opengl.GLES20;
import android.opengl.Matrix;
import java.lang.reflect.Array;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.FloatBuffer;
import java.nio.ShortBuffer;
import javax.microedition.khronos.opengles.GL10;

// Migracao ES 1.0 -> ES 2.0.
// API publica 100% identica ao original: TCBManajer nao precisa de nenhuma
// alteracao. O parametro GL10 gl e mantido em todas as assinaturas mas
// ignorado internamente - toda GPU e acessada via GLES20.* estatico.
public final class Graphics2D {

    // -- Constantes publicas (inalteradas) ----------------------------------
    public static final int DRAW_FLIP_H = 1;
    public static final int DRAW_FLIP_V = 2;
    public static final int DRAW_MODE_NORMAL = 0;
    public static final int DRAW_MODE_ADD = 1;
    public static final int DRAW_MODE_SUB = 2;
    public static final int DRAW_MODE_NORMAL_ADD = 3;

    // -- Singleton ----------------------------------------------------------
    private static Graphics2D Instance = null;

    // -- Constantes de primitivo --------------------------------------------
    private static final int PRIMITIVE_TYPE_RECT = 0;
    private static final int PRIMITIVE_TYPE_FILLRECT = 1;
    private static final int PRIMITIVE_TYPE_TRIANGLE = 2;
    private static final int PRIMITIVE_TYPE_TEXURE = 3;

    // -- Constantes de capacidade do batch ----------------------------------
    private static final int BUFFER_PLAN_MAX = 1;
    private static final int BUFFER_SIZE_MAX = 127;

    private static final float PI = 0.017453292f;

    // -- Estado de inicializacao --------------------------------------------
    private boolean _Init = false;

    // -- Buffers Java de batch (inalterados em relacao ao ES 1.0) ----------
    private short[][] _vertex = null;
    private ShortBuffer[] _vertexBuffer = null;
    private float[][] _coord = null;
    private FloatBuffer[] _coordBuffer = null;
    private float[][] _color = null;
    private FloatBuffer[] _colorBuffer = null;
    private byte[] _vertexindex = null;
    private ByteBuffer _indexBuffer = null;
    private float[] _vertexWork = null;

    // -- Contadores de batch ------------------------------------------------
    private int iVertexCount = 0;
    private int iCoordCount = 0;
    private int iColorCount = 0;
    private int iIndexCount = 0;
    private int iIndexPos = 0;

    // -- Estado de render ---------------------------------------------------
    private int iPrimitiveType = -1;
    private int iDrawMode = -1;
    // ultimo glBlendFunc aplicado por drawMode (para restaurar depois de desenhar video com alpha)
    private int blendSrc = GLES20.GL_SRC_ALPHA, blendDst = GLES20.GL_ONE_MINUS_SRC_ALPHA;
    private int iBindID = -1;
    public int iFlashCount = 0;

    // -- Cor local (drawFillRect / drawRect) --------------------------------
    private int iRed = 0, iGreen = 0, iBlue = 0, iAlpha = 0;

    // -- Cor GL global (tint de textura, espelha u_glColor no shader) -------
    private int iGlRed = 0, iGlGreen = 0, iGlBlue = 0, iGlAlpha = 0;

    // -- Viewport -----------------------------------------------------------
    private int[] _viewport = new int[4];

    // -- Rastreamento de matriz (deteccao de mudanca, igual ao ES 1.0) ------
    private int[] _scal = new int[3];
    private int[] _translate = new int[3];
    private int _pushMatrix = 0;

    // ======================================================================
    // NOVO (ES 2.0): shaders, handles GL e pilha de matrizes Java
    // ======================================================================

    // -- Shaders GLSL ------------------------------------------------------
    //
    // Um unico programa cobre os dois modos de desenho:
    //   u_useTexture == 1.0  ->  amostra a textura e multiplica por u_glColor
    //                           (equivale a GL_MODULATE + glColor4f do ES 1.0)
    //   u_useTexture == 0.0  ->  usa a cor por vertice de a_color
    //                           (equivale ao glColorPointer do ES 1.0)
    private static final String VERTEX_SHADER = "attribute vec2 a_position;\n" +
            "attribute vec2 a_texCoord;\n" +
            "attribute vec4 a_color;\n" +
            "uniform mat4 u_mvpMatrix;\n" +
            "varying vec2 v_texCoord;\n" +
            "varying vec4 v_color;\n" +
            "void main() {\n" +
            "    gl_Position = u_mvpMatrix * vec4(a_position, 0.0, 1.0);\n" +
            "    v_texCoord  = a_texCoord;\n" +
            "    v_color     = a_color;\n" +
            "}\n";

    private static final String FRAGMENT_SHADER = "precision mediump float;\n" +
            "uniform sampler2D u_texture;\n" +
            "uniform vec4      u_glColor;\n" +
            "uniform float     u_useTexture;\n" +
            "varying vec2 v_texCoord;\n" +
            "varying vec4 v_color;\n" +
            "void main() {\n" +
            "    if (u_useTexture > 0.5) {\n" +
            "        gl_FragColor = texture2D(u_texture, v_texCoord) * u_glColor;\n" +
            "    } else {\n" +
            "        gl_FragColor = v_color;\n" +
            "    }\n" +
            "}\n";

    // -- Handles GL --------------------------------------------------------
    private int _program = 0;
    private int _aPosition = -1;
    private int _aTexCoord = -1;
    private int _aColor = -1;
    private int _uMvpMatrix = -1;
    private int _uTexture = -1;
    private int _uGlColor = -1;
    private int _uUseTexture = -1;

    // -- Matrizes -----------------------------------------------------------
    // Substitui glMatrixMode/glOrthof/glPushMatrix/glPopMatrix/
    //           glTranslatef/glScalef do ES 1.0.
    private final float[] _orthoMatrix = new float[16]; // projecao ortografica
    private final float[] _currentModelMatrix = new float[16]; // modelview corrente
    private final float[] _mvpMatrix = new float[16]; // produto orthoxmodel

    // Pilha de modelo (simula glPushMatrix / glPopMatrix)
    private static final int MATRIX_STACK_DEPTH = 16;
    private final float[][] _matrixStack = new float[MATRIX_STACK_DEPTH][16];
    private int _matrixStackPtr = 0;

    // ======================================================================

    public static Graphics2D getInstance() {
        if (Instance == null) {
            Instance = new Graphics2D();
        }
        Instance.Init();
        return Instance;
    }

    private void Graphics2D() {
        dispose();
        Init();
    }

    // ======================================================================
    // MODO PIPELINE FIXO (ES 1.x, sem shaders): usa so a interface GL10, como o Graphics2D original.
    // O modo com shaders (ES 2.0) continua exatamente como era.
    // ======================================================================
    private boolean _fixed = false;
    private float _fOrthoL, _fOrthoR, _fOrthoB, _fOrthoT;

    public void setFixedFunction(boolean fixed) { this._fixed = fixed; }
    public boolean isFixedFunction() { return this._fixed; }

    /** Projecao ortografica centrada (a mesma do modo shader) no GL10. */
    private void applyFixedOrtho(GL10 gl) {
        gl.glMatrixMode(GL10.GL_PROJECTION);
        gl.glLoadIdentity();
        gl.glOrthof(_fOrthoL, _fOrthoR, _fOrthoB, _fOrthoT, -100f, 100f);
        gl.glMatrixMode(GL10.GL_MODELVIEW);
        gl.glLoadIdentity();
    }

    /** Equivalente do InitGL() para contexto ES 1.x. Chamar a cada (re)criacao de contexto / mudanca de tela. */
    public void InitFixed(GlobalWork gw, GL10 gl) {
        Init();
        this._fixed = true;
        iGlRed = iGlGreen = iGlBlue = iGlAlpha = 255;
        this.iDrawMode = -1;
        this.iBindID = -1;
        this.iPrimitiveType = -1;
        this.iVertexCount = 0;
        this.iCoordCount = 0;
        this.iColorCount = 0;
        this.iIndexCount = 0;
        this.iIndexPos = 0;
        this._pushMatrix = 0;
        this._scal[0] = this._scal[1] = this._scal[2] = 100;
        this._translate[0] = this._translate[1] = this._translate[2] = 0;
        if (gw != null && gw.iScreenScalWidth > 0) {
            _fOrthoL = -(gw.iScreenScalWidth / 2f);
            _fOrthoR = gw.iScreenScalWidth / 2f;
            _fOrthoB = -(gw.iScreenScalHeight / 2f);
            _fOrthoT = gw.iScreenScalHeight / 2f;
        }
        if (gl != null) {
            applyFixedOrtho(gl);
            gl.glColor4f(1f, 1f, 1f, 1f);
            gl.glEnable(GL10.GL_BLEND);
            gl.glBlendFunc(GL10.GL_SRC_ALPHA, GL10.GL_ONE_MINUS_SRC_ALPHA);
        }
    }

    // flush do batch no pipeline fixo - mesma sequencia do original (ES 1.0).
    private void flashFixed(GL10 gl) {
        this._vertexBuffer[0].put(this._vertex[0]);
        this._vertexBuffer[0].position(0);
        this._indexBuffer.put(this._vertexindex);
        this._indexBuffer.position(0);
        gl.glEnableClientState(GL10.GL_VERTEX_ARRAY);
        gl.glVertexPointer(2, GL10.GL_SHORT, 0, this._vertexBuffer[0]);
        switch (this.iPrimitiveType) {
            case PRIMITIVE_TYPE_FILLRECT:
                this._colorBuffer[0].put(this._color[0]);
                this._colorBuffer[0].position(0);
                gl.glDisable(GL10.GL_TEXTURE_2D);
                gl.glDisableClientState(GL10.GL_TEXTURE_COORD_ARRAY);
                gl.glEnableClientState(GL10.GL_COLOR_ARRAY);
                gl.glColorPointer(4, GL10.GL_FLOAT, 0, this._colorBuffer[0]);
                gl.glDrawElements(GL10.GL_TRIANGLES, this.iIndexCount, GL10.GL_UNSIGNED_BYTE, this._indexBuffer);
                break;
            case PRIMITIVE_TYPE_TEXURE:
                this._coordBuffer[0].put(this._coord[0]);
                this._coordBuffer[0].position(0);
                gl.glEnable(GL10.GL_TEXTURE_2D);
                gl.glDisableClientState(GL10.GL_COLOR_ARRAY);
                gl.glEnableClientState(GL10.GL_TEXTURE_COORD_ARRAY);
                gl.glBindTexture(GL10.GL_TEXTURE_2D, this.iBindID);
                gl.glTexCoordPointer(2, GL10.GL_FLOAT, 0, this._coordBuffer[0]);
                gl.glDrawElements(GL10.GL_TRIANGLES, this.iIndexCount, GL10.GL_UNSIGNED_BYTE, this._indexBuffer);
                break;
        }
    }

    public void dispose() {
        if (_program != 0) {
            GLES20.glDeleteProgram(_program);
            _program = 0;
        }
        if (this._vertexBuffer != null) {
            for (int i = 0; i < BUFFER_PLAN_MAX; i++) {
                this._vertexBuffer[i] = null;
                this._coordBuffer[i] = null;
                this._colorBuffer[i] = null;
            }
        }
        this._vertex = null;
        this._vertexBuffer = null;
        this._coord = null;
        this._coordBuffer = null;
        this._color = null;
        this._colorBuffer = null;
        this._vertexWork = null;
        this._scal = null;
        this._translate = null;
        this._viewport = null;
        Instance = null;
        this._Init = false;
    }

    // Inicializa apenas buffers Java. Pode ser chamado antes do contexto GL.
    public void Init() {
        if (!this._Init) {
            this.iBindID = -1;
            this.iRed = 0;
            this.iGreen = 0;
            this.iBlue = 0;
            this.iAlpha = 0;
            this.iGlRed = 0;
            this.iGlGreen = 0;
            this.iGlBlue = 0;
            this.iGlAlpha = 0;
            this.iIndexCount = 0;
            this.iIndexPos = 0;

            this._vertexindex = new byte[190];
            this._indexBuffer = ByteBuffer.allocateDirect(190);

            this._vertex = (short[][]) Array.newInstance(Short.TYPE, BUFFER_PLAN_MAX, BUFFER_SIZE_MAX);
            this._vertexBuffer = new ShortBuffer[BUFFER_PLAN_MAX];
            this._coord = (float[][]) Array.newInstance(Float.TYPE, BUFFER_PLAN_MAX, BUFFER_SIZE_MAX);
            this._coordBuffer = new FloatBuffer[BUFFER_PLAN_MAX];
            this._color = (float[][]) Array.newInstance(Float.TYPE, BUFFER_PLAN_MAX, 254);
            this._colorBuffer = new FloatBuffer[BUFFER_PLAN_MAX];

            this._vertexWork = new float[8];
            this.iVertexCount = 0;
            this.iCoordCount = 0;
            this.iColorCount = 0;
            this.iPrimitiveType = -1;
            this.iDrawMode = -1;
            this._scal = new int[3];
            this._translate = new int[3];
            this._pushMatrix = 0;
            this._viewport = new int[4];

            for (int i = 0; i < BUFFER_PLAN_MAX; i++) {
                if (this._vertexBuffer[i] == null) {
                    ByteBuffer bb = ByteBuffer.allocateDirect(this._vertex[i].length * 2);
                    bb.order(ByteOrder.nativeOrder());
                    this._vertexBuffer[i] = bb.asShortBuffer();
                    this._vertexBuffer[i].position(0);
                }
                if (this._coordBuffer[i] == null) {
                    ByteBuffer bb2 = ByteBuffer.allocateDirect(this._coord[i].length * 4);
                    bb2.order(ByteOrder.nativeOrder());
                    this._coordBuffer[i] = bb2.asFloatBuffer();
                    this._coordBuffer[i].position(0);
                }
                if (this._colorBuffer[i] == null) {
                    ByteBuffer bb3 = ByteBuffer.allocateDirect(this._color[i].length * 4);
                    bb3.order(ByteOrder.nativeOrder());
                    this._colorBuffer[i] = bb3.asFloatBuffer();
                    this._colorBuffer[i].position(0);
                }
            }

            this._scal[0] = 100;
            this._scal[1] = 100;
            this._scal[2] = 100;
            this._translate[0] = 0;
            this._translate[1] = 0;
            this._translate[2] = 0;
            this._viewport[0] = 0;
            this._viewport[1] = 0;
            this._viewport[2] = 0;
            this._viewport[3] = 0;

            Matrix.setIdentityM(_currentModelMatrix, 0);
            Matrix.setIdentityM(_orthoMatrix, 0);
            Matrix.setIdentityM(_mvpMatrix, 0);

            this._Init = true;
        }
    }

    // ----------------------------------------------------------------------
    // NOVO: inicializacao GL - chamado por AndroidGLRender.InitScreen()
    //       e onSurfaceCreated() apos o contexto ES 2.0 estar ativo.
    // ----------------------------------------------------------------------
    public void InitGL(GlobalWork gw) {
        if (_program != 0) {
            GLES20.glDeleteProgram(_program);
            _program = 0;
        }

        int vs = compileShader(GLES20.GL_VERTEX_SHADER, VERTEX_SHADER);
        int fs = compileShader(GLES20.GL_FRAGMENT_SHADER, FRAGMENT_SHADER);

        int[] stat = new int[1];
        GLES20.glGetShaderiv(vs, GLES20.GL_COMPILE_STATUS, stat, 0);
        GLES20.glGetShaderiv(fs, GLES20.GL_COMPILE_STATUS, stat, 0);

        _program = GLES20.glCreateProgram();
        GLES20.glAttachShader(_program, vs);
        GLES20.glAttachShader(_program, fs);
        GLES20.glLinkProgram(_program);

        GLES20.glGetProgramiv(_program, GLES20.GL_LINK_STATUS, stat, 0);
        GLES20.glDeleteShader(vs);
        GLES20.glDeleteShader(fs);
        GLES20.glUseProgram(_program);

        _aPosition = GLES20.glGetAttribLocation(_program, "a_position");
        _aTexCoord = GLES20.glGetAttribLocation(_program, "a_texCoord");
        _aColor = GLES20.glGetAttribLocation(_program, "a_color");
        _uMvpMatrix = GLES20.glGetUniformLocation(_program, "u_mvpMatrix");
        _uTexture = GLES20.glGetUniformLocation(_program, "u_texture");
        _uGlColor = GLES20.glGetUniformLocation(_program, "u_glColor");
        _uUseTexture = GLES20.glGetUniformLocation(_program, "u_useTexture");

        // Valores iniciais dos uniforms
        GLES20.glUniform1i(_uTexture, 0); // GL_TEXTURE0
        GLES20.glUniform4f(_uGlColor, 1f, 1f, 1f, 1f); // branco opaco
        GLES20.glUniform1f(_uUseTexture, 1.0f); // modo textura
        iGlRed = iGlGreen = iGlBlue = iGlAlpha = 255;

        // BUGFIX: reseta os caches de estado. Apos a recriacao do contexto
        // EGL (ou do programa), o estado real da GPU voltou ao default;
        // manter valores antigos aqui faria drawMode()/bindTexture() pular
        // chamadas GL achando que "ja esta configurado".
        this.iDrawMode = -1;
        this.iBindID = -1;
        this.iPrimitiveType = -1;
        this.iVertexCount = 0;
        this.iCoordCount = 0;
        this.iColorCount = 0;
        this.iIndexCount = 0;
        this.iIndexPos = 0;

        // Reseta pilha de matrizes
        _matrixStackPtr = 0;
        _pushMatrix = 0;
        Matrix.setIdentityM(_currentModelMatrix, 0);

        // Matriz ortografica (substitui glOrthof do ES 1.0)
        // Usa as dimensoes escaladas de tela calculadas por AndroidGLRender.
        if (gw != null && gw.iScreenScalWidth > 0) {
            float l = -(gw.iScreenScalWidth / 2f);
            float r = gw.iScreenScalWidth / 2f;
            float b = -(gw.iScreenScalHeight / 2f);
            float t = gw.iScreenScalHeight / 2f;
            Matrix.orthoM(_orthoMatrix, 0, l, r, b, t, -100f, 100f);
        } else {
            // Fallback ate InitScreen definir as dimensoes reais
            Matrix.setIdentityM(_orthoMatrix, 0);
        }
        uploadMVP();
    }

    // -- Helpers privados ---------------------------------------------------

    private int compileShader(int type, String source) {
        int shader = GLES20.glCreateShader(type);
        GLES20.glShaderSource(shader, source);
        GLES20.glCompileShader(shader);
        return shader;
    }

    // Simula glPushMatrix: salva _currentModelMatrix na pilha.
    private void matrixPush() {
        System.arraycopy(_currentModelMatrix, 0, _matrixStack[_matrixStackPtr++], 0, 16);
    }

    // Simula glPopMatrix: restaura _currentModelMatrix do topo da pilha.
    private void matrixPop() {
        System.arraycopy(_matrixStack[--_matrixStackPtr], 0, _currentModelMatrix, 0, 16);
    }

    // Recalcula u_mvpMatrix = ortho x model e sobe para o shader.
    // Em Graphics2D.uploadMVP():
    private void uploadMVP() {
        Matrix.multiplyMM(_mvpMatrix, 0, _orthoMatrix, 0, _currentModelMatrix, 0);
        GLES20.glUniformMatrix4fv(_uMvpMatrix, 1, false, _mvpMatrix, 0);
        // Diagonal da MVP: m[0]=escala X, m[5]=escala Y, m[12]=translacao X, m[13]=translacao Y
    }

    // ======================================================================
    // API publica - assinaturas 100% identicas ao original ES 1.0
    // ======================================================================

    public void viewport(GL10 gl, int x, int y, int width, int height) {
        if (this._viewport[0] != x || this._viewport[1] != y
                || this._viewport[2] != width || this._viewport[3] != height) {
            flash(gl);
            this._viewport[0] = x;
            this._viewport[1] = y;
            this._viewport[2] = width;
            this._viewport[3] = height;
            if (_fixed) { // ES 1.x: viewport + reaplica a projecao (o original zerava a matriz de projecao aqui)
                gl.glViewport(x, y, width, height);
                applyFixedOrtho(gl);
                return;
            }
            GLES20.glViewport(x, y, width, height);
            // ES 1.0 tinha glMatrixMode(PROJECTION) + glLoadIdentity() aqui.
            // Em ES 2.0 a ortho e um uniform; recalcule via InitGL() se
            // o viewport mudar de area de desenho (ex: split-screen).
        }
    }

    public void clear(GL10 gl) {
        if (_fixed) {
            gl.glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            gl.glClear(GL10.GL_COLOR_BUFFER_BIT | GL10.GL_DEPTH_BUFFER_BIT);
        } else {
            GLES20.glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            GLES20.glClear(GLES20.GL_COLOR_BUFFER_BIT | GLES20.GL_DEPTH_BUFFER_BIT);
        }
        this.iBindID = -1;
        this.iPrimitiveType = -1;
        this.iIndexCount = 0;
        this.iIndexPos = 0;
        this.iVertexCount = 0;
        this.iCoordCount = 0;
        this.iColorCount = 0;
    }

    // Reafirma o programa de Graphics2D como o programa GL ativo. Chame depois
// de qualquer codigo externo (ex.: VideoTexture) que tenha trocado o
// programa ativo via glUseProgram - sem isso, o proximo flash() do
// Graphics2D enviaria os atributos pro programa ERRADO.
    // Depois de qualquer desenho externo que mexa em programa/textura/atributos (ex.: modelos 3D pelo
    // adaptador GL20): descarta os caches de estado e reafirma o programa, senao o proximo flash() pularia
    // chamadas GL achando que o estado ainda e o dele.
    public void invalidateGLState() {
        this.iDrawMode = -1;
        this.iBindID = -1;
        this.iPrimitiveType = -1;
        rebind();
    }

    public void rebind() {
        if (_program != 0) {
            GLES20.glUseProgram(_program);
        }
    }

    // Substitui glPopMatrix (x _pushMatrix) + reset de escala/translacao.
    public void clearMatrix(GL10 gl) {
        if (this._pushMatrix > 0) {
            flash(gl);
        }
        for (int i = 0; i < this._pushMatrix; i++) {
            if (_fixed) gl.glPopMatrix(); else matrixPop();
        }
        this._pushMatrix = 0;
        this._scal[0] = 100;
        this._scal[1] = 100;
        this._scal[2] = 100;
        this._translate[0] = 0;
        this._translate[1] = 0;
        this._translate[2] = 0;
    }

    // Substitui glPushMatrix + glTranslatef + glScalef.
    public void setMatrix(GL10 gl, int sx, int sy, int sz, int x, int y, int z) {
        if (this._scal[0] != sx || this._scal[1] != sy || this._scal[2] != sz
                || this._translate[0] != x || this._translate[1] != y || this._translate[2] != z) {
            flash(gl);
            this._translate[0] = x;
            this._translate[1] = y;
            this._translate[2] = z;
            this._scal[0] = sx;
            this._scal[1] = sy;
            this._scal[2] = sz;
            if (_fixed) {
                gl.glPushMatrix();
                gl.glTranslatef(x, y, z);
                gl.glScalef(sx / 100f, sy / 100f, sz / 100f);
            } else {
                matrixPush();
                // Post-multiplica (igual a sequencia glTranslate -> glScale do ES 1.0)
                Matrix.translateM(_currentModelMatrix, 0, x, y, z);
                Matrix.scaleM(_currentModelMatrix, 0, sx / 100f, sy / 100f, sz / 100f);
            }
            this._pushMatrix++;
        }
    }

    // Substitui glPushMatrix + glScalef.
    public void scal(GL10 gl, int sx, int sy, int sz) {
        if (this._scal[0] != sx || this._scal[1] != sy || this._scal[2] != sz) {
            flash(gl);
            this._scal[0] = sx;
            this._scal[1] = sy;
            this._scal[2] = sz;
            if (_fixed) {
                gl.glPushMatrix();
                gl.glScalef(sx / 100f, sy / 100f, sz / 100f);
            } else {
                matrixPush();
                Matrix.scaleM(_currentModelMatrix, 0, sx / 100f, sy / 100f, sz / 100f);
            }
            this._pushMatrix++;
        }
    }

    // Substitui glPushMatrix + glTranslatef.
    public void translate(GL10 gl, int x, int y, int z) {
        if (this._translate[0] != x || this._translate[1] != y || this._translate[2] != z) {
            flash(gl);
            this._translate[0] = x;
            this._translate[1] = y;
            this._translate[2] = z;
            if (_fixed) {
                gl.glPushMatrix();
                gl.glTranslatef(x, y, z);
            } else {
                matrixPush();
                Matrix.translateM(_currentModelMatrix, 0, x, y, z);
            }
            this._pushMatrix++;
        }
    }

    // Substitui glEnable(TEXTURE) + glEnableClientState(TEXCOORD) + glBindTexture.
    public void bindTexture(GL10 gl, int id) {
        if (this.iPrimitiveType != PRIMITIVE_TYPE_TEXURE) {
            flash(gl);
            this.iBindID = id;
            return;
        }
        if (this.iBindID != id) {
            flash(gl);
            this.iBindID = id;
        }
    }

    // -- flush do batch -----------------------------------------------------
    // Substitui glVertexPointer + glColorPointer/glTexCoordPointer +
    //           glDrawElements do ES 1.0.
    public void flash(GL10 gl) {
        if (this.iVertexCount <= 0) {
            this.iVertexCount = 0;
            return;
        }
        // Diagnostico - remove depois
        this.iFlashCount++;

        if (_fixed) { // ES 1.x: pipeline fixo via GL10
            flashFixed(gl);
            this.iIndexCount = 0;
            this.iIndexPos = 0;
            this.iVertexCount = 0;
            this.iCoordCount = 0;
            this.iColorCount = 0;
            return;
        }

        // Sobe a MVP corrente para o shader antes de qualquer drawcall.
        // O modelo pode ter sido alterado por setMatrix/scal/translate desde
        // o ultimo flash; uploadMVP() recalcula ortho x currentModel.
        uploadMVP();

        // Posicoes (GL_SHORT, 2 componentes - mesmo tipo do original ES 1.0)
        this._vertexBuffer[0].put(this._vertex[0]);
        this._vertexBuffer[0].position(0);
        GLES20.glEnableVertexAttribArray(_aPosition);
        GLES20.glVertexAttribPointer(_aPosition, 2, GLES20.GL_SHORT, false, 0,
                this._vertexBuffer[0]);

        // Indices
        this._indexBuffer.put(this._vertexindex);
        this._indexBuffer.position(0);

        switch (this.iPrimitiveType) {
            case PRIMITIVE_TYPE_FILLRECT: // 1 - cor por vertice (drawFillRect/drawRect)
                this._colorBuffer[0].put(this._color[0]);
                this._colorBuffer[0].position(0);
                GLES20.glEnableVertexAttribArray(_aColor);
                GLES20.glVertexAttribPointer(_aColor, 4, GLES20.GL_FLOAT, false, 0,
                        this._colorBuffer[0]);
                GLES20.glDisableVertexAttribArray(_aTexCoord);
                GLES20.glUniform1f(_uUseTexture, 0.0f);
                // Em Graphics2D.flash(), logo antes de cada glDrawElements - no case TEXTURE e no
                // case FILLRECT:
                GLES20.glDrawElements(GLES20.GL_TRIANGLES, this.iIndexCount,
                        GLES20.GL_UNSIGNED_BYTE, this._indexBuffer);
                break;

            case PRIMITIVE_TYPE_TEXURE: // 3 - textura multiplicada por u_glColor (tint)
                this._coordBuffer[0].put(this._coord[0]);
                this._coordBuffer[0].position(0);
                GLES20.glEnableVertexAttribArray(_aTexCoord);
                GLES20.glVertexAttribPointer(_aTexCoord, 2, GLES20.GL_FLOAT, false, 0,
                        this._coordBuffer[0]);
                GLES20.glDisableVertexAttribArray(_aColor);
                GLES20.glUniform1f(_uUseTexture, 1.0f);
                GLES20.glActiveTexture(GLES20.GL_TEXTURE0);
                GLES20.glBindTexture(GLES20.GL_TEXTURE_2D, this.iBindID);
                // video com alpha real: o preto do video e preto de verdade, nao "transparente".
                // Modo aditivo (flag 512 do mpt) ou SUB herdado faziam o preto sumir.
                boolean alphaVideo = VideoTexture.isAlphaTexture(this.iBindID);
                if (alphaVideo) {
                    VideoTexture.noteQuad(this.iDrawMode, this.iGlAlpha);
                    GLES20.glBlendFunc(GLES20.GL_SRC_ALPHA, GLES20.GL_ONE_MINUS_SRC_ALPHA);
                }
                // Em Graphics2D.flash(), logo antes de cada glDrawElements - no case TEXTURE e no
                // case FILLRECT:
                GLES20.glDrawElements(GLES20.GL_TRIANGLES, this.iIndexCount,
                        GLES20.GL_UNSIGNED_BYTE, this._indexBuffer);
                if (alphaVideo) GLES20.glBlendFunc(blendSrc, blendDst);
                break;

                // PRIMITIVE_TYPE_RECT (0) e PRIMITIVE_TYPE_TRIANGLE (2) nao tem
                // drawcall, reproduzindo o comportamento original do ES 1.0.
        }

        this.iIndexCount = 0;
        this.iIndexPos = 0;
        this.iVertexCount = 0;
        this.iCoordCount = 0;
        this.iColorCount = 0;
    }

    // -- drawTexture (overload simples: sem flip/rotacao/escala) -----------

    public void drawTexture(GL10 gl, int id, int x, int y,
            int width, int height, float ux, float uy, float uw, float uh) {
        if (this.iPrimitiveType != PRIMITIVE_TYPE_TEXURE) {
            flash(gl);
            // ES 1.0: glEnable(TEXTURE)+glDisableClientState(COLOR)+
            //         glEnableClientState(TEXCOORD)+glBindTexture
            // ES 2.0: tudo tratado em flash() via u_useTexture e attrib arrays.
            this.iBindID = id;
        }
        if (this.iBindID != id) {
            flash(gl);
            this.iBindID = id;
        } else if (this.iVertexCount > 115) {
            flash(gl);
        }
        this.iPrimitiveType = PRIMITIVE_TYPE_TEXURE;

        // Indices (2 triangulos = 6 indices)
        byte[] vi = this._vertexindex;
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 1);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 3);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        this.iIndexPos += 4;

        // Vertices (top-left, bottom-left, bottom-right, top-right)
        // Y negado: sistema de coordenadas de tela (Y+v) vs OpenGL (Y+^)
        short[] v = this._vertex[0];
        v[this.iVertexCount++] = (short) x;
        v[this.iVertexCount++] = (short) (-y);
        v[this.iVertexCount++] = (short) x;
        v[this.iVertexCount++] = (short) (-(y + height));
        v[this.iVertexCount++] = (short) (x + width);
        v[this.iVertexCount++] = (short) (-(y + height));
        v[this.iVertexCount++] = (short) (x + width);
        v[this.iVertexCount++] = (short) (-y);

        // UVs
        float[] c = this._coord[0];
        c[this.iCoordCount++] = ux;
        c[this.iCoordCount++] = uy;
        c[this.iCoordCount++] = ux;
        c[this.iCoordCount++] = uy + uh;
        c[this.iCoordCount++] = ux + uw;
        c[this.iCoordCount++] = uy + uh;
        c[this.iCoordCount++] = ux + uw;
        c[this.iCoordCount++] = uy;
    }

    // -- drawTexture (overload completo: flip + rotacao + escala) ----------

    public void drawTexture(GL10 gl, int textureId, int drawX, int drawY,
            int srcX, int srcY, int srcWidth, int srcHeight,
            float u, float v, float uSize, float vSize,
            int drawFlags, int rotate, float scaleX, float scaleY) {

        if (srcWidth == 0 || srcHeight == 0) return;

        if (this.iPrimitiveType != PRIMITIVE_TYPE_TEXURE) {
            flash(gl);
            this.iBindID = textureId;
        }
        if (this.iBindID != textureId) {
            flash(gl);
            this.iBindID = textureId;
        } else if (this.iVertexCount > 115) {
            flash(gl);
        }
        this.iPrimitiveType = PRIMITIVE_TYPE_TEXURE;

        // Calcula os 4 cantos do quad considerando flip
        if ((drawFlags & DRAW_FLIP_H) != 0 && (drawFlags & DRAW_FLIP_V) != 0) {
            this._vertexWork[0] = srcX + (srcWidth * scaleX);
            this._vertexWork[1] = srcY + (srcHeight * scaleY);
            this._vertexWork[2] = srcX + (srcWidth * scaleX);
            this._vertexWork[3] = srcY;
            this._vertexWork[4] = srcX;
            this._vertexWork[5] = srcY;
            this._vertexWork[6] = srcX;
            this._vertexWork[7] = srcY + (srcHeight * scaleY);
        } else if ((drawFlags & DRAW_FLIP_H) != 0) {
            this._vertexWork[0] = srcX + (srcWidth * scaleX);
            this._vertexWork[1] = srcY;
            this._vertexWork[2] = srcX + (srcWidth * scaleX);
            this._vertexWork[3] = srcY + (srcHeight * scaleY);
            this._vertexWork[4] = srcX;
            this._vertexWork[5] = srcY + (srcHeight * scaleY);
            this._vertexWork[6] = srcX;
            this._vertexWork[7] = srcY;
        } else if ((drawFlags & DRAW_FLIP_V) != 0) {
            this._vertexWork[0] = srcX;
            this._vertexWork[1] = srcY + (srcHeight * scaleY);
            this._vertexWork[2] = srcX;
            this._vertexWork[3] = srcY;
            this._vertexWork[4] = srcX + (srcWidth * scaleX);
            this._vertexWork[5] = srcY;
            this._vertexWork[6] = srcX + (srcWidth * scaleX);
            this._vertexWork[7] = srcY + (srcHeight * scaleY);
        } else {
            this._vertexWork[0] = srcX;
            this._vertexWork[1] = srcY;
            this._vertexWork[2] = srcX;
            this._vertexWork[3] = srcY + (srcHeight * scaleY);
            this._vertexWork[4] = srcX + (srcWidth * scaleX);
            this._vertexWork[5] = srcY + (srcHeight * scaleY);
            this._vertexWork[6] = srcX + (srcWidth * scaleX);
            this._vertexWork[7] = srcY;
        }

        // Rotacao
        if (rotate != 0) {
            int rotatedAngle = (drawFlags & DRAW_FLIP_H) != 0
                    ? 360 - (rotate % 360)
                    : rotate % 360;
            float rad = rotatedAngle * PI;
            float sin = (float) Math.sin(rad);
            float cos = (float) Math.cos(rad);
            for (int idx = 0; idx < 4; idx++) {
                float px = this._vertexWork[idx << 1];
                float py = this._vertexWork[(idx << 1) + 1];
                if ((drawFlags & DRAW_FLIP_H) != 0) px -= srcWidth * scaleX;
                if ((drawFlags & DRAW_FLIP_V) != 0) py -= srcHeight * scaleY;
                this._vertexWork[idx << 1] = (px * cos) - (py * sin);
                this._vertexWork[(idx << 1) + 1] = (py * cos) + (px * sin);
                if ((drawFlags & DRAW_FLIP_H) != 0) this._vertexWork[idx << 1] += srcWidth * scaleX;
                if ((drawFlags & DRAW_FLIP_V) != 0)
                    this._vertexWork[(idx << 1) + 1] += srcHeight * scaleY;
            }
        }

        // Indices
        byte[] idxBuf = this._vertexindex;
        idxBuf[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        idxBuf[this.iIndexCount++] = (byte) (this.iIndexPos + 1);
        idxBuf[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        idxBuf[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        idxBuf[this.iIndexCount++] = (byte) (this.iIndexPos + 3);
        idxBuf[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        this.iIndexPos += 4;

        // Vertices
        short[] vert = this._vertex[0];
        vert[this.iVertexCount++] = (short) (drawX + this._vertexWork[0]);
        vert[this.iVertexCount++] = (short) (-(drawY + this._vertexWork[1]));
        vert[this.iVertexCount++] = (short) (drawX + this._vertexWork[2]);
        vert[this.iVertexCount++] = (short) (-(drawY + this._vertexWork[3]));
        vert[this.iVertexCount++] = (short) (drawX + this._vertexWork[4]);
        vert[this.iVertexCount++] = (short) (-(drawY + this._vertexWork[5]));
        vert[this.iVertexCount++] = (short) (drawX + this._vertexWork[6]);
        vert[this.iVertexCount++] = (short) (-(drawY + this._vertexWork[7]));

        // UVs
        float[] uvBuf = this._coord[0];
        uvBuf[this.iCoordCount++] = u;
        uvBuf[this.iCoordCount++] = v;
        uvBuf[this.iCoordCount++] = u;
        uvBuf[this.iCoordCount++] = v + vSize;
        uvBuf[this.iCoordCount++] = u + uSize;
        uvBuf[this.iCoordCount++] = v + vSize;
        uvBuf[this.iCoordCount++] = u + uSize;
        uvBuf[this.iCoordCount++] = v;
    }

    // -- drawTexture (overload com arrays externos de vertice/UV) ----------
    // Nota: usa indices 0-5 e 8-9 do array (skip de 6-7 intencional, igual ao original).

    public void drawTexture(GL10 gl, int id, int[] iArr, float[] fArr) {
        if (this.iPrimitiveType != PRIMITIVE_TYPE_TEXURE) {
            flash(gl);
            this.iBindID = id;
        }
        if (this.iBindID != id) {
            flash(gl);
            this.iBindID = id;
        } else if (this.iVertexCount > 115) {
            flash(gl);
        }
        this.iPrimitiveType = PRIMITIVE_TYPE_TEXURE;

        // Indices
        byte[] vi = this._vertexindex;
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 1);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 3);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        this.iIndexPos += 4;

        // Vertices (indices 0-5 e 8-9, skip de 6-7 igual ao original)
        short[] sArr = this._vertex[0];
        sArr[this.iVertexCount++] = (short) iArr[0];
        sArr[this.iVertexCount++] = (short) iArr[1];
        sArr[this.iVertexCount++] = (short) iArr[2];
        sArr[this.iVertexCount++] = (short) iArr[3];
        sArr[this.iVertexCount++] = (short) iArr[4];
        sArr[this.iVertexCount++] = (short) iArr[5];
        sArr[this.iVertexCount++] = (short) iArr[8];
        sArr[this.iVertexCount++] = (short) iArr[9];

        // UVs (mesmos indices)
        float[] cArr = this._coord[0];
        cArr[this.iCoordCount++] = fArr[0];
        cArr[this.iCoordCount++] = fArr[1];
        cArr[this.iCoordCount++] = fArr[2];
        cArr[this.iCoordCount++] = fArr[3];
        cArr[this.iCoordCount++] = fArr[4];
        cArr[this.iCoordCount++] = fArr[5];
        cArr[this.iCoordCount++] = fArr[8];
        cArr[this.iCoordCount++] = fArr[9];
    }

    // -- drawFillRect -------------------------------------------------------

    public void drawFillRect(GL10 gl, int x, int y, int width, int height) {
        if (this.iPrimitiveType != PRIMITIVE_TYPE_FILLRECT) {
            flash(gl);
            // ES 1.0: glDisableClientState(TEXCOORD)+glDisable(TEXTURE)+
            //         glEnableClientState(COLOR). Em ES 2.0 tratado em flash()
            // via u_useTexture + enable/disable de attrib arrays.
            this.iBindID = -1;
        } else if (this.iVertexCount > 109) {
            flash(gl);
        }
        this.iPrimitiveType = PRIMITIVE_TYPE_FILLRECT;

        // Indices
        byte[] vi = this._vertexindex;
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 1);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 3);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        this.iIndexPos += 4;

        // Vertices
        short[] v = this._vertex[0];
        v[this.iVertexCount++] = (short) x;
        v[this.iVertexCount++] = (short) (-y);
        v[this.iVertexCount++] = (short) x;
        v[this.iVertexCount++] = (short) (-(y + height));
        v[this.iVertexCount++] = (short) (x + width);
        v[this.iVertexCount++] = (short) (-(y + height));
        v[this.iVertexCount++] = (short) (x + width);
        v[this.iVertexCount++] = (short) (-y);

        // Cor RGBA por vertice (4 vertices x 4 floats)
        float r = this.iRed / 255.0f;
        float g = this.iGreen / 255.0f;
        float b = this.iBlue / 255.0f;
        float a = this.iAlpha / 255.0f;
        float[] col = this._color[0];
        for (int i = 0; i < 4; i++) {
            col[this.iColorCount++] = r;
            col[this.iColorCount++] = g;
            col[this.iColorCount++] = b;
            col[this.iColorCount++] = a;
        }
    }

    // -- drawRect -----------------------------------------------------------
    // Comportamento preservado do ES 1.0: constroi batch mas flash() nao
    // tem case para PRIMITIVE_TYPE_RECT (0), portanto nunca emite drawcall.

    public void drawRect(GL10 gl, int x, int y, int width, int height) {
        if (this.iPrimitiveType != PRIMITIVE_TYPE_RECT) {
            flash(gl);
            this.iBindID = -1;
        } else if (this.iVertexCount > 109) {
            flash(gl);
        }
        this.iPrimitiveType = PRIMITIVE_TYPE_RECT;

        // Indices
        byte[] vi = this._vertexindex;
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 1);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 0);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 3);
        vi[this.iIndexCount++] = (byte) (this.iIndexPos + 2);
        this.iIndexPos += 4;

        // Vertices
        short[] v = this._vertex[0];
        v[this.iVertexCount++] = (short) x;
        v[this.iVertexCount++] = (short) (-y);
        v[this.iVertexCount++] = (short) x;
        v[this.iVertexCount++] = (short) (-(y + height));
        v[this.iVertexCount++] = (short) (x + width);
        v[this.iVertexCount++] = (short) (-(y + height));
        v[this.iVertexCount++] = (short) (x + width);
        v[this.iVertexCount++] = (short) (-y);

        // Cor por vertice
        float r = this.iRed / 255.0f;
        float g = this.iGreen / 255.0f;
        float b = this.iBlue / 255.0f;
        float a = this.iAlpha / 255.0f;
        float[] col = this._color[0];
        for (int i = 0; i < 4; i++) {
            col[this.iColorCount++] = r;
            col[this.iColorCount++] = g;
            col[this.iColorCount++] = b;
            col[this.iColorCount++] = a;
        }
    }

    // -- drawMode -----------------------------------------------------------
    // Substitui glBlendFunc do ES 1.0. Constantes sao identicas (770, 771, 1).

    private void blendFunc(GL10 gl, int src, int dst) {
        if (_fixed) gl.glBlendFunc(src, dst); else GLES20.glBlendFunc(src, dst);
    }

    public void drawMode(GL10 gl, int mode) {
        if (this.iDrawMode != mode) {
            flash(gl);
            // Branch interno preservado do original (ambos os bracos fazem
            // o mesmo; mantido para nao alterar comportamento observavel).
            if (this.iDrawMode == DRAW_MODE_SUB) {
                this.iDrawMode = mode;
            } else {
                this.iDrawMode = mode;
            }
            switch (mode) {
                case DRAW_MODE_NORMAL: // 0: alfa padrao
                    blendSrc = GLES20.GL_SRC_ALPHA; blendDst = GLES20.GL_ONE_MINUS_SRC_ALPHA;
                    blendFunc(gl, blendSrc, blendDst);
                    break;
                case DRAW_MODE_ADD: // 1: aditivo
                    blendSrc = GLES20.GL_SRC_ALPHA; blendDst = GLES20.GL_ONE;
                    blendFunc(gl, blendSrc, blendDst);
                    break;
                case DRAW_MODE_NORMAL_ADD: // 3: pre-multiplied alpha
                    blendSrc = GLES20.GL_ONE; blendDst = GLES20.GL_ONE_MINUS_SRC_ALPHA;
                    blendFunc(gl, blendSrc, blendDst);
                    break;
                    // DRAW_MODE_SUB (2): sem glBlendFunc, igual ao ES 1.0 original.
            }
        }
    }

    // Substitui glColor4f do ES 1.0. O valor e gravado no uniform u_glColor,
    // que o fragment shader aplica como multiplicador sobre a textura amostrada.
    // Isso reproduz exatamente o GL_MODULATE que estava em AndroidGLTexture.
    public void setColorGl(GL10 gl, int r, int g, int b, int a) {
        if (this.iGlRed != r || this.iGlGreen != g || this.iGlBlue != b || this.iGlAlpha != a) {
            flash(gl);
            if (_fixed) {
                gl.glColor4f(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
            } else {
                GLES20.glUniform4f(_uGlColor,
                        r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
            }
            this.iGlRed = r;
            this.iGlGreen = g;
            this.iGlBlue = b;
            this.iGlAlpha = a;
        }
    }

    // Cor local usada por drawFillRect/drawRect (inalterado).
    public void setColor(GL10 gl, int r, int g, int b, int a) {
        this.iRed = r;
        this.iGreen = g;
        this.iBlue = b;
        this.iAlpha = a;
    }
}
