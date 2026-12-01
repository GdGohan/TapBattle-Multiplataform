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
import android.os.Handler;
import android.view.View;
import android.widget.ImageView;
import android.widget.Toast;

import android.media.AudioAttributes;
import android.media.AudioManager;
import android.os.Build;

public class Video extends Activity {
    
     public static Context context;
     GlobalWork globalWork;
     public volatile static boolean dialogshow = false;
     public volatile static boolean videoshow = false;
     public volatile static boolean pausegm = false;
     public volatile static boolean dialogisshow = false;
     private static final int REQUEST_PERMISSION = 1;
    private static List<Bitmap> imageBitmaps = new ArrayList<>();
    private static ImageView imageView;
    private static int currentIndex = 0;
    private static long FRAME_DELAY = 100; // 1 segundo para cada frame
    

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
    }

    /**
     * Índice em memória de Config/Video.dac (recarregado só quando o arquivo muda).
     * Serve de filtro rápido: Video()/VideoBG()/VideoBGSE() rodam a cada efeito sonoro/BGM e
     * antes criavam um executor + abriam o arquivo na thread de UI mesmo sem nenhuma regra.
     */
    static final class VideoIndex {
        private static long stamp = Long.MIN_VALUE;
        private static final java.util.HashSet<String> sepv = new java.util.HashSet<String>();
        private static final java.util.HashSet<String> bgpv = new java.util.HashSet<String>();
        private static final java.util.HashSet<String> bgpvSepv = new java.util.HashSet<String>();

        private static synchronized void refresh(Context ctx) {
            File f = AndroidData.getFile(ctx, "Config/Video.dac");
            long m = f.isFile() ? f.lastModified() : -1L;
            if (m == stamp) return;
            stamp = m;
            sepv.clear();
            bgpv.clear();
            bgpvSepv.clear();
            if (m == -1L) return;
            BufferedReader r = null;
            try {
                r = new BufferedReader(new FileReader(f));
                String line;
                while ((line = r.readLine()) != null) {
                    try {
                        if (line.startsWith("SEPV:")) {
                            sepv.add(line.split("SEPV:")[1].split("PLAYER:")[0].trim().replaceAll("\\s+", ""));
                        }
                        if (line.startsWith("BGPV:")) {
                            bgpv.add(line.split("BGPV:")[1].split("PLAYER:")[0].trim().replaceAll("\\s+", ""));
                            if (line.contains("SEPV:")) {
                                bgpvSepv.add(line.split("BGPV:")[1].split("SEPV:")[0].trim().replaceAll("\\s+", "")
                                        + "|" + line.split("SEPV:")[1].split("PLAYER:")[0].trim().replaceAll("\\s+", ""));
                            }
                        }
                    } catch (RuntimeException ignored) {
                        // linha malformada: o código original também a ignoraria
                    }
                }
            } catch (IOException e) {
                e.printStackTrace();
            } finally {
                if (r != null) try { r.close(); } catch (IOException ignored) {}
            }
        }

        static synchronized boolean hasSe(Context c, int se) {
            refresh(c);
            return sepv.contains(String.valueOf(se));
        }

        static synchronized boolean hasBg(Context c, String bg) {
            refresh(c);
            return bg != null && bgpv.contains(bg);
        }

        static synchronized boolean hasBgSe(Context c, String bg, int se) {
            refresh(c);
            return bg != null && bgpvSepv.contains(bg + "|" + se);
        }
    }
     
    public static void Video(final int i,final Context context) {
    if (!(context != null && VideoIndex.hasSe(context, i))) return; // sem regra no Video.dac: não gasta thread nem leitura de arquivo
    ExecutorService executor = Executors.newSingleThreadExecutor();
final Handler handler = new Handler(Looper.getMainLooper());

executor.execute(new Runnable() {
    @Override
    public void run() {
        // Background work here
        handler.post(new Runnable() {
            @Override
            public void run() {
                //UI work here
                // Obtenha o caminho do arquivo
                try { 
                String filePath = AndroidData.getFile(context, "Config/Video.dac").getAbsolutePath();
                String Path = AndroidData.getFile(context, "").getAbsolutePath() + "/";
                    /*if (Build.VERSION.SDK_INT >= 30) { // Verifica se o SDK é maior ou igual a 24 (Nougat)
    StorageManager storageManager = (StorageManager) context.getSystemService(Context.STORAGE_SERVICE);
    filePath = String.format("%1s/%2s", storageManager.getPrimaryStorageVolume().getDirectory().getAbsolutePath(), "Documents/TFTB/Video.dac");
    Path = String.format("%1s/%2s", storageManager.getPrimaryStorageVolume().getDirectory().getAbsolutePath(), "Documents/TFTB/");
}*/
                    BufferedReader reader = new BufferedReader(new FileReader(filePath)); 
                    String line;
                    
                    //List<String> lines = new ArrayList<>();
            while ((line = reader.readLine()) != null) {
            //lines.add(line1);
                    
                        // Encontrou a linha com $SEPV:
                      
    //String[] read = lines.toArray(new String[0]);
            //for (String line : read) {
            if (line.startsWith("SEPV:")) {
                            String SEPV = line.split("SEPV:")[1].split("PLAYER:")[0].trim().replaceAll("\\s+", "");
                        if (SEPV.equals(String.valueOf(i))) {
dialogshow = true;

/*if (line.contains("STOPBGM:")) {
                    
String stopbgm = line.split("STOPBGM:")[1].trim().replaceAll("\\s+", "");
                    if (stopbgm.equals(String.valueOf(1))) {
                        videoshow = true;
                    }
        }*/
                        // Verifique se contém $VIDEO: e $TIME:
                        if (line.contains("VIDEO:") && line.contains("TIME:")) {
                            // Extraia o nome do vídeo e a duração em segundos
                            String videoName = "null";
                            if (!line.contains("CPU:") && !line.contains("BACKNO:")) {
                            videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
                            }
                            int duration = Integer.parseInt(line.split("TIME:")[1].split("PAUSE:")[0].trim().replaceAll("\\s+", ""));
                            
                            if (line.contains("PLAYER:") && line.contains("CPU:")) {
    try {
        // Extrai os valores de PLAYER e CPU
        if (Utility.GetGlobalWork().getTCBM().PlayerType[0] == Integer.parseInt(line.split("PLAYER:")[1].split("CPU:")[0].trim().replaceAll("\\s+", ""))) {

        if (Utility.GetGlobalWork().getTCBM().PlayerType[1] == Integer.parseInt(line.split("CPU:")[1].split("BACKNO")[0].trim().replaceAll("\\s+", ""))) {

        if (Utility.GetGlobalWork().getTCBM().iBackNo == Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", ""))) {
        // Extrai o nome do vídeo
        videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
} else if (Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", "")) == -1) {
        videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
}
}
} else if (Integer.parseInt(line.split("PLAYER:")[1].split("CPU:")[0].trim().replaceAll("\\s+", "")) == -1 && Utility.GetGlobalWork().getTCBM().iBackNo == Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", ""))) {
       videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
} else if (Integer.parseInt(line.split("PLAYER:")[1].split("CPU:")[0].trim().replaceAll("\\s+", "")) == -1 && Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", "")) == -1) {
        videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
}
    } catch (Exception e) {
    }
}
if (new File(Path + videoName).exists() || new File(Path + videoName.replace(".mp4", "")).exists()) {
                            final RelativeLayout myLayout = new RelativeLayout(context);
                myLayout.setLayoutParams(new ViewGroup.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT));
                        
                        final RelativeLayout.LayoutParams layoutParams = new RelativeLayout.LayoutParams(
        ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_TOP);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_LEFT);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);
layoutParams.addRule(RelativeLayout.CENTER_HORIZONTAL);
layoutParams.addRule(RelativeLayout.CENTER_VERTICAL);
layoutParams.addRule(RelativeLayout.CENTER_IN_PARENT);

if (line.contains("FRAMES")) {
imageView = new ImageView(((Activity) context));
        imageView.setLayoutParams(new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.MATCH_PARENT));
        imageView.setScaleType(ImageView.ScaleType.FIT_CENTER);
FRAME_DELAY = Integer.parseInt(line.split("FRAMES:")[1].split("F")[0].trim().replaceAll("\\s+", ""));
// Criação do RelativeLayout
final RelativeLayout myLayout2 = new RelativeLayout(context);

// Configuração de LayoutParams para ficar abaixo de glview
final RelativeLayout.LayoutParams layoutParams2 = new RelativeLayout.LayoutParams(
        ViewGroup.LayoutParams.MATCH_PARENT,
        ViewGroup.LayoutParams.MATCH_PARENT
);
layoutParams2.addRule(RelativeLayout.BELOW, Utility.GetGlobalWork().glview.getId());

// Aplicar LayoutParams no myLayout
myLayout2.setLayoutParams(layoutParams2);

                myLayout2.addView(imageView, layoutParams2);
                loadImages(videoName, ((Activity) context));
                startFrameDisplay(myLayout2);
return;
}
                // Crie um VideoView e adicione-o ao layout
                final VideoView videoView = new VideoView(context);
                videoView.setLayoutParams(new ViewGroup.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT));
                myLayout.addView(videoView, layoutParams);

                // Sete o caminho do vídeo e inicie a reprodução
                videoView.setVideoPath(Path + videoName);
                videoView.setOnPreparedListener(new MediaPlayer.OnPreparedListener() {
                    @Override
                    public void onPrepared(MediaPlayer vp) {
                        vp.setVolume(1f, 1f);
                        AudioManager audioManager =
                            (AudioManager) Utility.activ.getSystemService(Context.AUDIO_SERVICE);
                        audioManager.requestAudioFocus(
                                null,
                                AudioManager.STREAM_MUSIC,
                                AudioManager.AUDIOFOCUS_GAIN
                        );
                        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                            vp.setAudioAttributes(
                                    new AudioAttributes.Builder()
                                            .setUsage(AudioAttributes.USAGE_MEDIA)
                                            .setContentType(AudioAttributes.CONTENT_TYPE_MOVIE)
                                            .build()
                            );
                        } else {
                            vp.setAudioStreamType(AudioManager.STREAM_MUSIC);
                        }
                        videoView.start();
                    }
                });

                // Adicione o layout à Activity
              if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(0))) {
                        //pausegm = false;
                  ((Activity) context).getWindow().addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
                  ((Activity) context).addContentView(myLayout, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.MATCH_PARENT));
                  ((Activity) context).getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
                    VideoTime2(duration,myLayout,videoView);
                    dialogisshow = false;
}
}
if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(1))) {
    /*final AlertDialog.Builder builder = new AlertDialog.Builder(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
final AlertDialog videoDialog = builder.create();

((Activity) context).getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);*/
                    //pausegm = true;
    Dialog dialog = new Dialog(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
dialog.setContentView(myLayout);  

    //videoDialog.setCancelable(false);
    dialog.setCancelable(false);
   //videoDialog.show(); 
    dialog.show();
    dialogisshow = true;
                                //Thread.sleep(duration * 1000); // Pausar por 'duration' segundos
VideoTime(duration/*,videoDialog*/,dialog);
}
}
if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(2))) {
if (Build.VERSION.SDK_INT >= 28) {
    // Define as flags para estender as decorações da janela para o layout de corte da tela
((Activity) context).getWindow().setFlags(WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS, WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS);
    WindowManager.LayoutParams layoutParams2 = ((Activity) context).getWindow().getAttributes();
    layoutParams2.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
    ((Activity) context).getWindow().setAttributes(layoutParams2);
}
    
((Activity) context).getWindow().addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
                  ((Activity) context).addContentView(myLayout, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.MATCH_PARENT));
                  ((Activity) context).getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
                    VideoTime2(duration,myLayout,videoView);
                    dialogisshow = false;
                    videoView.setOnTouchListener(new View.OnTouchListener() {
    @Override
    public boolean onTouch(View v, MotionEvent event) {
        if (event.getAction() == MotionEvent.ACTION_DOWN) {
            if (videoView.isPlaying()) {
                videoView.stopPlayback();
                videoView.setVisibility(View.GONE);
                if (myLayout.getVisibility() == View.VISIBLE) {
    ViewGroup parent = (ViewGroup) myLayout.getParent();
    if (parent != null) {
        parent.removeView(myLayout);
    }
}
            }
            return true;
        }
        return false;
    }
});
}
}
if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(3))) {

    final Dialog dialog = new Dialog(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
dialog.setContentView(myLayout);  

    dialog.setCancelable(false);
    dialog.show();
    
    dialog.getWindow().setLayout(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT);

WindowManager.LayoutParams dialogp = ((Activity) context).getWindow().getAttributes();
    dialogp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
    dialog.getWindow().setAttributes(dialogp);

/*((Activity) context)*/videoView.setSystemUiVisibility(View.SYSTEM_UI_FLAG_LAYOUT_STABLE
        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
    
    dialogisshow = true;
    myLayout.setOnClickListener(new View.OnClickListener() {
    @Override
    public void onClick(View v) {
        dialog.dismiss();
        dialogshow = false;
        pausegm = false;
        dialogisshow = false;
    }
});
                                
VideoTime(duration,dialog);
}
}
                // Aguarde o término da reprodução e remova o layout
                videoView.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
                    @Override
                    public void onCompletion(MediaPlayer vp) {
                                 if (myLayout.getVisibility() == View.VISIBLE) {
    ViewGroup parent = (ViewGroup) myLayout.getParent();
    if (parent != null) {
        parent.removeView(myLayout);
    }
}
                                 dialogshow = false;
                                 //videoshow = false;
                                 //dialogisshow = false;
                                 //pausegm = false;
                                /*else if (line.contains("$PAUSE: 1")) {
                        videoDialog.dismiss();
                        }*/
                    }
                });
                }
                }
                }
                           }             
    //}
               }
               // Fechar o leitor após a conclusão
               //reader.close();
            } catch (Exception e) {
            e.printStackTrace();
            }
        }
    });
}
});
            }
            public static void VideoBG(final String str,final Context context) {
    if (!(context != null && VideoIndex.hasBg(context, str))) return; // sem regra no Video.dac: não gasta thread nem leitura de arquivo
    ExecutorService executor = Executors.newSingleThreadExecutor();
final Handler handler = new Handler(Looper.getMainLooper());

executor.execute(new Runnable() {
    @Override
    public void run() {
        // Background work here
        handler.post(new Runnable() {
            @Override
            public void run() {
                //UI work here
                // Obtenha o caminho do arquivo
                try { 
                    String filePath = AndroidData.getFile(context, "Config/Video.dac").getAbsolutePath();
                    String Path = AndroidData.getFile(context, "").getAbsolutePath() + "/";
                    /*if (Build.VERSION.SDK_INT >= 30) { // Verifica se o SDK é maior ou igual a 24 (Nougat)
    StorageManager storageManager = (StorageManager) context.getSystemService(Context.STORAGE_SERVICE);
    filePath = String.format("%1s/%2s", storageManager.getPrimaryStorageVolume().getDirectory().getAbsolutePath(), "Documents/TFTB/Video.dac");
    Path = String.format("%1s/%2s", storageManager.getPrimaryStorageVolume().getDirectory().getAbsolutePath(), "Documents/TFTB/");
}*/
                    BufferedReader reader = new BufferedReader(new FileReader(filePath)); 
                    String line;
                    
                    //List<String> lines = new ArrayList<>();
            while ((line = reader.readLine()) != null) {
            //lines.add(line1);
                    
                        // Encontrou a linha com $SEPV:
                        
    
    //String[] read = lines.toArray(new String[0]);
            //for (String line : read) {
            if (line.startsWith("BGPV:")) {
                            String BGPV = line.split("BGPV:")[1].split("PLAYER:")[0].trim().replaceAll("\\s+", "");
                        if (BGPV.equals(str)) {
dialogshow = true;

/*if (line.contains("STOPBGM:")) {
                    
String stopbgm = line.split("STOPBGM:")[1].trim().replaceAll("\\s+", "");
                    if (stopbgm.equals(String.valueOf(1))) {
                        videoshow = true;
                    }
        }*/
                        // Verifique se contém $VIDEO: e $TIME:
                        if (line.contains("VIDEO:") && line.contains("TIME:")) {
                            // Extraia o nome do vídeo e a duração em segundos
                            String videoName = "null";
                            if (!line.contains("CPU:") && !line.contains("BACKNO:")) {
                            videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
                            }
                            int duration = Integer.parseInt(line.split("TIME:")[1].split("PAUSE:")[0].trim().replaceAll("\\s+", ""));
                            
                            if (line.contains("PLAYER:") && line.contains("CPU:")) {
    try {
        // Extrai os valores de PLAYER e CPU
        if (Utility.GetGlobalWork().getTCBM().PlayerType[0] == Integer.parseInt(line.split("PLAYER:")[1].split("CPU:")[0].trim().replaceAll("\\s+", ""))) {

        if (Utility.GetGlobalWork().getTCBM().PlayerType[1] == Integer.parseInt(line.split("CPU:")[1].split("BACKNO")[0].trim().replaceAll("\\s+", ""))) {

        if (Utility.GetGlobalWork().getTCBM().iBackNo == Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", ""))) {
        // Extrai o nome do vídeo
        videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
} else if (Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", "")) == -1) {
        videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
}
}
} else if (Integer.parseInt(line.split("PLAYER:")[1].split("CPU:")[0].trim().replaceAll("\\s+", "")) == -1 && Utility.GetGlobalWork().getTCBM().iBackNo == Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", ""))) {
       videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
} else if (Integer.parseInt(line.split("PLAYER:")[1].split("CPU:")[0].trim().replaceAll("\\s+", "")) == -1 && Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", "")) == -1) {
        videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
}
    } catch (Exception e) {
    }
}
if (new File(Path + videoName).exists()) {
                            final RelativeLayout myLayout = new RelativeLayout(context);
                myLayout.setLayoutParams(new ViewGroup.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT));
                        
                        final RelativeLayout.LayoutParams layoutParams = new RelativeLayout.LayoutParams(
        ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_TOP);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_LEFT);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);
layoutParams.addRule(RelativeLayout.CENTER_HORIZONTAL);
layoutParams.addRule(RelativeLayout.CENTER_VERTICAL);
layoutParams.addRule(RelativeLayout.CENTER_IN_PARENT);
if (line.contains("FRAMES")) {
imageView = new ImageView(((Activity) context));
        imageView.setLayoutParams(new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.MATCH_PARENT));
        imageView.setScaleType(ImageView.ScaleType.FIT_CENTER);
FRAME_DELAY = Integer.parseInt(line.split("FRAMES:")[1].split("F")[0].trim().replaceAll("\\s+", ""));
// Criação do RelativeLayout
final RelativeLayout myLayout2 = new RelativeLayout(context);

// Configuração de LayoutParams para ficar abaixo de glview
final RelativeLayout.LayoutParams layoutParams2 = new RelativeLayout.LayoutParams(
        ViewGroup.LayoutParams.MATCH_PARENT,
        ViewGroup.LayoutParams.MATCH_PARENT
);
layoutParams2.addRule(RelativeLayout.BELOW, Utility.GetGlobalWork().glview.getId());

// Aplicar LayoutParams no myLayout
myLayout2.setLayoutParams(layoutParams2);

                myLayout2.addView(imageView, layoutParams2);
                loadImages(videoName, ((Activity) context));
                startFrameDisplay(myLayout2);
return;
}
                // Crie um VideoView e adicione-o ao layout
                final VideoView videoView = new VideoView(context);
                videoView.setLayoutParams(new ViewGroup.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT));
                myLayout.addView(videoView, layoutParams);

                // Sete o caminho do vídeo e inicie a reprodução
                videoView.setVideoPath(Path + videoName);
                videoView.setOnPreparedListener(new MediaPlayer.OnPreparedListener() {
                    @Override
                    public void onPrepared(MediaPlayer vp) {
                        vp.setVolume(1f, 1f);
                        AudioManager audioManager =
                            (AudioManager) Utility.activ.getSystemService(Context.AUDIO_SERVICE);
                        audioManager.requestAudioFocus(
                                null,
                                AudioManager.STREAM_MUSIC,
                                AudioManager.AUDIOFOCUS_GAIN
                        );
                        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                            vp.setAudioAttributes(
                                    new AudioAttributes.Builder()
                                            .setUsage(AudioAttributes.USAGE_MEDIA)
                                            .setContentType(AudioAttributes.CONTENT_TYPE_MOVIE)
                                            .build()
                            );
                        } else {
                            vp.setAudioStreamType(AudioManager.STREAM_MUSIC);
                        }
                        videoView.start();
                    }
                });
                // Adicione o layout à Activity
              if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(0))) {
                        //pausegm = false;
                  ((Activity) context).getWindow().addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
                  ((Activity) context).addContentView(myLayout, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.MATCH_PARENT));
                  ((Activity) context).getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
                    VideoTime2(duration,myLayout,videoView);
                    dialogisshow = false;
}
}
if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(1))) {
    /*final AlertDialog.Builder builder = new AlertDialog.Builder(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
final AlertDialog videoDialog = builder.create();

((Activity) context).getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);*/
                    //pausegm = true;
    Dialog dialog = new Dialog(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
dialog.setContentView(myLayout);  

    //videoDialog.setCancelable(false);
    dialog.setCancelable(false);
   //videoDialog.show(); 
    dialog.show();
    dialogisshow = true;
                                //Thread.sleep(duration * 1000); // Pausar por 'duration' segundos
VideoTime(duration/*,videoDialog*/,dialog);
}
}
if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(2))) {
if (Build.VERSION.SDK_INT >= 28) {
    // Define as flags para estender as decorações da janela para o layout de corte da tela
((Activity) context).getWindow().setFlags(WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS, WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS);
    WindowManager.LayoutParams layoutParams2 = ((Activity) context).getWindow().getAttributes();
    layoutParams2.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
    ((Activity) context).getWindow().setAttributes(layoutParams2);
}
    
((Activity) context).getWindow().addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
                  ((Activity) context).addContentView(myLayout, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.MATCH_PARENT));
                  ((Activity) context).getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
                    VideoTime2(duration,myLayout,videoView);
                    dialogisshow = false;
                    videoView.setOnTouchListener(new View.OnTouchListener() {
    @Override
    public boolean onTouch(View v, MotionEvent event) {
        if (event.getAction() == MotionEvent.ACTION_DOWN) {
            if (videoView.isPlaying()) {
                videoView.stopPlayback();
                videoView.setVisibility(View.GONE);
                if (myLayout.getVisibility() == View.VISIBLE) {
    ViewGroup parent = (ViewGroup) myLayout.getParent();
    if (parent != null) {
        parent.removeView(myLayout);
    }
}
            }
            return true;
        }
        return false;
    }
});
}
}
if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(3))) {

    final Dialog dialog = new Dialog(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
dialog.setContentView(myLayout);  

    dialog.setCancelable(false);
    dialog.show();
    
    dialog.getWindow().setLayout(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT);

WindowManager.LayoutParams dialogp = ((Activity) context).getWindow().getAttributes();
    dialogp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
    dialog.getWindow().setAttributes(dialogp);

/*((Activity) context)*/videoView.setSystemUiVisibility(View.SYSTEM_UI_FLAG_LAYOUT_STABLE
        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
    
    dialogisshow = true;
    myLayout.setOnClickListener(new View.OnClickListener() {
    @Override
    public void onClick(View v) {
        dialog.dismiss();
        dialogshow = false;
        pausegm = false;
        dialogisshow = false;
    }
});
                                
VideoTime(duration,dialog);
}
}
                // Aguarde o término da reprodução e remova o layout
                videoView.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
                    @Override
                    public void onCompletion(MediaPlayer vp) {
                                 if (myLayout.getVisibility() == View.VISIBLE) {
    ViewGroup parent = (ViewGroup) myLayout.getParent();
    if (parent != null) {
        parent.removeView(myLayout);
    }
}
                                 dialogshow = false;
                                 //videoshow = false;
                                 //dialogisshow = false;
                                 //pausegm = false;
                                /*else if (line.contains("$PAUSE: 1")) {
                        videoDialog.dismiss();
                        }*/
                    }
                });
                }
                }
                }
                          }              
    //}
               }
               // Fechar o leitor após a conclusão
               //reader.close();
            } catch (Exception e) {
            e.printStackTrace();
            }
        }
    });
}
});
            }
            public static void VideoTime(final int duration,/* final AlertDialog videoDialog,*/ final Dialog dialog) {
         ExecutorService executor = Executors.newSingleThreadExecutor();
final Handler handler = new Handler(Looper.getMainLooper());

executor.execute(new Runnable() {
    @Override
    public void run() {
        // Background work here
        handler.postDelayed(new Runnable() {
            @Override
            public void run() {
                // UI Thread work here
                //videoDialog.dismiss();
                dialog.dismiss();
                dialogshow = false;
                SoundEffect.BGSE = "";
                SoundEffect.SEBG = -1;
                //dialogisshow = false;
                //videoshow = false;
                //pausegm = false;
            }
        },duration * 1000L);
    }
});
}
public static void VideoTime2(final int duration,final RelativeLayout myLayout,final VideoView videoView) {
         ExecutorService executor = Executors.newSingleThreadExecutor();
final Handler handler = new Handler(Looper.getMainLooper());

executor.execute(new Runnable() {
    @Override
    public void run() {
        // Background work here
        handler.postDelayed(new Runnable() {
            @Override
            public void run() {
                // UI Thread work here
                //videoDialog.dismiss();
                videoView.stopPlayback();
videoView.setVisibility(View.GONE);
                if (myLayout.getVisibility() == View.VISIBLE) {
    ViewGroup parent = (ViewGroup) myLayout.getParent();
    if (parent != null) {
        parent.removeView(myLayout);
    }
}
                SoundEffect.BGSE = "";
                SoundEffect.SEBG = -1;
                //videoshow = false;
                //pausegm = false;
            }
        },duration * 1000L);
    }
});
}
public static void VideoTimeFS(final int duration) {
    ExecutorService executor = Executors.newSingleThreadExecutor();
final Handler handler = new Handler(Looper.getMainLooper());

executor.execute(new Runnable() {
    @Override
    public void run() {
        // Background work here
        handler.postDelayed(new Runnable() {
            @Override
            public void run() {
                // UI Thread work here
                //videoshow = false;
                pausegm = false;
                dialogisshow = false;
                SoundEffect.BGSE = "";
                SoundEffect.SEBG = -1;
            }
        },duration * 1000L);
    }
});
    }
    
    public static void VideoBGSE(final String str,final int i,final Context context) {
    if (!(context != null && VideoIndex.hasBgSe(context, str, i))) return; // sem regra no Video.dac: não gasta thread nem leitura de arquivo
    ExecutorService executor = Executors.newSingleThreadExecutor();
final Handler handler = new Handler(Looper.getMainLooper());

executor.execute(new Runnable() {
    @Override
    public void run() {
        // Background work here
        handler.post(new Runnable() {
            @Override
            public void run() {
                //UI work here
                // Obtenha o caminho do arquivo
                try { 
                    String filePath = AndroidData.getFile(context, "Config/Video.dac").getAbsolutePath();
                    String Path = AndroidData.getFile(context, "").getAbsolutePath();
                    /*if (Build.VERSION.SDK_INT >= 30) { // Verifica se o SDK é maior ou igual a 24 (Nougat)
    StorageManager storageManager = (StorageManager) context.getSystemService(Context.STORAGE_SERVICE);
    filePath = String.format("%1s/%2s", storageManager.getPrimaryStorageVolume().getDirectory().getAbsolutePath(), "Documents/TFTB/Video.dac");
    Path = String.format("%1s/%2s", storageManager.getPrimaryStorageVolume().getDirectory().getAbsolutePath(), "Documents/TFTB/");
}*/
                    BufferedReader reader = new BufferedReader(new FileReader(filePath)); 
                    String line;
                    
                    //List<String> lines = new ArrayList<>();
            while ((line = reader.readLine()) != null) {
            //lines.add(line1);
                    
                        // Encontrou a linha com $SEPV:
                      
    //String[] read = lines.toArray(new String[0]);
            //for (String line : read) {
            if (line.startsWith("BGPV:") && line.contains("SEPV:")) {
                            String BGPV = line.split("BGPV:")[1].split("SEPV:")[0].trim().replaceAll("\\s+", "");
                            String SEPV = line.split("SEPV:")[1].split("PLAYER:")[0].trim().replaceAll("\\s+", "");
                        if (BGPV.equals(str) && SEPV.equals(String.valueOf(i))) {
dialogshow = true;

/*if (line.contains("STOPBGM:")) {
                    
String stopbgm = line.split("STOPBGM:")[1].trim().replaceAll("\\s+", "");
                    if (stopbgm.equals(String.valueOf(1))) {
                        videoshow = true;
                    }
        }*/
                        // Verifique se contém $VIDEO: e $TIME:
                        if (line.contains("VIDEO:") && line.contains("TIME:")) {
                            // Extraia o nome do vídeo e a duração em segundos
                            String videoName = "null";
                            if (!line.contains("CPU:") && !line.contains("BACKNO:")) {
                            videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
                            }
                            int duration = Integer.parseInt(line.split("TIME:")[1].split("PAUSE:")[0].trim().replaceAll("\\s+", ""));
                            
                            if (line.contains("PLAYER:") && line.contains("CPU:")) {
    try {
        // Extrai os valores de PLAYER e CPU
        if (Utility.GetGlobalWork().getTCBM().PlayerType[0] == Integer.parseInt(line.split("PLAYER:")[1].split("CPU:")[0].trim().replaceAll("\\s+", ""))) {

        if (Utility.GetGlobalWork().getTCBM().PlayerType[1] == Integer.parseInt(line.split("CPU:")[1].split("BACKNO")[0].trim().replaceAll("\\s+", ""))) {

        if (Utility.GetGlobalWork().getTCBM().iBackNo == Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", ""))) {
        // Extrai o nome do vídeo
        videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
} else if (Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", "")) == -1) {
        videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
}
}
} else if (Integer.parseInt(line.split("PLAYER:")[1].split("CPU:")[0].trim().replaceAll("\\s+", "")) == -1 && Utility.GetGlobalWork().getTCBM().iBackNo == Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", ""))) {
       videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
} else if (Integer.parseInt(line.split("PLAYER:")[1].split("CPU:")[0].trim().replaceAll("\\s+", "")) == -1 && Integer.parseInt(line.split("BACKNO:")[1].split("VIDEO:")[0].trim().replaceAll("\\s+", "")) == -1) {
        videoName = line.split("VIDEO:")[1].split("TIME:")[0].trim().replaceAll("\\s+", "");
}
    } catch (Exception e) {
    }
}
if (new File(Path + videoName).exists()) {
                            final RelativeLayout myLayout = new RelativeLayout(context);
                myLayout.setLayoutParams(new ViewGroup.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT));
                        
                        final RelativeLayout.LayoutParams layoutParams = new RelativeLayout.LayoutParams(
        ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_TOP);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_BOTTOM);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_LEFT);
layoutParams.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);
layoutParams.addRule(RelativeLayout.CENTER_HORIZONTAL);
layoutParams.addRule(RelativeLayout.CENTER_VERTICAL);
layoutParams.addRule(RelativeLayout.CENTER_IN_PARENT);
if (line.contains("FRAMES")) {
imageView = new ImageView(((Activity) context));
        imageView.setLayoutParams(new LinearLayout.LayoutParams(
                LinearLayout.LayoutParams.MATCH_PARENT,
                LinearLayout.LayoutParams.MATCH_PARENT));
        imageView.setScaleType(ImageView.ScaleType.FIT_CENTER);
FRAME_DELAY = Integer.parseInt(line.split("FRAMES:")[1].split("F")[0].trim().replaceAll("\\s+", ""));
// Criação do RelativeLayout
final RelativeLayout myLayout2 = new RelativeLayout(context);

// Configuração de LayoutParams para ficar abaixo de glview
final RelativeLayout.LayoutParams layoutParams2 = new RelativeLayout.LayoutParams(
        ViewGroup.LayoutParams.MATCH_PARENT,
        ViewGroup.LayoutParams.MATCH_PARENT
);
layoutParams2.addRule(RelativeLayout.BELOW, Utility.GetGlobalWork().glview.getId());

// Aplicar LayoutParams no myLayout
myLayout2.setLayoutParams(layoutParams2);

                myLayout2.addView(imageView, layoutParams2);
                loadImages(videoName, ((Activity) context));
                startFrameDisplay(myLayout2);
return;
} else {
}
                // Crie um VideoView e adicione-o ao layout
                final VideoView videoView = new VideoView(context);
                videoView.setLayoutParams(new ViewGroup.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT));
                myLayout.addView(videoView, layoutParams);

                // Sete o caminho do vídeo e inicie a reprodução
                videoView.setVideoPath(Path + videoName);
                videoView.setOnPreparedListener(new MediaPlayer.OnPreparedListener() {
                    @Override
                    public void onPrepared(MediaPlayer vp) {
                        vp.setVolume(1f, 1f);
                        AudioManager audioManager =
                            (AudioManager) Utility.activ.getSystemService(Context.AUDIO_SERVICE);
                        audioManager.requestAudioFocus(
                                null,
                                AudioManager.STREAM_MUSIC,
                                AudioManager.AUDIOFOCUS_GAIN
                        );
                        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                            vp.setAudioAttributes(
                                    new AudioAttributes.Builder()
                                            .setUsage(AudioAttributes.USAGE_MEDIA)
                                            .setContentType(AudioAttributes.CONTENT_TYPE_MOVIE)
                                            .build()
                            );
                        } else {
                            vp.setAudioStreamType(AudioManager.STREAM_MUSIC);
                        }
                        videoView.start();
                    }
                });
                // Adicione o layout à Activity
              if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(0))) {
                        //pausegm = false;
                  ((Activity) context).getWindow().addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
                  ((Activity) context).addContentView(myLayout, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.MATCH_PARENT));
                  ((Activity) context).getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
                    VideoTime2(duration,myLayout,videoView);
                    dialogisshow = false;
}
}
if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(1))) {
    /*final AlertDialog.Builder builder = new AlertDialog.Builder(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
final AlertDialog videoDialog = builder.create();

((Activity) context).getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);*/
                    //pausegm = true;
    Dialog dialog = new Dialog(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
dialog.setContentView(myLayout);  

    //videoDialog.setCancelable(false);
    dialog.setCancelable(false);
   //videoDialog.show(); 
    dialog.show();
    dialogisshow = true;
                                //Thread.sleep(duration * 1000); // Pausar por 'duration' segundos
VideoTime(duration/*,videoDialog*/,dialog);
}
}
if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(2))) {
if (Build.VERSION.SDK_INT >= 28) {
    // Define as flags para estender as decorações da janela para o layout de corte da tela
((Activity) context).getWindow().setFlags(WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS, WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS);
    WindowManager.LayoutParams layoutParams2 = ((Activity) context).getWindow().getAttributes();
    layoutParams2.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
    ((Activity) context).getWindow().setAttributes(layoutParams2);
}
    
((Activity) context).getWindow().addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
                  ((Activity) context).addContentView(myLayout, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,ViewGroup.LayoutParams.MATCH_PARENT));
                  ((Activity) context).getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
                    VideoTime2(duration,myLayout,videoView);
                    dialogisshow = false;
                    videoView.setOnTouchListener(new View.OnTouchListener() {
    @Override
    public boolean onTouch(View v, MotionEvent event) {
        if (event.getAction() == MotionEvent.ACTION_DOWN) {
            if (videoView.isPlaying()) {
                videoView.stopPlayback();
                videoView.setVisibility(View.GONE);
                if (myLayout.getVisibility() == View.VISIBLE) {
    ViewGroup parent = (ViewGroup) myLayout.getParent();
    if (parent != null) {
        parent.removeView(myLayout);
    }
}
                SoundEffect.BGSE = "";
                SoundEffect.SEBG = -1;
            }
            return true;
        }
        return false;
    }
});
}
}
if (line.contains("PAUSE:")) {
                    String pause = line.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                    if (pause.equals(String.valueOf(3))) {

    final Dialog dialog = new Dialog(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
dialog.setContentView(myLayout);  

    dialog.setCancelable(false);
    dialog.show();
    
    dialog.getWindow().setLayout(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT);

WindowManager.LayoutParams dialogp = ((Activity) context).getWindow().getAttributes();
    dialogp.layoutInDisplayCutoutMode = WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
    dialog.getWindow().setAttributes(dialogp);

/*((Activity) context)*/videoView.setSystemUiVisibility(View.SYSTEM_UI_FLAG_LAYOUT_STABLE
        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                    | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
    
    dialogisshow = true;
    myLayout.setOnClickListener(new View.OnClickListener() {
    @Override
    public void onClick(View v) {
        dialog.dismiss();
        dialogshow = false;
        pausegm = false;
        dialogisshow = false;
        SoundEffect.BGSE = "";
        SoundEffect.SEBG = -1;
    }
});
                                
VideoTime(duration,dialog);
}
}
                // Aguarde o término da reprodução e remova o layout
                videoView.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
                    @Override
                    public void onCompletion(MediaPlayer vp) {
                                 if (myLayout.getVisibility() == View.VISIBLE) {
    ViewGroup parent = (ViewGroup) myLayout.getParent();
    if (parent != null) {
        parent.removeView(myLayout);
    }
}
                                 dialogshow = false;
                                 SoundEffect.BGSE = "";
                                 SoundEffect.SEBG = -1;
                                 //videoshow = false;
                                 //dialogisshow = false;
                                 //pausegm = false;
                                /*else if (line.contains("$PAUSE: 1")) {
                        videoDialog.dismiss();
                        }*/
                    }
                });
                }
                }
                }
                        }                
    //}
               }
               // Fechar o leitor após a conclusão
               //reader.close();
            } catch (Exception e) {
            e.printStackTrace();
            }
        }
    });
}
});
            }

    private static void loadImages(String n, Context context) {
        if (n.contains(".mp4")) {
            n = n.replace(".mp4", "");
        }
        String folderPath = AndroidData.getFile(context, n).getAbsolutePath();
        File folder = new File(folderPath);

        if (folder.exists() && folder.isDirectory()) {
            File[] imageFiles = folder.listFiles();
            if (imageFiles != null) {
                Arrays.sort(imageFiles); // Ordena os arquivos
                for (File imageFile : imageFiles) {
                    if (imageFile.isFile() && (imageFile.getName().endsWith(".jpg") || imageFile.getName().endsWith(".png"))) { // Filtra apenas arquivos de imagem
                        Bitmap bitmap = BitmapFactory.decodeFile(imageFile.getAbsolutePath());
                        if (bitmap != null) {
                            imageBitmaps.add(bitmap);
                        }
                    }
                }
                if (imageBitmaps.isEmpty()) {
                    Toast.makeText(context, "Nenhuma imagem encontrada!", Toast.LENGTH_SHORT).show();
                }
            }
        }
    }

    private static void startFrameDisplay(final RelativeLayout myLayout2) {
        final Handler handler = new Handler();
        handler.postDelayed(new Runnable() {
            @Override
            public void run() {
                if (currentIndex < imageBitmaps.size()) {
                    imageView.setImageBitmap(imageBitmaps.get(currentIndex));
                    currentIndex++;
                    handler.postDelayed(this, FRAME_DELAY);
                } else {
                    // Finaliza a exibição após o último frame
                    imageView.setVisibility(View.INVISIBLE); // Oculta o ImageView ou faça outra ação
                    if (myLayout2.getVisibility() == View.VISIBLE) {
    ViewGroup parent = (ViewGroup) myLayout2.getParent();
    if (parent != null) {
        parent.removeView(myLayout2);
    }
}
                }
            }
        }, FRAME_DELAY);
    }
}
