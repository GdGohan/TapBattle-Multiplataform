package com.gdgohan.tapbattle.apk;

import java.io.File;
import java.io.FileOutputStream;
import java.io.OutputStreamWriter;
import java.io.BufferedWriter;

public class LogUtil {

    private static File LOG_FILE = null;
    private static boolean start = false;

    public static synchronized void log(String msg) {
        try {
            if (LOG_FILE == null) LOG_FILE = AndroidData.getFile(Utility.activ, "logcrash.txt");
            if (!LOG_FILE.getParentFile().exists())
                LOG_FILE.getParentFile().mkdirs();

            BufferedWriter w = new BufferedWriter(
                new OutputStreamWriter(
                    new FileOutputStream(LOG_FILE, start), "UTF-8"
                )
            );
            if (start == false) start = true;

            w.write(msg);
            w.write("\n");
            w.close();
        } catch (Exception e) {
            // não pode crashar nunca
            e.printStackTrace();
        }
    }
    
    public static synchronized void log2(String msg) {
        try {
            if (LOG_FILE == null) LOG_FILE = AndroidData.getFile(Utility.activ, "logError.txt");
            if (!LOG_FILE.getParentFile().exists())
                LOG_FILE.getParentFile().mkdirs();

            BufferedWriter w = new BufferedWriter(
                new OutputStreamWriter(
                    new FileOutputStream(LOG_FILE, start), "UTF-8"
                )
            );
            if (start == false) start = true;

            w.write(msg);
            w.write("\n");
            w.close();
        } catch (Exception e) {
            // não pode crashar nunca
            e.printStackTrace();
        }
    }
    
    public static synchronized void logDebug(String msg, String str) {
        try {
            if (LOG_FILE == null) LOG_FILE = AndroidData.getFile(Utility.activ, str + ".txt");
            if (!LOG_FILE.getParentFile().exists())
                LOG_FILE.getParentFile().mkdirs();

            BufferedWriter w = new BufferedWriter(
                new OutputStreamWriter(
                    new FileOutputStream(LOG_FILE, start), "UTF-8"
                )
            );
            if (start == false) start = true;

            w.write(msg);
            w.write("\n");
            w.close();
        } catch (Exception e) {
            // não pode crashar nunca
            e.printStackTrace();
        }
    }
}