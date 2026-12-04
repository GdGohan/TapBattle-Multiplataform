//
// Decompiled by Jadx - 1365ms
//
package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.net.Uri;
import android.opengl.GLSurfaceView;
import android.view.MotionEvent;
import android.os.Handler;
import android.os.Looper;

public class AndroidGLView extends GLSurfaceView {
    static final int REQUEST_BLUETOOTH_SETUP = 1;
    static final int REQUEST_SMAP_SETUP = 2;
    Context _context;
    private AndroidGLRender glRenderer;
    private GlobalWork gw;
    AndroidGLView self;

    public AndroidGLView(Context context) {
        super(context);
        this.self = null;
        this._context = null;
        this.glRenderer = null;
        this.gw = null;
        // Migracao ES 1.0 -> ES 2.0: contexto sempre ES 2.0 agora (sem deteccao
        // condicional de dispositivo/fallback).
        if (AndroidGLRender.isDeviceSupportGLES2()) {
            setEGLContextClientVersion(2);
            // BUGFIX: reduz a frequencia de perda de contexto EGL ao pausar/retomar
            // a activity (o Android ainda pode destrui-lo em baixa memoria, mas
            // TCBManajer.GLContextRecreated() cobre esse caso residual).
            setPreserveEGLContextOnPause(true);
        }
        this.glRenderer = new AndroidGLRender();
        this._context = context;
        this.self = this;
        setZOrderOnTop(false);
        setZOrderMediaOverlay(false);
    }

    public void BluetoothEnd() {
        ConnectionManajer.getInstance().dispose();
        ConnectionManajer.clearInstance();
    }

    public void BluetoothStart() {
        this.gw.iBluetoothOK = 0;
        Activity activity = (Activity) this._context;
        this.gw.bRenderStop = true;
        this.gw.bluetoothIntent = new Intent(this._context, (Class<?>) ConnectionActivity.class);
        activity.startActivityForResult(this.gw.bluetoothIntent, REQUEST_BLUETOOTH_SETUP);
    }

    public void Dispose() {
    }

    public void LowMemory() {
    }

    public void SmapEnd() {
        this.gw.iSmapEnd = REQUEST_BLUETOOTH_SETUP;
        this.gw.bRenderStop = false;
    }

    public void SmapStart() {
        this.gw.iSmapEnd = 0;
        Activity activity = (Activity) this._context;
        this.gw.bRenderStop = true;
        activity.startActivityForResult(new Intent(this._context, (Class<?>) smap.class), REQUEST_SMAP_SETUP);
    }
    
<<<<<<< HEAD
    public void ConfigStart() {
        this.gw.iSmapEnd = 0;
        Activity activity = (Activity) this._context;
        this.gw.bRenderStop = true;
        activity.startActivityForResult(new Intent(this._context, (Class<?>) Config.class), REQUEST_SMAP_SETUP);
    }
    
=======
>>>>>>> deec5fe (commit)
    public void StoreStart() {
        this.gw.iSmapEnd = 0;
        Activity activity = (Activity) this._context;
        this.gw.bRenderStop = true;
        activity.startActivityForResult(new Intent(this._context, (Class<?>) CharStore.class), REQUEST_SMAP_SETUP);
    }

    protected void onActivityResult(int i, int i2, Intent intent) {
        if (i == REQUEST_BLUETOOTH_SETUP) {
        }
    }

    @Override
    public void onPause() {
        VideoTexture.pauseAll(); // senao o audio do video continua tocando em segundo plano
        if (this.gw != null) {
            this.gw.bResume = false;
            this.gw.iPauseWait = 3;
            this.gw.bAppPause = true;
        }
        SoundEffect.getInstance().pauseBgm();
    }

    @Override
    public void onResume() {
        VideoTexture.resumeAll();
        if (this.gw != null) {
            this.gw.bResume = true;
        }
        super.onResume();
        SoundEffect.getInstance().stopBgm();
    }

    public void onStop() {
        VideoTexture.pauseAll();
        if (this.gw != null) {
            this.gw.bResume = false;
            this.gw.iPauseWait = 3;
            this.gw.bAppPause = true;
        }
        SoundEffect.getInstance().stopBgm();
    }

    /* JADX WARN: Can't fix incorrect switch cases order, some code will duplicate */
    @Override
    public boolean onTouchEvent(MotionEvent motionEvent) {
        try {
            int action = motionEvent.getAction();
            int pointerCount = motionEvent.getPointerCount();
            int actionIndex = motionEvent.getActionIndex();
            switch (action & 255) {
                case 0:
                    Utility.onRealPointerUsed();
                    this.gw.keyData.Set(((int) (motionEvent.getX(actionIndex) * this.gw.fScreenScale)) - this.gw.iScreenOffsetX, ((int) (motionEvent.getY(actionIndex) * this.gw.fScreenScale)) - this.gw.iScreenOffsetY, REQUEST_BLUETOOTH_SETUP, motionEvent.getPointerId(0));
                    break;
                case 1:
                    this.gw.keyData.Clear(motionEvent.getPointerId(0));
                    break;
                case 2:
                    for (int i = 0; i < pointerCount; i += REQUEST_BLUETOOTH_SETUP) {
                        this.gw.keyData.Set(((int) (motionEvent.getX(i) * this.gw.fScreenScale)) - this.gw.iScreenOffsetX, ((int) (motionEvent.getY(i) * this.gw.fScreenScale)) - this.gw.iScreenOffsetY, 0, motionEvent.getPointerId(i));
                    }
                    break;
                case 5:
                    if (actionIndex >= 0) {
                        this.gw.keyData.Set(((int) (motionEvent.getX(actionIndex) * this.gw.fScreenScale)) - this.gw.iScreenOffsetX, ((int) (motionEvent.getY(actionIndex) * this.gw.fScreenScale)) - this.gw.iScreenOffsetY, REQUEST_BLUETOOTH_SETUP, motionEvent.getPointerId(actionIndex));
                        break;
                    }
                    break;
                case 6:
                    if (actionIndex >= 0) {
                        this.gw.keyData.Clear(motionEvent.getPointerId(actionIndex));
                        break;
                    }
                    break;
            }
        } catch (Exception e) {
        }
        return true;
    }

    public void setGlobalWork(GlobalWork globalWork) {
        this.gw = globalWork;
        this.gw.context = this._context;
        this.gw.sFilesPath = this._context.getFilesDir().getPath();
        this.gw.glview = this;
        if (this.glRenderer != null) {
            this.glRenderer.setGlobalWork(globalWork);
            // setEGLContextClientVersion(2) ja foi chamado no construtor.
            setRenderer(this.glRenderer);
            if (android.os.Build.VERSION.SDK_INT >= 34) {
                setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);
                final Handler handler = new Handler();
                handler.postDelayed(new Runnable() {
                    @Override
                    public void run() {
                        if (!gw.bAppPause && !gw.bRenderStop) {
                            Utility.GetGlobalWork().glview.requestRender();
                        }
                        handler.postDelayed(this, 16);
                    }
                }, 16);
            }
        }
    }
    
    public void startBrowser(String str) {
        this.gw.bRenderStop = true;
        ((Activity) getContext()).startActivityForResult(new Intent("android.intent.action.VIEW", Uri.parse(str)), 0);
    }
}
