package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.app.KeyguardManager;
import android.opengl.GLES20;
import android.opengl.GLSurfaceView;
import android.os.Build;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;
import javax.microedition.khronos.opengles.GL20;
import android.content.Context;
import java.util.Iterator;

public class AndroidGLRender implements GLSurfaceView.Renderer {
    private KeyguardManager _KeyguardManager;
    private GlobalWork gw = null;
    private Object tm = new TCBManajer(); // forcado publico: TCBMan_2 (variante privada) desativada
    private boolean bInit = false;
    public static boolean bDebugPause = false;
    public static boolean bStory = false;
    // Marcado em onSurfaceCreated: a GLSurfaceView so chama esse callback
    // quando um NOVO contexto EGL foi criado (na 1a vez e sempre que o
    // contexto anterior foi destruido - ai todas as texturas/FBOs morreram).
    private boolean bContextCreated = false;

    // Adaptador GL10 -> GLES 2.0. Uma instancia por contexto EGL (o programa de shader e os ids de GL vivem no
    // contexto): criada em onSurfaceCreated. Se o aparelho nao tem ES 2.0 fica null e o GL10 "cru" e usado.
    private GL20 gl20 = null;

    /** GL a entregar ao jogo: o adaptador GL20 quando ha ES 2.0, senao o proprio GL10 do GLSurfaceView. */
    private GL10 activeGL(GL10 raw) {
        return (this.gl20 != null) ? this.gl20 : raw;
    }
    
    public static boolean isDeviceSupportGLES2() {
        //return false;
        android.app.ActivityManager am = (android.app.ActivityManager) Utility.activ.getSystemService(Context.ACTIVITY_SERVICE);
        if (am == null) return false;
        android.content.pm.ConfigurationInfo info = am.getDeviceConfigurationInfo();
        return info.reqGlEsVersion >= 0x20000;
    }

    public void InitScreen(GL10 gl10, int width, int height) {

        this.gw.iScreenBaseWidth = width;
        this.gw.iScreenBaseHeight = height;
        this.gw.fScreenScale = 320.0f / height;
        this.gw.iScreenScalWidth = (int) (width * this.gw.fScreenScale);
        this.gw.iScreenScalHeight = 320;
        this.gw.iScreenScalWidthMax = 568;
        this.gw.iFrameScalWidth = 0;
        this.gw.iFrameScalHeight = 0;
        this.gw.build_model = Build.MODEL;

        try {
            String[] split = Build.VERSION.RELEASE.split("\\.");
            for (int i = 0; i < split.length; i++) {
                this.gw.build_version[i] = Integer.parseInt(split[i]);
            }
        } catch (Exception ignored) {}

        this.gw.fScreenGameScale = this.gw.iScreenScalWidth / 480.0f;
        this.gw.iScreenOffsetX = (this.gw.iScreenScalWidth - 480) / 2;
        this.gw.iScreenDrawOffsetX = -((this.gw.iScreenScalWidth / 2) - this.gw.iScreenOffsetX);
        this.gw.iScreenDrawOffsetY = -(this.gw.iScreenScalHeight / 2);
        
        if (this.gl20 == null && isDeviceSupportGLES2()) this.gl20 = new GL20();
        gl10 = activeGL(gl10);

        // --- Migracao ES 1.0 -> ES 2.0: substitui todo o bloco de pipeline fixo ---
        // Estado basico pela interface GL10: com ES 2.0 gl10 e o adaptador GL20 (vai para o GLES20), com ES 1.x
        // e o proprio GL10 - o mesmo codigo vale para os dois.
        gl10.glViewport(0, 0, width, height);

        // Blend (equivalente ao antigo glBlendFunc(770, 771)).
        gl10.glEnable(GL10.GL_BLEND);
        gl10.glBlendFunc(GL10.GL_SRC_ALPHA, GL10.GL_ONE_MINUS_SRC_ALPHA);

        // Dither desativado.
        gl10.glDisable(GL10.GL_DITHER);

        // REMOVIDOS (nao existem em ES 2.0):
        //   glMatrixMode / glLoadIdentity / glOrthof  -> matriz ortografica vai
        //       para Graphics2D como uniform (u_mvpMatrix), configurada abaixo.
        //   glEnableClientState / glDisableClientState -> substituidos por
        //       glEnableVertexAttribArray / glVertexAttribPointer nos shaders.
        //   glShadeModel                              -> sem modo de sombreamento fixo.
        //   glTexEnvf                                 -> logica no fragment shader.
        //   glHint (PERSPECTIVE_CORRECTION etc.)      -> sem pipeline fixo.
        //   glDisable(GL_FOG / GL_LIGHTING / GL_LIGHT0 / GL_ALPHA_TEST)
        //                                             -> nao existem em ES 2.0.

        // Inicializa shaders e carrega a matriz ortografica no programa GLSL.
        // Este metodo tambem chama Init() internamente se necessario.
        if (this.gl20 != null) {
            Graphics2D.getInstance().setFixedFunction(false);
            Graphics2D.getInstance().InitGL(this.gw);          // ES 2.0: shaders
        } else {
            Graphics2D.getInstance().InitFixed(this.gw, gl10); // ES 1.x: pipeline fixo pelo GL10
        }

        // Projecao do adaptador GL20 igual a do Graphics2D (ortografica centrada, z de -100 a 100), que era a
        // projecao global do ES 1.0 e da qual os modelos 3D (AndroidGLModel) dependem.
        {
            gl10.glMatrixMode(GL10.GL_PROJECTION);
            gl10.glLoadIdentity();
            gl10.glOrthof(-(this.gw.iScreenScalWidth / 2f), this.gw.iScreenScalWidth / 2f,
                    -(this.gw.iScreenScalHeight / 2f), this.gw.iScreenScalHeight / 2f, -100f, 100f);
            gl10.glMatrixMode(GL10.GL_MODELVIEW);
            gl10.glLoadIdentity();
        }

        // BUGFIX: se chegamos aqui vindos de um onSurfaceCreated (contexto
        // EGL novo), as texturas/FBOs do contexto anterior nao existem mais.
        // Invalida os IDs velhos e recarrega os .pac AGORA, na thread GL,
        // com o contexto novo corrente. No primeiro boot isso e um no-op
        // (nenhuma textura registrada ainda).
        if (this.bContextCreated) {
            this.bContextCreated = false;
            if (this.tm instanceof TCBManajer) {
                ((TCBManajer) this.tm).GLContextRecreated(this.gw);
            } else if (this.tm instanceof TCBMan_2) {
                ((TCBMan_2) this.tm).GLContextRecreated(this.gw);
            }
        }

        this.bInit = true;
    }

    @Override
    public void onDrawFrame(GL10 gl10) {
        gl10 = activeGL(gl10);
        //GlobalWork gw = Utility.GetGlobalWork();
        while (bDebugPause || bStory || XMLBattleAnimationEngine.pausegm) {
            if (NewsData.draw) return;
            try {
                Thread.sleep(100);
            } catch (Exception e) {
            }
        }

        if (!this.bInit || this.gw == null || this.tm == null) {
            return;
        }
        
        if (this.gw != null) {
            if (Utility.GIFtex != null) {
                Iterator<AndroidGLTexture> it = Utility.GIFtex.iterator();
                while (it.hasNext()) {
                    AndroidGLTexture tex = it.next();
                    if (tex.isGIF()) {
                        tex.updateGIFFrame(gl10);
                    } else if (tex.isAPNG()) {
                        tex.updateAPNGFrame(gl10);
                    } else if (tex.isVideo()) {
                        tex.updateVideoFrame(gl10);
                    } else {
                        it.remove();
                    }
                }
            }
            if (GameData.temp != null) {
                Iterator<AndroidGLModel.AndroidGLModelWithTransform> m = GameData.temp.models.iterator();
                while (m.hasNext()) {
                    AndroidGLModel.AndroidGLModelWithTransform model = m.next();
                    model.draw(gl10);
                }
            } 
            if (GameData.temp2 != null) {
                Iterator<AndroidGLModel.AndroidGLModelWithTransform> n = GameData.temp2.models2.iterator();
                while (n.hasNext()) {
                    AndroidGLModel.AndroidGLModelWithTransform model2 = n.next();
                    model2.draw(gl10);
                }
            }
        }
        
        if (this.gl20 != null && (GameData.temp != null || GameData.temp2 != null)) {
            Graphics2D.getInstance().invalidateGLState(); // os modelos 3D mexeram em programa/textura
        }

        if (TCBManajer.bChrLoading) return;

        try {
            if (!this._KeyguardManager.inKeyguardRestrictedInputMode()) {
                this.gw.setTCBM(this.tm);
                this.gw.gl = gl10;
                
                if (!this.gw.bThreadActive) {
                    if (this.tm instanceof TCBManajer) {
                        ((TCBManajer) this.tm).Dispose(this.gw);
                    } else if (this.tm instanceof TCBMan_2) {
                        ((TCBMan_2) this.tm).Dispose(this.gw);
                    }
                    this.gw.gl = null;
                    ((Activity) this.gw.context).finish();
                    return;
                }

                if (this.gw.bAppPause || this.gw.iPauseWait > 0) {
                    if (this.gw.iPauseWait == 3) {
                        this.gw.bAppPause = false;
                        this.gw.gl = null;
                    }
                    this.gw.iPauseWait--;
                    return;
                }

                if (!this.gw.bRenderStop) {
                    if (this.tm instanceof TCBManajer) {
                        ((TCBManajer) this.tm).Run(this.gw);
                    } else if (this.tm instanceof TCBMan_2) {
                        ((TCBMan_2) this.tm).Run(this.gw);
                    }
                }

                this.gw.gl = null;
            }
        } catch (Exception ignored) {}
    }

    @Override
    public void onSurfaceChanged(GL10 gl10, int width, int height) {
        InitScreen(gl10, width, height);
    }

    @Override
    public void onSurfaceCreated(GL10 gl10, EGLConfig config) {
        // BUGFIX: este callback so dispara quando um contexto EGL NOVO foi
        // criado. Se nao e o primeiro boot, o contexto antigo foi destruido
        // e todos os IDs de textura/FBO guardados pelo jogo sao invalidos.
        // Marca aqui; o InitScreen que roda logo depois (agora ou via
        // onSurfaceChanged) ja com o contexto corrente faz a invalidacao + recarga.
        this.bContextCreated = true;
        this.gl20 = isDeviceSupportGLES2() ? new GL20() : null; // contexto novo: shader/ids antigos morreram
        if (this.gw.iScreenBaseWidth > 0) {
            InitScreen(gl10, this.gw.iScreenBaseWidth, this.gw.iScreenBaseHeight);
        }
    }

    public void resumeBGM() {
        if (this.tm instanceof TCBManajer) {
            ((TCBManajer) this.tm).resumeBGM(this.gw);
        } else if (this.tm instanceof TCBMan_2) {
            ((TCBMan_2) this.tm).resumeBGM(this.gw);
        }
    }

    public void suspendBGM() {
        if (this.tm instanceof TCBManajer) {
            ((TCBManajer) this.tm).suspendBGM();
        } else if (this.tm instanceof TCBMan_2) {
            ((TCBMan_2) this.tm).suspendBGM();
        }
    }

    public void setGlobalWork(GlobalWork globalWork) {
        this.gw = globalWork;
        if (this.tm != null) {
            if (this.tm instanceof TCBManajer) {
                if (!((TCBManajer) this.tm).Init(this.gw)) {
                    globalWork.bThreadActive = false;
                }
            } else if (this.tm instanceof TCBMan_2) {
                if (!((TCBMan_2) this.tm).Init(this.gw)) {
                    globalWork.bThreadActive = false;
                }
            }
        }
        this._KeyguardManager = (KeyguardManager) globalWork.context.getSystemService("keyguard");
    }
}