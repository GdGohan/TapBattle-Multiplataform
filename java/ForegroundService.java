package com.gdgohan.tapbattle.apk;

import android.app.Service;
import android.app.Notification;
import android.app.NotificationChannel;
import android.app.NotificationManager;
import android.content.Intent;
import android.os.Build;
import android.os.IBinder;

public class ForegroundService extends Service {

    private static final int NOTIFICATION_ID = 1;
    private static final String CHANNEL_ID = "canal_service";
    private volatile boolean rodando = true;
    private Thread worker;

    @Override
    public void onCreate() {
        super.onCreate();
        criarCanalNotificacao();
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {

        Notification notification = criarNotificacao();
        startForeground(NOTIFICATION_ID, notification);

        // Uma unica thread (antes: uma nova a cada onStartCommand), daemon para nunca segurar o processo
        if (worker == null || !worker.isAlive()) {
            rodando = true;
            worker = new Thread(new Runnable() {
                @Override
                public void run() {
                    while (rodando) {
                        try {
                            Thread.sleep(5000);
                            // tarefa em segundo plano
                        } catch (InterruptedException e) {
                            break;
                        }
                    }
                }
            });
            worker.setDaemon(true);
            worker.start();
        }

        // NOT_STICKY: se o sistema matar o processo, o servico NAO ressuscita o app sozinho
        return START_NOT_STICKY;
    }

    @Override
    public void onDestroy() {
        rodando = false;
        if (worker != null) worker.interrupt();
        super.onDestroy();
    }

    /** Usuario fechou o app pelos recentes: encerra servico e processo (senao o Android os mantem vivos). */
    @Override
    public void onTaskRemoved(Intent rootIntent) {
        rodando = false;
        try { stopForeground(true); } catch (Throwable ignored) {}
        stopSelf();
        VideoTexture.releaseAll();
        super.onTaskRemoved(rootIntent);
        android.os.Process.killProcess(android.os.Process.myPid());
    }

    @Override
    public IBinder onBind(Intent intent) {
        return null;
    }

    // =============================
    // NOTIFICAÇÃO
    // =============================

    private Notification criarNotificacao() {

        Notification.Builder builder;

        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            builder = new Notification.Builder(this, CHANNEL_ID);
        } else {
            builder = new Notification.Builder(this);
        }

        builder.setContentTitle("Tap Battle+")
               .setContentText("Running in the background")
               .setSmallIcon(obterIconeApp())
               .setOngoing(true);

        return builder.build();
    }
    
    private int obterIconeApp() {
        try {
            return getPackageManager()
                   .getApplicationInfo(getPackageName(), 0)
                    .icon;
        } catch (Exception e) {
            return android.R.drawable.sym_def_app_icon;
        }
    }

    private void criarCanalNotificacao() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            NotificationChannel channel = new NotificationChannel(
                    CHANNEL_ID,
                    "Background service",
                    NotificationManager.IMPORTANCE_LOW
            );

            NotificationManager manager =
                    (NotificationManager) getSystemService(NOTIFICATION_SERVICE);

            if (manager != null) {
                manager.createNotificationChannel(channel);
            }
        }
    }
}