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
import java.util.regex.Pattern;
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
import android.util.Log;
import java.util.concurrent.CountDownLatch;
import android.os.storage.StorageManager;
import android.os.storage.StorageVolume;
import java.util.concurrent.locks.ReentrantLock;

public class CharT extends Activity {

     public static volatile boolean check;
     public static volatile boolean z;
     public static final float[] synchrospeed = new float[2]; // um por jogador
     public static volatile int iPlayerNoT = 0;
     public static volatile String iPlayerSubT = null;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
    }
    
    // ---- regras de Config/CharTransformation.dac em cache ----
    //
    // Sintaxe (uma regra por linha, chaves em qualquer ordem depois de ACHAR):
    //   ACHAR:0 TCHAR:9 SYNCHROSPEED:0.5                     -> forma = char externo (char09.pac)
    //   ACHAR:0 SUBCHAR:00 SYNCHROSPEED:0.5                  -> forma = pasta "char00" DENTRO do pac do ACHAR
    //   ACHAR:0 ASUBCHAR:00 TCHAR:0 SYNCHRO:45 LIFE:80       -> regra que só vale enquanto está na subforma char00
    //   ACHAR:13 SUBCHAR:0 SYNCHRO:20 SYNCHROSPEED:1.15 AFTER-ANO:62  -> atendida a condição (SYNCHRO/LIFE), a troca só acontece
    //                                                                  quando a animação 62 do jogador acabar (AFTER-ANO ou AFTERANO)
    // SUBCHAR/ASUBCHAR aceitam "00", "0" ou "char00" (viram a pasta "char00") ou um nome livre (ex.: "ssj").
    private static final class TRule {
        int achar, tchar, life = -1, synchro = -1;
        String asub; // subforma de origem (null = só vale na forma "normal")
        String sub;  // subforma de destino (null = destino é o char externo tchar)
        float speed = 0;
        int afterAno = -1; // AFTER-ANO: só troca depois que a animação (ano) N do jogador terminar
        boolean dec; // tem SYNCHRO: ou LIFE: (regra disparada por gasto/dano)
    }

    /** Uma forma: char externo (sub == null) ou pasta dentro do pac do char. */
    static final class Form {
        final int ch;
        final String sub;
        Form(int ch, String sub) { this.ch = ch; this.sub = sub; }
        @Override public boolean equals(Object o) {
            if (!(o instanceof Form)) return false;
            Form f = (Form) o;
            return f.ch == ch && (sub == null ? f.sub == null : sub.equals(f.sub));
        }
        @Override public int hashCode() { return ch * 31 + (sub == null ? 0 : sub.hashCode()); }
        @Override public String toString() { return sub == null ? String.valueOf(ch) : ch + "/" + sub; }
    }

    private static final Pattern KV = Pattern.compile("([A-Za-z][A-Za-z\\-_]*):\\s*(\\S+)");

    private static final ArrayList<TRule> trules = new ArrayList<TRule>();
    private static final java.util.HashSet<String> subFolders = new java.util.HashSet<String>();
    private static long trulesStamp = Long.MIN_VALUE;

    /** "00" / "0" / "char00" -> "char00"; qualquer outro nome fica como está (minúsculo). */
    static String normSub(String v) {
        if (v == null) return null;
        v = v.trim().toLowerCase(java.util.Locale.ROOT);
        String d = v.startsWith("char") ? v.substring(4) : v;
        if (d.matches("\\d+")) return "char" + String.format(java.util.Locale.ROOT, "%02d", Integer.parseInt(d));
        return v.length() == 0 ? null : v;
    }

    /** Pastas de subforma conhecidas: o carregamento normal do pac ignora o que está dentro delas. */
    static synchronized boolean isSubFolder(String firstSegmentLower) {
        refreshRules();
        return firstSegmentLower.matches("char\\d+") || subFolders.contains(firstSegmentLower)
                || StoryChar.isStorySub(firstSegmentLower);
    }

    private static synchronized void refreshRules() {
        File f = AndroidData.getFile(Utility.activ, "Config/CharTransformation.dac");
        long m = f.isFile() ? f.lastModified() : -1L;
        if (m == trulesStamp) return;
        trulesStamp = m;
        trules.clear();
        subFolders.clear();
        if (m == -1L) return;
        BufferedReader reader = null;
        try {
            reader = new BufferedReader(new FileReader(f));
            String line;
            while ((line = reader.readLine()) != null) {
                line = line.trim();
                if (!line.startsWith("ACHAR:")) continue;
                try {
                    HashMap<String, String> kv = new HashMap<String, String>();
                    java.util.regex.Matcher mt = KV.matcher(line);
                    while (mt.find()) kv.put(mt.group(1).toUpperCase(java.util.Locale.ROOT), mt.group(2));
                    boolean hasT = kv.containsKey("TCHAR"), hasS = kv.containsKey("SUBCHAR");
                    if (hasT == hasS) { // nenhum ou os dois: regra inválida
                        Log.w("CharT", "use TCHAR ou SUBCHAR (um dos dois): " + line);
                        continue;
                    }
                    TRule r = new TRule();
                    r.achar = Integer.parseInt(kv.get("ACHAR"));
                    r.asub = normSub(kv.get("ASUBCHAR"));
                    if (hasS) {
                        r.sub = normSub(kv.get("SUBCHAR"));
                        if (r.sub == null) throw new NumberFormatException("SUBCHAR vazio");
                        r.tchar = r.achar; // a subforma pertence ao pac do próprio ACHAR
                    } else {
                        r.tchar = Integer.parseInt(kv.get("TCHAR"));
                    }
                    if (kv.containsKey("SYNCHRO")) r.synchro = Integer.parseInt(kv.get("SYNCHRO"));
                    if (kv.containsKey("LIFE")) r.life = Integer.parseInt(kv.get("LIFE"));
                    if (kv.containsKey("SYNCHROSPEED")) r.speed = Float.parseFloat(kv.get("SYNCHROSPEED"));
                    String aa = kv.containsKey("AFTER-ANO") ? kv.get("AFTER-ANO") : kv.get("AFTERANO");
                    if (aa != null) r.afterAno = Integer.parseInt(aa);
                    r.dec = kv.containsKey("SYNCHRO") || kv.containsKey("LIFE");
                    trules.add(r);
                    if (r.sub != null) subFolders.add(r.sub);
                    if (r.asub != null) subFolders.add(r.asub);
                } catch (RuntimeException e) {
                    Log.w("CharT", "linha inválida ignorada: " + line);
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        } finally {
            if (reader != null) try { reader.close(); } catch (IOException ignored) {}
        }
    }

    /** Todas as formas alcançáveis a partir de {@code base} (cadeias A->B->C, com subformas), sem incluir a própria base. */
    static synchronized java.util.LinkedHashSet<Form> formNodesFor(int base) {
        return formNodesFor(base, null);
    }

    /** Igual, partindo da subforma {@code startSub} (CPU do Story que já começa transformada). */
    static synchronized java.util.LinkedHashSet<Form> formNodesFor(int base, String startSub) {
        refreshRules();
        java.util.LinkedHashSet<Form> out = new java.util.LinkedHashSet<Form>();
        java.util.HashSet<String> seen = new java.util.HashSet<String>(); // por texto: no port em C o conjunto não usa Form.equals
        java.util.ArrayDeque<Form> q = new java.util.ArrayDeque<Form>();
        Form start = new Form(base, startSub);
        seen.add(base + "/" + (startSub == null ? "" : startSub));
        q.add(start);
        while (!q.isEmpty()) {
            Form a = q.poll();
            for (int k = 0; k < trules.size(); k++) {
                TRule r = trules.get(k);
                if (r.achar != a.ch) continue;
                if (r.asub == null ? a.sub != null : !r.asub.equals(a.sub)) continue;
                Form d = new Form(r.tchar, r.sub);
                if (seen.add(r.tchar + "/" + (r.sub == null ? "" : r.sub))) {
                    out.add(d);
                    q.add(d);
                }
            }
        }
        return out;
    }

    /** Só os chars externos alcançáveis (usado pelo ComboEngine; subformas herdam o id do char base). */
    static synchronized java.util.Set<Integer> formsFor(int base) {
        java.util.LinkedHashSet<Integer> out = new java.util.LinkedHashSet<Integer>();
        for (Form f : formNodesFor(base)) if (f.sub == null && f.ch != base) out.add(Integer.valueOf(f.ch));
        return out;
    }

    /**
     * Verifica se alguma transformação deve disparar. Roda na própria thread do jogo, sem
     * executor, sem Handler, sem espera ocupada e sem despejar todos os campos em log.txt
     * (isso era feito a CADA dano/gasto de sincronia). O arquivo só é relido se mudar.
     */
    public static boolean Back(final int i, final int i2, final boolean isDec) {
        check = false;
        try {
            refreshRules();
            final TCBManajer tcb = Utility.GetGlobalWork().getTCBM();
            final String cur = FormCache.curSub(i2);
            for (int k = 0; k < trules.size(); k++) {
                TRule r = trules.get(k);
                if (r.dec != isDec) continue;
                if (r.achar != FormCache.curChar(i2) || TCBManajer.LoadData[i2] != i) continue;
                if (r.asub == null ? cur != null : !r.asub.equals(cur)) continue; // forma atual != origem da regra
                if (!FormCache.has(i2, r.tchar, r.sub)) continue; // forma não pré-carregada: não dispara (e não muda estado)
                if ((r.life == -1 || tcb.Life[i2 - 3] <= r.life) && (r.synchro == -1 || tcb.Synchro[i2 - 3] <= r.synchro)) {
                    if (r.afterAno >= 0) { // condição atendida: arma e espera a animação (pollAfterAno dispara)
                        synchronized (pend) {
                            if (pend[i2 - 3] != r) {
                                pend[i2 - 3] = r;
                                pendSeen[i2 - 3] = false;
                            }
                        }
                        break;
                    }
                    iPlayerNoT = r.tchar;
                    iPlayerSubT = r.sub;
                    synchrospeed[i2 - 3] = r.speed;
                    check = true;
                    break;
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        return check;
    }

    // ---- AFTER-ANO: regra armada aguardando o fim da animação ----
    private static final TRule[] pend = new TRule[2];
    private static final boolean[] pendSeen = new boolean[2];

    /** Limpa as regras armadas (início de round / fim de luta). */
    public static void resetPending() {
        synchronized (pend) {
            pend[0] = pend[1] = null;
            pendSeen[0] = pendSeen[1] = false;
        }
    }

    /**
     * Chamar todo frame de luta, uma vez por jogador (slot 0/1).
     * Retorna 0 = nada; 1 = disparou regra com SYNCHRO/LIFE; 2 = disparou regra de fim de angry (sem SYNCHRO/LIFE).
     * Quando dispara, deixa check=true: o chamador executa CharT.initT(slot + 3).
     */
    public static int pollAfterAno(int slot) {
        TRule r;
        synchronized (pend) {
            r = pend[slot];
        }
        if (r == null) return 0;
        try {
            String cur = FormCache.curSub(slot + 3);
            // a forma mudou por outro caminho: a regra armada não vale mais
            if (FormCache.curChar(slot + 3) != r.achar || (r.asub == null ? cur != null : !r.asub.equals(cur))
                    || !FormCache.has(slot + 3, r.tchar, r.sub)) {
                synchronized (pend) { pend[slot] = null; }
                return 0;
            }
            TCB t = TCBManajer.tcbPlayer[slot];
            ObjReq o = t != null ? t.obj : null;
            if (o == null) return 0;
            boolean fire = false;
            // Só dispara DEPOIS que o ano deixou de estar ativo (nunca durante a animação).
            // wActFlag&2 não serve: a flag acende durante o ano (ex.: a cada ciclo/loop) e disparava cedo demais.
            if (o.ano == r.afterAno) {
                pendSeen[slot] = true;             // ano ativo: só marca que já passou por ele e espera
            } else if (pendSeen[slot] && (o.ano == 0 || o.ano == 1)) {
                fire = true;                       // o ano não está mais ativo (acabou/foi encadeado/cancelado)
            }
            if (!fire) return 0;
            synchronized (pend) { pend[slot] = null; }
            iPlayerNoT = r.tchar;
            iPlayerSubT = r.sub;
            synchrospeed[slot] = r.speed;
            check = true;
            return r.dec ? 1 : 2;
        } catch (Exception e) {
            e.printStackTrace();
            synchronized (pend) { pend[slot] = null; }
            return 0;
        }
    }

    public static boolean initT(int i) {
        if (check) {
            check = false;
            return Utility.GetGlobalWork().getTCBM().SwitchCharacter(Utility.GetGlobalWork(), i, iPlayerNoT, iPlayerSubT, false);
        }
        return false;
    }

    public static String getLineSplit(String line, String str, String str2) {
        return line.split(str)[1].split(str2)[0].trim().replaceAll("\\s+", "");
    }
    
    public static String checkT(String line) {
        if (!line.contains("SYNCHRO") && !line.contains("LIFE")) line = line.split("TCHAR:")[1].trim().replaceAll("\\s+", "");
        else if (line.contains("SYNCHRO:")) line = line.split("TCHAR:")[1].split("SYNCHRO:")[0].trim().replaceAll("\\s+", "");
        else if (line.contains("SYNCHROSPEED:")) line = line.split("TCHAR:")[1].split("SYNCHROSPEED:")[0].trim().replaceAll("\\s+", "");
        else line = line.split("TCHAR:")[1].split("LIFE:")[0].trim().replaceAll("\\s+", "");
        return line;
    }

    private static int getMaxTChar(Context context) {
        int max = 0;
    
        try {
            String filePath = AndroidData.getFile(context, "Config/CharTransformation.dac").getAbsolutePath();
    
            BufferedReader reader = new BufferedReader(new FileReader(filePath));
            String line;
    
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("ACHAR:")) {
                    max++;
                }
            }
            reader.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    
        return max;
    }

    public static GameData[] InitTransformations(GlobalWork var1) {
      try {
        GameData[] t = new GameData[getMaxTChar(Utility.activ)];
        for (int i = 0; i < t.length; i++) {
            t[i] = new GameData();
            String filePath = AndroidData.getFile(Utility.activ, "Config/CharTransformation.dac").getAbsolutePath();
            BufferedReader reader = new BufferedReader(new FileReader(filePath));
            String line;
            int i2 = 0;
            while ((line = reader.readLine()) != null) {
                if (i2 >= i) {
                    i2 = Integer.parseInt(checkT(line));
                    break;
                }
                i2++;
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
      Utility.showToast("InitTransformation: " + e.toString());
      LogUtil.log("InitTransformation: " + e.toString());
      return null;
      }
   }

    public static void saveLogToFile(String message, boolean z, Context context) {
        try {
            /*if (Build.VERSION.SDK_INT >= 30) { // Verifica se o SDK é maior ou igual a 24 (Nougat)
    StorageManager storageManager = (StorageManager) context.getSystemService(Context.STORAGE_SERVICE);
    logFilePath = String.format("%1s/%2s", storageManager.getPrimaryStorageVolume().getDirectory().getAbsolutePath(), "Documents/TFTB/log.txt");
}*/
            File logFile = Utility.getFile("log.txt");
            
            // Cria o arquivo log.txt se ele não existir
            if (!logFile.exists()) {
                logFile.createNewFile();
            }

            // Escreve a mensagem no arquivo log.txt
            BufferedWriter writer = new BufferedWriter(new FileWriter(logFile, z)); // 'true' para adicionar ao arquivo, não sobrescrever
            writer.write(message);
            writer.newLine();
            writer.close();
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
    
    public static void logAllIntValues(TCBManajer tcbmanajer2, Context context) {
    // Usa um StringBuilder para construir a mensagem de log
    StringBuilder logMessage = new StringBuilder();
    //logMessage.append("Values of Integer Variables:\n");
/*
    // Adiciona cada variável ao log
    logMessage.append("ClearTime: ").append(tcbmanajer2.ClearTime).append("\n");
    logMessage.append("EventHitStop: ").append(tcbmanajer2.EventHitStop).append("\n");
    logMessage.append("LoadingDataMax: ").append(tcbmanajer2.LoadingDataMax).append("\n");
    logMessage.append("LoadingDataPos: ").append(tcbmanajer2.LoadingDataPos).append("\n");
    logMessage.append("RoundLose: ").append(tcbmanajer2.RoundLose).append("\n");
    logMessage.append("StageLose: ").append(tcbmanajer2.StageLose).append("\n");
    logMessage.append("StageWin: ").append(tcbmanajer2.StageWin).append("\n");
    logMessage.append("TotalTime: ").append(tcbmanajer2.TotalTime).append("\n");
    logMessage.append("_cameraPrio: ").append(tcbmanajer2._cameraPrio).append("\n");
    logMessage.append("_commandButtonTmp: ").append(tcbmanajer2._commandButtonTmp).append("\n");
    logMessage.append("cstatusCount: ").append(tcbmanajer2.cstatusCount).append("\n");
    logMessage.append("iAC_Pos: ").append(tcbmanajer2.iAC_Pos).append("\n");
    logMessage.append("iActionZoomFrame: ").append(tcbmanajer2.iActionZoomFrame).append("\n");
    logMessage.append("iActionZoomH: ").append(tcbmanajer2.iActionZoomH).append("\n");
    logMessage.append("iActionZoomW: ").append(tcbmanajer2.iActionZoomW).append("\n");
    logMessage.append("iActionZoomX: ").append(tcbmanajer2.iActionZoomX).append("\n");
    logMessage.append("iActionZoomY: ").append(tcbmanajer2.iActionZoomY).append("\n");
    logMessage.append("iAppVersion: ").append(tcbmanajer2.iAppVersion).append("\n");
    logMessage.append("iBTDataSet: ").append(tcbmanajer2.iBTDataSet).append("\n");
    logMessage.append("iBTDataSetType: ").append(tcbmanajer2.iBTDataSetType).append("\n");
    logMessage.append("iBTErrMess: ").append(tcbmanajer2.iBTErrMess).append("\n");
    logMessage.append("iBTJoyCount: ").append(tcbmanajer2.iBTJoyCount).append("\n");
    logMessage.append("iBTReadDataBufIndex: ").append(tcbmanajer2.iBTReadDataBufIndex).append("\n");
    logMessage.append("iBTReadDataIndex: ").append(tcbmanajer2.iBTReadDataIndex).append("\n");
    logMessage.append("iBTReadDataNowIndex: ").append(tcbmanajer2.iBTReadDataNowIndex).append("\n");
    logMessage.append("iBTSkipCount: ").append(tcbmanajer2.iBTSkipCount).append("\n");
    logMessage.append("iBTSkipType: ").append(tcbmanajer2.iBTSkipType).append("\n");
    logMessage.append("iBackKeyType: ").append(tcbmanajer2.iBackKeyType).append("\n");
    logMessage.append("iBackMode: ").append(tcbmanajer2.iBackMode).append("\n");
    logMessage.append("iBackNo: ").append(tcbmanajer2.iBackNo).append("\n");
    logMessage.append("iBackNo2: ").append(tcbmanajer2.iBackNo2).append("\n");
    logMessage.append("iBackShake: ").append(tcbmanajer2.iBackShake).append("\n");
    logMessage.append("iBackShakeType: ").append(tcbmanajer2.iBackShakeType).append("\n");
    logMessage.append("iBackXAdd: ").append(tcbmanajer2.iBackXAdd).append("\n");
    logMessage.append("iBackXOffset: ").append(tcbmanajer2.iBackXOffset).append("\n");
    logMessage.append("iBackXPos: ").append(tcbmanajer2.iBackXPos).append("\n");
    logMessage.append("iBackXScroll: ").append(tcbmanajer2.iBackXScroll).append("\n");
    logMessage.append("iBackXSize: ").append(tcbmanajer2.iBackXSize).append("\n");
    logMessage.append("iBackYOffset: ").append(tcbmanajer2.iBackYOffset).append("\n");
    logMessage.append("iBackYPos: ").append(tcbmanajer2.iBackYPos).append("\n");
    logMessage.append("iBackYScroll: ").append(tcbmanajer2.iBackYScroll).append("\n");
    logMessage.append("iBallPreviewPage: ").append(tcbmanajer2.iBallPreviewPage).append("\n");
    logMessage.append("iBaseXPos: ").append(tcbmanajer2.iBaseXPos).append("\n");
    logMessage.append("iBinarySize: ").append(tcbmanajer2.iBinarySize).append("\n");
    logMessage.append("iBinaryType: ").append(tcbmanajer2.iBinaryType).append("\n");
    logMessage.append("iBluetoothMode: ").append(tcbmanajer2.iBluetoothMode).append("\n");
    logMessage.append("iBossNo: ").append(tcbmanajer2.iBossNo).append("\n");
    logMessage.append("iBossTextType: ").append(tcbmanajer2.iBossTextType).append("\n");
    logMessage.append("iCPUDist: ").append(tcbmanajer2.iCPUDist).append("\n");
    logMessage.append("iCPURandCnt: ").append(tcbmanajer2.iCPURandCnt).append("\n");
    logMessage.append("iCameraLock: ").append(tcbmanajer2.iCameraLock).append("\n");
    logMessage.append("iCardAutoBaseIndex: ").append(tcbmanajer2.iCardAutoBaseIndex).append("\n");
    logMessage.append("iCardAutoCostMax: ").append(tcbmanajer2.iCardAutoCostMax).append("\n");
    logMessage.append("iCardAutoSrcIndex: ").append(tcbmanajer2.iCardAutoSrcIndex).append("\n");
    logMessage.append("iCardAutoType: ").append(tcbmanajer2.iCardAutoType).append("\n");
    logMessage.append("iCardBufCount: ").append(tcbmanajer2.iCardBufCount).append("\n");
    logMessage.append("iCardBufVal: ").append(tcbmanajer2.iCardBufVal).append("\n");
    logMessage.append("iCardCountSv: ").append(tcbmanajer2.iCardCountSv).append("\n");
    logMessage.append("iCardPreviewMode: ").append(tcbmanajer2.iCardPreviewMode).append("\n");
    logMessage.append("iCharCountSv: ").append(tcbmanajer2.iCharCountSv).append("\n");
    logMessage.append("iChrSelectMode: ").append(tcbmanajer2.iChrSelectMode).append("\n");
    logMessage.append("iChrSelectPlayer: ").append(tcbmanajer2.iChrSelectPlayer).append("\n");
    logMessage.append("iClipYPos: ").append(tcbmanajer2.iClipYPos).append("\n");
    logMessage.append("iClipYSize: ").append(tcbmanajer2.iClipYSize).append("\n");
    logMessage.append("iClrB: ").append(tcbmanajer2.iClrB).append("\n");
    logMessage.append("iClrG: ").append(tcbmanajer2.iClrG).append("\n");
    logMessage.append("iClrR: ").append(tcbmanajer2.iClrR).append("\n");
    logMessage.append("iDemoPushXPos: ").append(tcbmanajer2.iDemoPushXPos).append("\n");
    logMessage.append("iDemoPushYPos: ").append(tcbmanajer2.iDemoPushYPos).append("\n");
    logMessage.append("iDifficulty: ").append(tcbmanajer2.iDifficulty).append("\n");
    logMessage.append("iDistMiddle: ").append(tcbmanajer2.iDistMiddle).append("\n");
    logMessage.append("iDistMiddleAir: ").append(tcbmanajer2.iDistMiddleAir).append("\n");
    logMessage.append("iDistNear: ").append(tcbmanajer2.iDistNear).append("\n");
    logMessage.append("iDistNearAir: ").append(tcbmanajer2.iDistNearAir).append("\n");
    logMessage.append("iDrawAlpha: ").append(tcbmanajer2.iDrawAlpha).append("\n");
    logMessage.append("iDrawLoadingOffset: ").append(tcbmanajer2.iDrawLoadingOffset).append("\n");
    logMessage.append("iDrawLoadingOffsetCount: ").append(tcbmanajer2.iDrawLoadingOffsetCount).append("\n");
    logMessage.append("iDrawObjFlag: ").append(tcbmanajer2.iDrawObjFlag).append("\n");
    logMessage.append("iDrawObjNum: ").append(tcbmanajer2.iDrawObjNum).append("\n");
    logMessage.append("iDrawSkip: ").append(tcbmanajer2.iDrawSkip).append("\n");
    logMessage.append("iDrawXZoom: ").append(tcbmanajer2.iDrawXZoom).append("\n");
    logMessage.append("iDrawYZoom: ").append(tcbmanajer2.iDrawYZoom).append("\n");
    logMessage.append("iEncountType: ").append(tcbmanajer2.iEncountType).append("\n");
    logMessage.append("iEventStatus: ").append(tcbmanajer2.iEventStatus).append("\n");
    logMessage.append("iExchangeMode: ").append(tcbmanajer2.iExchangeMode).append("\n");
    logMessage.append("iExtCount: ").append(tcbmanajer2.iExtCount).append("\n");
    logMessage.append("iExtOn: ").append(tcbmanajer2.iExtOn).append("\n");
    logMessage.append("iFade: ").append(tcbmanajer2.iFade).append("\n");
    logMessage.append("iFadeB: ").append(tcbmanajer2.iFadeB).append("\n");
    logMessage.append("iFadeBack: ").append(tcbmanajer2.iFadeBack).append("\n");
    logMessage.append("iFadeG: ").append(tcbmanajer2.iFadeG).append("\n");
    logMessage.append("iFadeR: ").append(tcbmanajer2.iFadeR).append("\n");
    logMessage.append("iFileSize: ").append(tcbmanajer2.iFileSize).append("\n");
    logMessage.append("iFocusTarget: ").append(tcbmanajer2.iFocusTarget).append("\n");
    logMessage.append("iGetCardNo: ").append(tcbmanajer2.iGetCardNo).append("\n");
    logMessage.append("iHitXPos: ").append(tcbmanajer2.iHitXPos).append("\n");
    logMessage.append("iHitYPos: ").append(tcbmanajer2.iHitYPos).append("\n");
    logMessage.append("iJoyBufCount: ").append(tcbmanajer2.iJoyBufCount).append("\n");
    logMessage.append("iJoyWorkCount: ").append(tcbmanajer2.iJoyWorkCount).append("\n");
    logMessage.append("iKeylockStatus: ").append(tcbmanajer2.iKeylockStatus).append("\n");
    logMessage.append("iLanguage: ").append(tcbmanajer2.iLanguage).append("\n");
    logMessage.append("iLoadingType: ").append(tcbmanajer2.iLoadingType).append("\n");
    logMessage.append("iLoopCounter: ").append(tcbmanajer2.iLoopCounter).append("\n");
    logMessage.append("iMapWidthMax: ").append(tcbmanajer2.iMapWidthMax).append("\n");
    logMessage.append("iMarkVisible: ").append(tcbmanajer2.iMarkVisible).append("\n");
    logMessage.append("iMissionClear: ").append(tcbmanajer2.iMissionClear).append("\n");
    logMessage.append("iMissionJoyFillter: ").append(tcbmanajer2.iMissionJoyFillter).append("\n");
    logMessage.append("iMissionPross: ").append(tcbmanajer2.iMissionPross).append("\n");
    logMessage.append("iMissionSubPross: ").append(tcbmanajer2.iMissionSubPross).append("\n");
    logMessage.append("iNetModeNo: ").append(tcbmanajer2.iNetModeNo).append("\n");
    logMessage.append("iNetTargetRetryTime: ").append(tcbmanajer2.iNetTargetRetryTime).append("\n");
    logMessage.append("iNetworkResult: ").append(tcbmanajer2.iNetworkResult).append("\n");
    logMessage.append("iNewsEnd: ").append(tcbmanajer2.iNewsEnd).append("\n");
    logMessage.append("iNumDifficulty: ").append(tcbmanajer2.iNumDifficulty).append("\n");
    logMessage.append("iPlatform: ").append(tcbmanajer2.iPlatform).append("\n");
    logMessage.append("iPlayBGMNo: ").append(tcbmanajer2.iPlayBGMNo).append("\n");
    logMessage.append("iPlayMode: ").append(tcbmanajer2.iPlayMode).append("\n");
    logMessage.append("iPlayMovieReq: ").append(tcbmanajer2.iPlayMovieReq).append("\n");
    logMessage.append("iPlayerNo: ").append(tcbmanajer2.iPlayerNo).append("\n");
    logMessage.append("iPushTarget: ").append(tcbmanajer2.iPushTarget).append("\n");
    logMessage.append("iPushTimer: ").append(tcbmanajer2.iPushTimer).append("\n");
    logMessage.append("iRangeBulletGuard: ").append(tcbmanajer2.iRangeBulletGuard).append("\n");
    logMessage.append("iReqSECount: ").append(tcbmanajer2.iReqSECount).append("\n");
    logMessage.append("iReqSENo: ").append(tcbmanajer2.iReqSENo).append("\n");
    logMessage.append("iReturnTask: ").append(tcbmanajer2.iReturnTask).append("\n");
    logMessage.append("iRound: ").append(tcbmanajer2.iRound).append("\n");
    logMessage.append("iRushType: ").append(tcbmanajer2.iRushType).append("\n");
    logMessage.append("iScoreClearCounter: ").append(tcbmanajer2.iScoreClearCounter).append("\n");
    logMessage.append("iScreenX: ").append(tcbmanajer2.iScreenX).append("\n");
    logMessage.append("iScreenY: ").append(tcbmanajer2.iScreenY).append("\n");
    logMessage.append("iScrollTarget: ").append(tcbmanajer2.iScrollTarget).append("\n");
    logMessage.append("iSelectCard: ").append(tcbmanajer2.iSelectCard).append("\n");
    logMessage.append("iSelectCardResult: ").append(tcbmanajer2.iSelectCardResult).append("\n");
    logMessage.append("iSelectMenu: ").append(tcbmanajer2.iSelectMenu).append("\n");
    logMessage.append("iSentenceNum: ").append(tcbmanajer2.iSentenceNum).append("\n");
    logMessage.append("iSkipCounter: ").append(tcbmanajer2.iSkipCounter).append("\n");
    logMessage.append("iSkipFrame: ").append(tcbmanajer2.iSkipFrame).append("\n");
    logMessage.append("iSkipSpeed: ").append(tcbmanajer2.iSkipSpeed).append("\n");
    logMessage.append("iSleepMin: ").append(tcbmanajer2.iSleepMin).append("\n");
    logMessage.append("iSmapReturnCur: ").append(tcbmanajer2.iSmapReturnCur).append("\n");
    logMessage.append("iSmapReturnMD: ").append(tcbmanajer2.iSmapReturnMD).append("\n");
    logMessage.append("iSmokeEffectNumber: ").append(tcbmanajer2.iSmokeEffectNumber).append("\n");
    logMessage.append("iStage: ").append(tcbmanajer2.iStage).append("\n");
    logMessage.append("iStageBGM: ").append(tcbmanajer2.iStageBGM).append("\n");
    logMessage.append("iStageCPU: ").append(tcbmanajer2.iStageCPU).append("\n");
    logMessage.append("iStageMax: ").append(tcbmanajer2.iStageMax).append("\n");
    logMessage.append("iStagePoint: ").append(tcbmanajer2.iStagePoint).append("\n");
    logMessage.append("iStringXpos: ").append(tcbmanajer2.iStringXpos).append("\n");
    logMessage.append("iSystemFix: ").append(tcbmanajer2.iSystemFix).append("\n");
    logMessage.append("iTaskLoop: ").append(tcbmanajer2.iTaskLoop).append("\n");
    logMessage.append("iTaskSleep: ").append(tcbmanajer2.iTaskSleep).append("\n");
    logMessage.append("iTextEnd: ").append(tcbmanajer2.iTextEnd).append("\n");
    logMessage.append("iTimer: ").append(tcbmanajer2.iTimer).append("\n");
    logMessage.append("iTimingStatus: ").append(tcbmanajer2.iTimingStatus).append("\n");
    logMessage.append("iTouchStatus: ").append(tcbmanajer2.iTouchStatus).append("\n");
    logMessage.append("iTouchesCommandCount: ").append(tcbmanajer2.iTouchesCommandCount).append("\n");
    logMessage.append("iVibration: ").append(tcbmanajer2.iVibration).append("\n");
    logMessage.append("iZoomBase: ").append(tcbmanajer2.iZoomBase).append("\n");
    logMessage.append("iZoomXCenter: ").append(tcbmanajer2.iZoomXCenter).append("\n");
    logMessage.append("iZoomYCenter: ").append(tcbmanajer2.iZoomYCenter).append("\n");
    logMessage.append("mti: ").append(tcbmanajer2.mti).append("\n");
    logMessage.append("pushButtonCounter: ").append(tcbmanajer2.pushButtonCounter).append("\n");
    logMessage.append("wSystemFlag: ").append(tcbmanajer2.wSystemFlag).append("\n");
*/
    Field[] fields = TCBManajer.class.getDeclaredFields();

        for (Field field : fields) {
            try {
                field.setAccessible(true); // Permite acesso a campos privados
                
                // Verifica se o campo é do tipo int
                if (field.getType().equals(int.class)) {
                    int value = field.getInt(tcbmanajer2); // Obtém o valor do campo
                    logMessage.append(field.getName()).append(": ").append(value).append("\n");
                }
                // Verifica se o campo é um array de inteiros
                else if (field.getType().equals(int[].class)) {
                    int[] array = (int[]) field.get(tcbmanajer2); // Obtém o valor do campo
                    logMessage.append(field.getName()).append(": ").append(Arrays.toString(array)).append("\n");
                }
                else if (field.getType().equals(int[][].class)) {
                    int[][] array = (int[][]) field.get(tcbmanajer2); // Obtém o valor do campo
                    logMessage.append(field.getName()).append(": ").append(Arrays.deepToString(array)).append("\n");
                }
                else if (field.getType().equals(byte[].class)) {
                    byte[] array = (byte[]) field.get(tcbmanajer2); // Obtém o valor do campo
                    logMessage.append(field.getName()).append(": ").append(Arrays.toString(array)).append("\n");
                }
                else if (field.getType().equals(byte[][].class)) {
                    byte[][] array = (byte[][]) field.get(tcbmanajer2); // Obtém o valor do campo
                    logMessage.append(field.getName()).append(": ").append(Arrays.deepToString(array)).append("\n");
                }
            } catch (IllegalAccessException e) {
                logMessage.append(field.getName()).append(": [Acesso Negado]\n");
            }
        }
    // Salva o log em um arquivo
    saveLogToFile(logMessage.toString(), false, context);
}
}
