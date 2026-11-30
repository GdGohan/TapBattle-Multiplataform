package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.os.Bundle;
import android.os.Build;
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
import android.widget.Toast;
import android.app.Dialog;
import android.os.Build;
import android.view.MotionEvent;
import android.os.storage.StorageManager;
import android.os.storage.StorageVolume;

public class BackDestruction extends Activity {
    
     public static Context context;
     GlobalWork globalWork;
     public volatile static int iBackNoD = -1;
     public volatile static int iBackNoD2 = TCBManajer.iBackNo2;
     public volatile static int it = 1;
     
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
    }
     
    // ---- regras de Config/BackDestruction.dac em cache (relidas só se o arquivo mudar) ----
    private static final class Rule {
        final int se, back, newBack;
        Rule(int se, int back, int newBack) { this.se = se; this.back = back; this.newBack = newBack; }
    }

    private static final java.util.ArrayList<Rule> rules = new java.util.ArrayList<Rule>();
    private static long rulesStamp = Long.MIN_VALUE;

    private static synchronized void refreshRules(Context ctx) {
        File f = AndroidData.getFile(ctx, "Config/BackDestruction.dac");
        long m = f.isFile() ? f.lastModified() : -1L;
        if (m == rulesStamp) return;
        rulesStamp = m;
        rules.clear();
        if (m == -1L) return;
        BufferedReader reader = null;
        try {
            reader = new BufferedReader(new FileReader(f));
            String line;
            while ((line = reader.readLine()) != null) {
                if (!(line.startsWith("NEWBACK:") && line.contains("SE:") && line.contains("ABACK:"))) continue;
                try {
                    int newBack = Integer.parseInt(line.split("NEWBACK:")[1].split("ABACK:")[0].trim().replaceAll("\\s+", ""));
                    int back = Integer.parseInt(line.split("ABACK:")[1].split("SE:")[0].trim().replaceAll("\\s+", ""));
                    int se = Integer.parseInt(line.split("SE:")[1].trim().replaceAll("\\s+", ""));
                    rules.add(new Rule(se, back, newBack));
                } catch (RuntimeException e) {
                    Log.w("BackDestruction", "linha inválida ignorada: " + line);
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        } finally {
            if (reader != null) try { reader.close(); } catch (IOException ignored) {}
        }
    }

    /**
     * Procura a troca de cenário para o efeito sonoro {@code i} no cenário atual {@code i2}.
     * Agora é SÍNCRONO e sem thread nova: quando retorna, iBackNoD e it já têm o resultado
     * (it fica sempre 0), então o jogo não precisa mais de laço de espera.
     */
    public static synchronized void Back(final int i, final Context context, final int i2) {
        iBackNoD = -1;
        it = 1;
        try {
            refreshRules(context);
            for (int k = 0; k < rules.size(); k++) {
                Rule r = rules.get(k);
                if (r.se == i && r.back == i2) {
                    iBackNoD = r.newBack;
                    break;
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        it = 0;
    }
}
