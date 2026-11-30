/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.content.Context
 *  android.content.Intent
 */
package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.content.Intent;
import com.gdgohan.tapbattle.apk.SketchApplication;
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.io.Reader;

public class SketchLogger {
    private static volatile boolean isRunning;
    private static Thread loggerThread;

    static {
        loggerThread = new Thread(){

            /*
             * Unable to fully structure code
             * Enabled aggressive block sorting
             * Enabled unnecessary exception pruning
             * Enabled aggressive exception aggregation
             */
            @Override
            public void run() {
                SketchLogger.access$0(true);
                Runtime.getRuntime().exec("logcat -c");
                var5_1 = Runtime.getRuntime().exec("logcat");
                var2_2 = null;
                var1_5 = var2_2;
                var1_5 = var2_2;
                var1_5 = var2_2;
                var3_8 = new InputStreamReader(var5_1.getInputStream());
                var1_5 = var2_2;
                var4_7 = new BufferedReader((Reader)var3_8);
                var1_5 = var4_7.readLine();
                do {
                    SketchLogger.broadcastLog((String)var1_5);
                    if (!SketchLogger.access$1()) break;
                    var1_5 = var3_8 = var4_7.readLine();
                } while (var3_8 != null);
                if (SketchLogger.access$1()) {
                    SketchLogger.broadcastLog("Logger got killed. Restarting.");
                    SketchLogger.startLogging();
                } else {
                    SketchLogger.broadcastLog("Logger stopped.");
                }
                if (var4_7 == null) return;
                var1_5 = var2_2;
                var4_7.close();
                return;
                {
                    catch (Throwable var2_4) {
                        if (var1_5 == null) {
                            var1_5 = var2_4;
                        } else if (var1_5 != var2_4) {
                            var1_5.addSuppressed(var2_4);
                        }
                        try {
                            throw var1_5;
                        }
                        catch (Exception var1_6) {
                            SketchLogger.broadcastLog(var1_6.toString());
                            return;
                        }
                    }
                }
                catch (Throwable var2_3) {
                    if (var4_7 == null) ** GOTO lbl48
                    var1_5 = var2_3;
                    var4_7.close();
lbl48:
                    // 2 sources

                    var1_5 = var2_3;
                    throw var2_3;
                }
            }
        };
        isRunning = false;
    }

    static /* synthetic */ void access$0(boolean bl) {
        isRunning = bl;
    }

    static /* synthetic */ boolean access$1() {
        return isRunning;
    }

    public static void broadcastLog(String string2) {
        Context context = SketchApplication.getContext();
        Intent intent = new Intent();
        intent.setAction("com.sketchware.remod.ACTION_NEW_DEBUG_LOG");
        intent.putExtra("log", string2);
        intent.putExtra("packageName", context.getPackageName());
        context.sendBroadcast(intent);
    }

    public static void startLogging() {
        if (!isRunning) {
            loggerThread.start();
            return;
        }
        throw new IllegalStateException("Logger already running");
    }

    public static void stopLogging() {
        if (isRunning) {
            isRunning = false;
            SketchLogger.broadcastLog("Stopping logger by user request.");
            return;
        }
        throw new IllegalStateException("Logger not running");
    }
}

