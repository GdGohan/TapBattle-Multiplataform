package com.gdgohan.tapbattle.apk;

import java.io.File;
import java.io.FileOutputStream;

/**
 * Log de diagnostico do video como textura. Grava em videolog.txt (mesma pasta do logcrash.txt)
 * em lotes (no maximo 1 gravacao por segundo) e tambem manda para o logcat (tag VideoLog).
 * Limitado a ~400 KB por execucao. Para desligar: DEBUG = false.
 */
public class VideoLog {
    public static boolean DEBUG = false;
    private static final StringBuilder sb = new StringBuilder();
    private static final long T0 = System.currentTimeMillis();
    private static long lastFlush = 0;
    private static boolean first = true;
    private static int bytes = 0;

    private VideoLog() {}

    static synchronized void log(String m) {
        if (!DEBUG || bytes > 400000) return;
        String line = (System.currentTimeMillis() - T0) + " " + m + "\n";
        sb.append(line);
        bytes += line.length();
        android.util.Log.i("VideoLog", m);
        if (System.currentTimeMillis() - lastFlush > 1000 || sb.length() > 4096) flush();
    }

    static synchronized void flush() {
        lastFlush = System.currentTimeMillis();
        if (sb.length() == 0) return;
        try {
            File f = AndroidData.getFile(Utility.activ, "videolog.txt");
            File dir = f.getParentFile();
            if (dir != null && !dir.exists()) dir.mkdirs();
            FileOutputStream o = new FileOutputStream(f, !first);
            first = false;
            try { o.write(sb.toString().getBytes("UTF-8")); } finally { o.close(); }
        } catch (Throwable ignored) {
            // diagnostico nunca pode derrubar o jogo
        }
        sb.setLength(0);
    }
}
