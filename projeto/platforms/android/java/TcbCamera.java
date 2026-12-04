package org.libsdl.app;

import android.app.Activity;
import android.content.pm.PackageManager;
import android.graphics.ImageFormat;
import android.graphics.SurfaceTexture;
import android.hardware.Camera;
import android.os.Build;
import android.util.Log;
import android.view.Surface;

/**
 * Camera do aparelho no lugar do cenario da luta (src/cam_android.c). Usa a API android.hardware.Camera: antiga, mas presente em todos os
 * Androids (API 21 em diante) e suficiente para 640x480. assemble.sh copia este arquivo para o projeto do SDL.
 */
@SuppressWarnings("deprecation")
public final class TcbCamera {
    private static final String TAG = "TcbCamera";
    private static Activity activity;
    private static Camera camera;
    private static SurfaceTexture texture;
    private static boolean front, wanted;
    private static int rotation, sensor;

    private TcbCamera() {}

    static native void onFrame(byte[] nv21, int w, int h, int rotation, boolean mirror);

    /** Pede a camera. Sem permissao, pede ao usuario e tenta de novo em retry(). */
    static synchronized boolean open(Activity a, boolean useFront) {
        if (Camera.getNumberOfCameras() == 0) return false;
        activity = a;
        front = useFront;
        wanted = true;
        if (!allowed()) {
            if (Build.VERSION.SDK_INT >= 23) a.requestPermissions(new String[]{android.Manifest.permission.CAMERA}, 7002);
            return true;
        }
        start();
        return camera != null;
    }

    /** Cameras do aparelho: 1 = traseira, 2 = frontal (soma). */
    static int sides() {
        int r = 0;
        Camera.CameraInfo info = new Camera.CameraInfo();
        for (int i = 0; i < Camera.getNumberOfCameras(); i++) {
            Camera.getCameraInfo(i, info);
            r |= info.facing == Camera.CameraInfo.CAMERA_FACING_FRONT ? 2 : 1;
        }
        return r;
    }

    private static boolean allowed() {
        return Build.VERSION.SDK_INT < 23
                || activity.checkSelfPermission(android.Manifest.permission.CAMERA) == PackageManager.PERMISSION_GRANTED;
    }

    /** Chamado de tempos em tempos com a camera pedida: abre depois da permissao e acompanha o giro da tela. */
    static synchronized void retry() {
        if (!wanted) return;
        if (camera == null) {
            if (allowed()) start();
        } else {
            updateRotation();
        }
    }

    private static void updateRotation() {
        int r = 0;
        switch (activity.getWindowManager().getDefaultDisplay().getRotation()) {
            case Surface.ROTATION_90: r = 90; break;
            case Surface.ROTATION_180: r = 180; break;
            case Surface.ROTATION_270: r = 270; break;
            default: break;
        }
        rotation = front ? (sensor + r) % 360 : (sensor - r + 360) % 360;
    }

    private static void start() {
        try {
            int id = 0, n = Camera.getNumberOfCameras();
            Camera.CameraInfo info = new Camera.CameraInfo();
            int want = front ? Camera.CameraInfo.CAMERA_FACING_FRONT : Camera.CameraInfo.CAMERA_FACING_BACK;
            for (int i = 0; i < n; i++) {
                Camera.getCameraInfo(i, info);
                if (info.facing == want) { id = i; break; }
            }
            Camera.getCameraInfo(id, info);
            front = info.facing == Camera.CameraInfo.CAMERA_FACING_FRONT;
            sensor = info.orientation;
            updateRotation();
            camera = Camera.open(id);
            Camera.Parameters p = camera.getParameters();
            Camera.Size best = null;
            for (Camera.Size s : p.getSupportedPreviewSizes()) {
                if (best == null || Math.abs(s.width * s.height - 640 * 480) < Math.abs(best.width * best.height - 640 * 480)) best = s;
            }
            if (best != null) p.setPreviewSize(best.width, best.height);
            p.setPreviewFormat(ImageFormat.NV21);
            if (p.getSupportedFocusModes().contains(Camera.Parameters.FOCUS_MODE_CONTINUOUS_VIDEO)) {
                p.setFocusMode(Camera.Parameters.FOCUS_MODE_CONTINUOUS_VIDEO);
            }
            camera.setParameters(p);
            final Camera.Size size = camera.getParameters().getPreviewSize();
            texture = new SurfaceTexture(0);
            camera.setPreviewTexture(texture);
            for (int i = 0; i < 3; i++) camera.addCallbackBuffer(new byte[size.width * size.height * 3 / 2]);
            camera.setPreviewCallbackWithBuffer(new Camera.PreviewCallback() {
                @Override
                public void onPreviewFrame(byte[] data, Camera c) {
                    if (data == null) return;
                    onFrame(data, size.width, size.height, rotation, front);
                    c.addCallbackBuffer(data);
                }
            });
            camera.startPreview();
        } catch (Exception e) {
            Log.w(TAG, "camera indisponivel", e);
            release();
            wanted = false;
        }
    }

    private static void release() {
        if (camera != null) {
            try {
                camera.setPreviewCallbackWithBuffer(null);
                camera.stopPreview();
            } catch (Exception ignored) {
            }
            camera.release();
        }
        camera = null;
        if (texture != null) texture.release();
        texture = null;
    }

    static synchronized void close() {
        wanted = false;
        release();
    }
}
