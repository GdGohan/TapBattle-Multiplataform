package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;
import android.opengl.GLES20;
import android.opengl.GLUtils;
import android.util.Log;
import java.nio.IntBuffer;
import javax.microedition.khronos.opengles.GL10;
// GL11ExtensionPack REMOVIDO: FBOs sao parte do core no ES 2.0.
// Nenhum cast ou extensao OES necessario.

public class offscreen {
    private static final String TAG = "offscreen";
    private int height;
    private int width;
    private final float[] __coord = new float[12];
    private final int[] __vertex = new int[12];
    private Bitmap _base = null;
    private final IntBuffer _frameBuffer = null; // nao utilizado, mantido por compatibilidade
    private boolean bFOB = true;
    private final int[] colorbuffers   = new int[1]; // mantido para Dispose() nao quebrar
    private final int[] depthbuffers   = new int[1]; // idem
    private final int[] framebuffers   = new int[1];
    private final int[] framebuffersOld = new int[1];
    private final int[] tex = new int[1];
    private final int texHeight = 512;
    private int texWidth = 1024;
    // Ligado quando o contexto EGL foi recriado: FBO/textura antigos nao
    // existem mais e precisam ser recriados no proximo bind().
    private boolean bNeedReinit = false;

    public offscreen() {
        this.framebuffers[0] = 0;
        this.colorbuffers[0] = 0;
        this.depthbuffers[0] = 0;
        this.tex[0] = 0;
        this.width  = 0;
        this.height = 0;
    }

    // checkIfContextSupportsExtension REMOVIDO: FBOs sao core no ES 2.0 e
    // estao sempre disponiveis. A verificacao de extensao era necessaria
    // apenas no ES 1.0 onde FBOs vinham via GL_OES_framebuffer_object.

    public boolean Init(GL10 gl10, int i, int i2) {
        boolean z;
        if (i <= 512) {
            this.texWidth = 512;
        }
        Dispose(gl10);

        // Verificacao de suporte removida: GL_OES_framebuffer_object nao existe
        // no ES 2.0 pois FBOs fazem parte da especificacao principal.

        if (!CreateBitmap(gl10, this.texWidth, 512)) {
            return false;
        }

        // FBO e core so no ES 2.0 (no ES 1.x seria a extensao OES, nao usada): sem ES 2.0 -> sem offscreen,
        // igual ao caminho "extensao nao suportada" do original.
        if (!AndroidGLRender.isDeviceSupportGLES2()) {
            Dispose(gl10);
            this.bFOB = false;
            return false;
        }

        try {
            this.width  = i;
            this.height = i2;

            // ES 2.0: API core de FBO - sem sufixo OES, sem GL11ExtensionPack.
            GLES20.glGenFramebuffers(1, this.framebuffers, 0);
            // glGenRenderbuffersOES REMOVIDO: os renderbuffers eram gerados mas
            // nunca configurados nem anexados ao FBO no codigo original.
            // O FBO funciona apenas com o color attachment de textura abaixo.
            GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, this.framebuffers[0]);
            GLES20.glFramebufferTexture2D(
                GLES20.GL_FRAMEBUFFER,
                GLES20.GL_COLOR_ATTACHMENT0,
                GLES20.GL_TEXTURE_2D,
                this.tex[0], 0);

            if (GLES20.glCheckFramebufferStatus(GLES20.GL_FRAMEBUFFER)
                    != GLES20.GL_FRAMEBUFFER_COMPLETE) {
                Dispose(gl10);
                this.bFOB = false;
                z = false;
            } else {
                z = true;
            }
        } catch (Exception e) {
            Log.e(TAG, "109:" + e);
            this.bFOB = false;
            z = false;
        }

        // Restaura o framebuffer padrao independente de sucesso ou falha.
        GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, 0);
        return z;
    }

    // -- Assinatura estendida para absorver os blocos de viewport/ortho -----
    // que em ES 1.0 ficavam em TCBManajer.Draw() apos cada bind/bindClear.
    //
    // TCBManajer precisa de mudanca minima:
    //   osb.bind(this.gl)          -> osb.bind(this.gl, var1)
    //   + remocao das 5 linhas de gl.glMatrixMode/glViewport/glLoadIdentity/
    //     glOrthof/glMatrixMode que vinham depois.
    //
    // Nota sobre a matriz ortografica: no ES 2.0 a ortho e um uniform
    // persistente em Graphics2D (u_mvpMatrix). Os dois blocos originais
    // chamavam glOrthof com os MESMOS argumentos (iScreenScalWidth/Height),
    // ou seja, a projecao logica nao muda entre FBO e tela principal.
    // So o glViewport precisa ser atualizado para apontar para o alvo correto.

    // Chamado (na thread GL) quando o contexto EGL foi destruido e recriado.
    // Zera os nomes SEM glDelete - pertenciam ao contexto morto - e agenda
    // a recriacao. Em ES 2.0, dar bind num nome de FBO "velho" cria um FBO
    // novo VAZIO (sem color attachment): incompleto, todo desenho da cena
    // seria descartado e a tela ficaria preta.
    public void invalidateGL() {
        this.framebuffers[0] = 0;
        this.colorbuffers[0] = 0;
        this.depthbuffers[0] = 0;
        this.tex[0] = 0;
        this.bFOB = true;         // permite tentar de novo no contexto novo
        this.bNeedReinit = true;
    }

    public void bind(GL10 gl10, GlobalWork gw) {
        if (this.bNeedReinit) {
            this.bNeedReinit = false;
            if (this.width > 0 && this.height > 0) {
                // Recria textura + FBO com as mesmas dimensoes originais.
                Init(gl10, this.width, this.height);
            }
        }
        if (this.bFOB) {
            GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, this.framebuffers[0]);
            // Viewport para as dimensoes do FBO (equivale a glViewport com iFrameScalWidth/Height)
            GLES20.glViewport(0, 0, this.width, this.height);
            // glMatrixMode / glLoadIdentity / glOrthof REMOVIDOS:
            // a matriz ortografica ja esta correta no uniform u_mvpMatrix de
            // Graphics2D e usa as dimensoes logicas (iScreenScalWidth/Height)
            // que nao variam entre FBO e framebuffer principal.
        }
    }

    public void bindClear(GL10 gl10, GlobalWork gw) {
        if (this.bFOB) {
            GLES20.glBindFramebuffer(GLES20.GL_FRAMEBUFFER, 0);
            // Restaura viewport para as dimensoes fisicas da tela
            GLES20.glViewport(0, 0, gw.iScreenBaseWidth, gw.iScreenBaseHeight);
        }
    }

    // draw() usa exclusivamente Graphics2D - sem mudancas.
    public void draw(GL10 gl10, int i, int i2, int i3, int i4) {
        float f  = this.width  / (float) this.texWidth;
        float f2 = this.height / 512.0f;
        this.__coord[0] = 0.0f;
        this.__coord[1] = 0.0f;
        this.__coord[2] = 0.0f;
        this.__coord[3] = 0.0f + f2;
        this.__coord[4] = 0.0f + f;
        this.__coord[5] = f2   + 0.0f;
        this.__coord[8] = f    + 0.0f;
        this.__coord[9] = 0.0f;
        this.__vertex[0] = i;
        this.__vertex[1] = i2;
        this.__vertex[2] = i;
        this.__vertex[3] = i2 + i4;
        this.__vertex[4] = i  + i3;
        this.__vertex[5] = i2 + i4;
        this.__vertex[8] = i  + i3;
        this.__vertex[9] = i2;
        Graphics2D.getInstance().drawMode(gl10, 3);
        Graphics2D.getInstance().drawTexture(gl10, this.tex[0], this.__vertex, this.__coord);
        Graphics2D.getInstance().clearMatrix(gl10);
        Graphics2D.getInstance().drawMode(gl10, 0);
    }

    private boolean CreateBitmap(GL10 gl10, int i, int i2) {
        try {
            if (this._base != null) {
                this._base.recycle();
            }
            this._base = Bitmap.createBitmap(i, i2, Bitmap.Config.ARGB_8888);
            GL10 g = AndroidGLTexture.glFor(gl10);
            if (g == null) return false;

            // glEnable(GL_TEXTURE_2D) REMOVIDO: nao existe em ES 2.0.
            g.glGenTextures(1, this.tex, 0);
            // Graphics2D.bindTexture() no ES 2.0 so armazena o iBindID - o bind
            // real na GPU acontece dentro de Graphics2D.flash(). Para que
            // texImage2D funcione aqui precisamos de um bind explicito.
            g.glBindTexture(GL10.GL_TEXTURE_2D, this.tex[0]);
            GLUtils.texImage2D(GL10.GL_TEXTURE_2D, 0, this._base, 0);
            g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_MIN_FILTER, GL10.GL_LINEAR);
            g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_MAG_FILTER, GL10.GL_LINEAR);
            // glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE) REMOVIDO:
            // nao existe em ES 2.0; comportamento equivalente esta no fragment shader.
            g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_WRAP_S, GL10.GL_CLAMP_TO_EDGE);
            g.glTexParameterf(GL10.GL_TEXTURE_2D, GL10.GL_TEXTURE_WRAP_T, GL10.GL_CLAMP_TO_EDGE);
            return true;
        } catch (Exception e) {
            Log.e(TAG, "233:" + e);
            return false;
        }
    }

    public void Dispose(GL10 gl10) {
        if (this.bFOB) {
            // GL11ExtensionPack REMOVIDO: todas as operacoes de FBO/renderbuffer
            // sao agora chamadas diretamente via GLES20.
            try {
                if (this.framebuffers[0] != 0) {
                    GLES20.glDeleteFramebuffers(1, this.framebuffers, 0);
                    this.framebuffers[0] = 0;
                }
            } catch (Exception e) {
            }
            try {
                // colorbuffers[0] sera sempre 0 em ES 2.0 pois glGenRenderbuffers
                // nao e mais chamado em Init(). O bloco permanece por seguranca.
                if (this.colorbuffers[0] != 0) {
                    GLES20.glDeleteRenderbuffers(1, this.colorbuffers, 0);
                    this.colorbuffers[0] = 0;
                }
            } catch (Exception e2) {
            }
            try {
                if (this.depthbuffers[0] != 0) {
                    GLES20.glDeleteRenderbuffers(1, this.depthbuffers, 0);
                    this.depthbuffers[0] = 0;
                }
            } catch (Exception e3) {
            }
        }
        try {
            if (this.tex[0] != 0) {
                GL10 g = AndroidGLTexture.glFor(gl10);
                if (g != null) g.glDeleteTextures(1, this.tex, 0);
            }
        } catch (Exception e4) {
        }
        this.tex[0] = 0;
        if (this._base != null) {
            this._base.recycle();
            this._base = null;
        }
    }
}
