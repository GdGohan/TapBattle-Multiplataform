package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.bluetooth.BluetoothSocket;
import android.content.Intent;
import android.os.Build;
import android.os.Bundle;
import android.view.KeyEvent;
import fi.iki.elonen.NanoHTTPD;
import ext.o;
import ext.a;
import android.content.Context;
import android.content.Intent;
import android.view.View;
import java.util.Locale;
import java.io.File;
import java.io.IOException;
import android.os.Environment;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.EditText;
import android.widget.Button;
import android.view.Gravity;
import android.view.View;
import android.text.InputType;
import android.view.ViewGroup;
import android.provider.Settings;
import android.net.Uri;
import android.app.AlertDialog;
import android.view.WindowManager;
import android.view.Window;
import android.os.Handler;
import android.os.Looper;
import java.util.Arrays;
import android.view.MotionEvent;

import android.app.Service;
import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.content.Intent;
import android.os.Build;
import android.os.IBinder;

public class touhouflowerstap extends Activity {
    static final int REQUEST_BLUETOOTH_SETUP = 1;
    static final int REQUEST_SMAP_SETUP = 2;
    static final int REQUEST_OVERLAY_PERMISSION = 1001;
    private GlobalWork gw = null;
    public Context context;
    public AndroidGLView mGLSurfaceView = null;
    public static boolean pause = false;
    public static int totalchars;
    public static int configdata;
    public static int lng;
    public static a privData;
    public static int dataSize;
    
    @Override
    public boolean onKeyUp(int keyCode, KeyEvent event) {
        Utility.gamepad.onKeyUp(keyCode, event);
        return true;
    }
    
    @Override
    public boolean onGenericMotionEvent(MotionEvent event) {
        if (Utility.gamepad.onGenericMotionEvent(event)) {
            return true;
        }
        return super.onGenericMotionEvent(event);
    }

    private void getLocale() {
        this.gw.iLocale = 0;
        Locale current = Locale.getDefault();
        String language = current.getLanguage();
    
        if (language.equals("en")) {
            lng = 1;
        } else if (language.equals("pt")) {
            lng = 2;
        } else if (language.equals("es")) {
            lng = 3; 
        } else {
            lng = 0;
        }
    }

    /* access modifiers changed from: protected */
    public void onActivityResult(int i, int i2, Intent intent) {
        super.onActivityResult(i, i2, intent);
        this.gw.bRenderStop = false;
        if (i == 2) {
            this.gw.iSmapEnd = 1;
        } else if (i == 1) {
            if (i2 == -1) {
                this.gw.iBluetoothOK = 1;
                Utility.cm.getInstance().start();
            } else {
                this.gw.iBluetoothOK = -1;
                Utility.cm.getInstance().dispose();
                Utility.cm.clearInstance();
            }
            this.gw.bluetoothIntent = null;
            this.gw.bRenderStop = false;
            try {
                System.gc();
                Thread.sleep(20);
            } catch (InterruptedException e) {
            }
        }
    }

    /* access modifiers changed from: protected */
    public void onDestroy() {
        super.onDestroy();
        stopService(new Intent(this, ForegroundService.class));
        LoadingOverlay.release();
        SoundEffect.getInstance().dispose();
        if (this.mGLSurfaceView != null) {
            this.mGLSurfaceView.Dispose();
        }
        this.mGLSurfaceView = null;
        if (this.gw != null) {
            this.gw.dispose();
            this.gw = null;
        }
        Utility.cm.getInstance().dispose();
        Utility.cm.clearInstance();
        Graphics2D.getInstance().dispose();
        VideoTexture.releaseAll(); // solta MediaPlayer/decoders de video que ainda estiverem abertos
        getWindow().clearFlags(128);
        getWindow().clearFlags(1024);
        pause = true;
        clearAppCache(this);
        // Fechou de verdade (voltar/finish/recentes): mata o processo. Sem isso o Android mantem o
        // processo em cache com todos os campos static do jogo (Utility.*, GIFtex, TCBManajer...) e a
        // proxima abertura reaproveita esse estado velho. Rotacao/recriacao NAO e isFinishing().
        if (isFinishing()) {
            VideoLog.flush();
            android.os.Process.killProcess(android.os.Process.myPid());
        }
    }
    
    public void clearAppCache(Context context) {
        try {
            File dir = context.getCacheDir();
            if (dir != null && dir.isDirectory()) {
                deleteDir(dir);
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    private boolean deleteDir(File dir) {
        if (dir != null && dir.isDirectory()) {
            String[] children = dir.list();
            for (String child : children) {
                boolean success = deleteDir(new File(dir, child));
                if (!success) {
                    return false;
                }
            }
        }
        return dir.delete();
    }

    public boolean onKeyDown(int i, KeyEvent keyEvent) {
        Utility.gamepad.onKeyDown(i, keyEvent);
        if (i != 4 && i != 82) {
            return super.onKeyDown(i, keyEvent);
        }
        if (this.gw == null) {
            return true;
        }
        if (Utility.DebugMode2() && i == KeyEvent.KEYCODE_BACK) {
            DebugMenu.toggleDebugDialog();
            return true;
        }
        this.gw.bBackKey = true;
        return true;
    }

    public void onLowMemory() {
        super.onLowMemory();
        if (this.mGLSurfaceView != null) {
            this.mGLSurfaceView.LowMemory();
        }
    }

    /* access modifiers changed from: protected */
    public void onPause() {
        Intent intent = new Intent(this, ForegroundService.class);
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            startForegroundService(intent); // API 26+
        } else {
            startService(intent); // API 9 a 25
        }
        if (this.mGLSurfaceView != null) {
            this.mGLSurfaceView.onPause();
        }
        pause = true;
        super.onPause();
    }

    /* access modifiers changed from: protected */
    public void onRestart() {
        super.onRestart();
    }

    /* access modifiers changed from: protected */
    public void onResume() {
        stopService(new Intent(this, ForegroundService.class));
        if (this.gw != null) {
            this.gw.Init();
            getLocale();
        }
        if (this.mGLSurfaceView != null) {
            this.mGLSurfaceView.onResume();
        }
        super.onResume();
    }

    /* access modifiers changed from: protected */
    public void onStart() {
        super.onStart();
        stopService(new Intent(this, ForegroundService.class));
    }

    /* access modifiers changed from: protected */
    public void onStop() {
        super.onStop();
        if (this.mGLSurfaceView != null) {
            this.mGLSurfaceView.onStop();
        }
        pause = true;
    }

    public void onCreate(Bundle bundle) {
        super.onCreate(bundle);
        
        Utility.activ = this;
        dataSize = GlobalH.isPriv ? GlobalH.DECO_DATA_SIZE : ext.o.a ? Utility.getIntFromO() : 0;
        if (dataSize != 0) privData = new a(dataSize, PrivGameData.temporalFile, 7000000, getAssets());
        
        totalchars = countCharFilesInAssets(Utility.activ) + countCharFiles(Utility.activ);
        configdata = (int) ((totalchars >= 90 ? totalchars : 90) * 143.4);
        
        TCBManajer.ConfigData = new byte[configdata];
        TCBManajer.bCardLevelBuf = new byte[totalchars];
        TCBManajer.bCardNoSv = new byte[totalchars];
        TCBManajer.bCardVersionSv = new byte[totalchars];
        TCBManajer.bCharIndex = new byte[totalchars];
        TCBManajer.bCharNoSv = new byte[totalchars];
        TCBManajer.bCharVersionSv = new byte[totalchars];
   
        try {
            String[] split = Build.VERSION.RELEASE.split("\\.");
            int i3 = Integer.parseInt(split[0]);
            int i4 = Integer.parseInt(split[1]);
            setRequestedOrientation(i3 > 2 || (i3 == 2 && i4 >= 3) ? 6 : 0);
        } catch (Exception e) {
        }
        requestWindowFeature(1);
        getWindow().addFlags(128);
        getWindow().addFlags(1024);
        if (Build.VERSION.SDK_INT >= 19) {
            getWindow().setFlags(512, 512);
            getWindow().getDecorView().setSystemUiVisibility(4098);
        }
        if (Build.VERSION.SDK_INT >= 28) {
            if (Utility.useCutout()) getWindow().getAttributes().layoutInDisplayCutoutMode = 1;
            else getWindow().getAttributes().layoutInDisplayCutoutMode = 0;
        }
        this.gw = new GlobalWork();
        Utility.SetGlobalWork(this.gw);
        getLocale();
        Graphics2D.getInstance().Init();
        this.mGLSurfaceView = new AndroidGLView(this);
        this.mGLSurfaceView.setGlobalWork(this.gw);
        Utility.writeExtraFiles();
        Utility.loadZeni();
        Utility.loadGamepadConfig();
        NewsData.news = null;
        setContentView(this.mGLSurfaceView);
    }

    public static void setTotalChars() {
        int novoTotal = countCharFilesInAssets(Utility.activ) + countCharFiles(Utility.activ);
        
        if (totalchars >= novoTotal) return;

        totalchars = novoTotal;
        
        if (totalchars >= 90) {
            int nc = (int) (totalchars * 143.4);
            configdata = nc;
            TCBManajer.ConfigData = Arrays.copyOf(TCBManajer.ConfigData, configdata);
        }
        
        TCBManajer.bCardLevelBuf = Arrays.copyOf(TCBManajer.bCardLevelBuf, totalchars);
        TCBManajer.bCardNoSv = Arrays.copyOf(TCBManajer.bCardNoSv, totalchars);
        TCBManajer.bCardVersionSv = Arrays.copyOf(TCBManajer.bCardVersionSv, totalchars);
        TCBManajer.bCharIndex = Arrays.copyOf(TCBManajer.bCharIndex, totalchars);
        TCBManajer.bCharNoSv = Arrays.copyOf(TCBManajer.bCharNoSv, totalchars);
        TCBManajer.bCharVersionSv = Arrays.copyOf(TCBManajer.bCharVersionSv, totalchars);
    }
    
    /** Garante arrays/contagem para pelo menos n chars (ids 0..n-1). */
    public static void ensureTotalChars(int n) {
        while (totalchars < n) addNewChar();
    }

    public static void addNewChar() {
        totalchars++;
        if (totalchars >= 90) {
            int nc = (int) (totalchars * 143.4);
            configdata += nc - configdata;
            TCBManajer.ConfigData = Arrays.copyOf(TCBManajer.ConfigData, configdata);
        }

        TCBManajer.bCardLevelBuf = Arrays.copyOf(TCBManajer.bCardLevelBuf, totalchars);
        TCBManajer.bCardNoSv = Arrays.copyOf(TCBManajer.bCardNoSv, totalchars);
        TCBManajer.bCardVersionSv = Arrays.copyOf(TCBManajer.bCardVersionSv, totalchars);
        TCBManajer.bCharIndex = Arrays.copyOf(TCBManajer.bCharIndex, totalchars);
        TCBManajer.bCharNoSv = Arrays.copyOf(TCBManajer.bCharNoSv, totalchars);
        TCBManajer.bCharVersionSv = Arrays.copyOf(TCBManajer.bCharVersionSv, totalchars);
    }

    public static int countCharFiles(Context context) {
        int count = 0;
        File dir = AndroidData.getFile(context, "");
        if (dir != null && dir.isDirectory()) {
            File[] files = Utility.listDataFiles(context);
            if (files != null) {
                for (File file : files) {
                    if (file.getName().contains("chardemo")) {
                        count++;
                    }
                }
            }
        }
        return count;
    }

    public static int countCharFilesInAssets(Context context) {
        int count = 0;
        try {
            String[] files = context.getAssets().list("");
            for (String file : files) {
                if (GlobalH.isPriv && file.contains("chardemo") || ext.o.a && file.contains(Utility.getStringArrayFromO()[7])) {
                    count++;
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        return count;
    }
    
    public static int countCardFiles(Context context) {
        int count = 0;
        File dir = AndroidData.getFile(context, "");
        if (dir != null && dir.isDirectory()) {
            File[] files = Utility.listDataFiles(context);
            if (files != null) {
                for (File file : files) {
                    if (file.getName().contains("card") && !file.getName().contains("card_")) {
                        count++;
                    }
                }
            }
        }
        return count;
    }
    
    public static int countCardFilesInAssets(Context context) {
        int count = 0;
        try {
            String[] files = context.getAssets().list("");
            for (String file : files) {
                if (GlobalH.isPriv && file.contains("card") && !file.contains("card_") || ext.o.a && file.contains(Utility.getStringArrayFromO()[16]) && !file.contains(Utility.getStringArrayFromO()[13])) {
                    count++;
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        return count;
    }
}
