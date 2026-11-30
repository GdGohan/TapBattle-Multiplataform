package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.os.Bundle;
import android.content.Context;
import android.content.res.AssetFileDescriptor;
import android.media.AudioTrack;
import android.media.MediaPlayer;
import android.media.MediaPlayer.OnCompletionListener;
import android.view.WindowManager;
import android.media.SoundPool;
import android.util.Log;
import java.lang.reflect.Field;
import java.util.Arrays;
import java.util.HashMap;
import android.content.res.AssetFileDescriptor;
import android.os.ParcelFileDescriptor;
import java.io.FileDescriptor;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import android.os.Environment;
import android.media.AudioManager;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.BufferedWriter;
import java.util.Timer;
import java.util.TimerTask;
import android.os.AsyncTask;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.TimeUnit;
import android.os.Handler;
import android.os.Looper;
import java.util.concurrent.ExecutorService;
import android.app.AlertDialog;
import android.content.DialogInterface;
import java.util.ArrayList;
import android.view.View;
import android.view.ViewGroup;
import android.widget.AdapterView;
import android.widget.ArrayAdapter;
import android.widget.LinearLayout;
import android.widget.ListView;
import android.widget.TextView;
import java.util.List;
import android.util.TypedValue;
import android.media.AudioAttributes;
import java.io.ByteArrayInputStream;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.widget.RelativeLayout;
import android.widget.VideoView;
import android.app.Dialog;
import android.os.Build;
import android.view.MotionEvent;
import android.os.storage.StorageManager;
import android.os.storage.StorageVolume;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.List;
import android.Manifest;
import android.content.pm.PackageManager;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.os.Bundle;
import android.view.View;
import android.widget.ImageView;
import android.widget.Toast;

public class Swap extends Activity {

    public volatile static boolean z;
    public volatile static boolean check;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
    }
     
    // ---- regras de Config/SwapChar.dac em cache: {personagem, SE} ----
    private static final ArrayList<int[]> swapRules = new ArrayList<int[]>();
    private static long swapStamp = Long.MIN_VALUE;

    private static synchronized void refreshRules(Context ctx) {
        File f = AndroidData.getFile(ctx, "Config/SwapChar.dac");
        long m = f.isFile() ? f.lastModified() : -1L;
        if (m == swapStamp) return;
        swapStamp = m;
        swapRules.clear();
        if (m == -1L) return;
        BufferedReader reader = null;
        try {
            reader = new BufferedReader(new FileReader(f));
            String line;
            while ((line = reader.readLine()) != null) {
                if (!line.startsWith("PCHAR:")) continue;
                try {
                    int pchar = Integer.parseInt(line.split("PCHAR:")[1].split("SE:")[0].trim().replaceAll("\\s+", ""));
                    int se = Integer.parseInt(line.split("SE:")[1].trim().replaceAll("\\s+", ""));
                    swapRules.add(new int[]{pchar, se});
                } catch (RuntimeException e) {
                    // linha malformada
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        } finally {
            if (reader != null) try { reader.close(); } catch (IOException ignored) {}
        }
    }

    /** true se existe alguma regra para (SE i, personagem i2): só então vale a pena o caminho pesado. */
    private static boolean hasRule(int i, int i2, Context ctx) {
        refreshRules(ctx);
        synchronized (Swap.class) {
            for (int k = 0; k < swapRules.size(); k++) {
                int[] r = swapRules.get(k);
                if (r[0] == i2 && r[1] == i) return true;
            }
        }
        return false;
    }

    /**
     * Procura a regra de troca (efeito sonoro {@code i}, personagem {@code i2}) e, se houver, troca
     * os dois lutadores de lado. Roda na thread do jogo e só troca ponteiros (TCBManajer.SwapSlots):
     * não há mais executor, Handler nem espera. Os Thread.sleep antigos foram removidos.
     */
    public static boolean CpuPlayer(final int i, final int i2, final Context context) {
        check = false;
        try {
            boolean match = false;
            refreshRules(context);
            synchronized (Swap.class) {
                for (int k = 0; k < swapRules.size(); k++) {
                    int[] r = swapRules.get(k);
                    if (r[0] == i2 && r[1] == i && TCBManajer.LoadData[3] == r[0]) { match = true; break; }
                }
            }
            if (match) check = Utility.GetGlobalWork().getTCBM().SwapSlots(Utility.GetGlobalWork());
        } catch (Exception e) {
            e.printStackTrace();
        }
        return check;
    }

    public static void initS() {
        check= false;
        int l = TCBManajer.Life[0];
        TCBManajer.Life[0] = TCBManajer.Life[1];
        TCBManajer.Life[1] = l;
        l = TCBManajer.OldLife[0];
        TCBManajer.OldLife[0] = TCBManajer.OldLife[1];
        TCBManajer.OldLife[1] = l;
        l = TCBManajer.OldLifeWait[0];
        TCBManajer.OldLifeWait[0] = TCBManajer.OldLifeWait[1];
        TCBManajer.OldLifeWait[1] = l;
        boolean z = TCBManajer.OldLifeSet[0];
        TCBManajer.OldLifeSet[0] = TCBManajer.OldLifeSet[1];
        TCBManajer.OldLifeSet[1] = z;
        l = TCBManajer.Synchro[0];
        TCBManajer.Synchro[0] = TCBManajer.Synchro[1];
        TCBManajer.Synchro[1] = l;
        l = TCBManajer.SynchroMax[0];
        TCBManajer.SynchroMax[0] = TCBManajer.SynchroMax[1];
        TCBManajer.SynchroMax[1] = l;
    }
    
    private static int getMaxPChar(Context context) {
        int max = 0;
    
        try {
            String filePath = AndroidData.getFile(context, "Config/SwapChar.dac").getAbsolutePath();
    
            BufferedReader reader = new BufferedReader(new FileReader(filePath));
            String line;
    
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("PCHAR:")) {
                    max++;
                }
            }
            reader.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    
        return max;
    }

    public static GameData[] Init(GlobalWork var1, int var2) {
      try {
        GameData[] t = new GameData[getMaxPChar(Utility.activ) + 1];
        for (int i = 0; i < t.length; i++) {
            t[i] = new GameData();
            String filePath = AndroidData.getFile(Utility.activ, "Config/SwapChar.dac").getAbsolutePath();
            BufferedReader reader = new BufferedReader(new FileReader(filePath));
            String line;
            int i2 = 0;
            if (i < t.length -1) {
                while ((line = reader.readLine()) != null) {
                    if (i2 >= i) {
                        i2 = Integer.parseInt(line.split("PCHAR:")[1].split("SE:")[0].trim().replaceAll("\\s+", ""));
                        break;
                    }
                    i2++;
                }
            } else {
                i2 = var2;
            }
            
            TCBManajer tcbm = var1.getTCBM();
            String var5 = tcbm.GetResName2(var1, 6, i2);
            if (!tcbm.slotpath.isEmpty() || !tcbm.slotprefix.isEmpty()) {
                boolean slotCheck = tcbm.CheckSlot(var1, var5);
                if (!slotCheck) var5 = var5.replace(tcbm.slotpath, "").replace(tcbm.slotprefix, "");
            }
            t[i].id = i2;
            t[i].Init(var1, var5, 2, 0);
        }
        return t;
      } catch (Exception e) {
      Utility.showToast("Init: " + e.toString());
      LogUtil.log("Init: " + e.toString());
      return null;
      }
   }
    }