/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  android.app.AlarmManager
 *  android.app.Application
 *  android.app.PendingIntent
 *  android.content.Context
 *  android.content.Intent
 *  android.os.Process
 *  android.util.Log
 */
package com.gdgohan.tapbattle.apk;

import android.app.AlarmManager;
import android.app.Application;
import android.app.PendingIntent;
import android.content.Context;
import android.content.Intent;
import android.os.Process;
import android.util.Log;
import com.gdgohan.tapbattle.apk.DebugActivity;
import com.gdgohan.tapbattle.apk.SketchLogger;

public class SketchApplication
extends Application {
    private static Context mApplicationContext;
    private Thread.UncaughtExceptionHandler uncaughtExceptionHandler;

    public static Context getContext() {
        return mApplicationContext;
    }

    public void onCreate() {
        mApplicationContext = this.getApplicationContext();
        this.uncaughtExceptionHandler = Thread.getDefaultUncaughtExceptionHandler();
        Thread.setDefaultUncaughtExceptionHandler(new Thread.UncaughtExceptionHandler(this){
            final SketchApplication this$0;
            {
                this.this$0 = sketchApplication;
            }

            @Override
            public void uncaughtException(Thread thread, Throwable throwable) {
                Intent intent = new Intent(this.this$0.getApplicationContext(), DebugActivity.class);
                intent.setFlags(32768);
                intent.putExtra("error", Log.getStackTraceString((Throwable)throwable));
                intent = PendingIntent.getActivity((Context)this.this$0.getApplicationContext(), (int)11111, (Intent)intent, (int)0x40000000);
                ((AlarmManager)this.this$0.getSystemService("alarm")).set(2, 1000L, (PendingIntent)intent);
                SketchLogger.broadcastLog(Log.getStackTraceString((Throwable)throwable));
                Process.killProcess((int)Process.myPid());
                System.exit(1);
                this.this$0.uncaughtExceptionHandler.uncaughtException(thread, throwable);
            }
        });
        SketchLogger.startLogging();
        super.onCreate();
    }
}

