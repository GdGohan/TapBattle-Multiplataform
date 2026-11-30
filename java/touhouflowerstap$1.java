package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.BroadcastReceiver;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.webkit.DownloadListener;
import android.webkit.URLUtil;
import android.widget.LinearLayout;
import android.widget.Toast;
import android.app.DownloadManager;
import android.webkit.WebView;
import android.content.pm.PackageManager;
import android.content.DialogInterface;

public class touhouflowerstap$1 extends Activity {
    private String Version_name = "";
    private AlertDialog.Builder dialog;
    private Intent i = new Intent();
    private LinearLayout linear2;
    private WebView webview1;

    private void initialize(Bundle bundle) {
        this.linear2 = (LinearLayout) findViewById(getResources().getIdentifier("linear2", "id", getPackageName()));
        this.webview1 = (WebView) findViewById(getResources().getIdentifier("webview1", "id", getPackageName()));
        this.webview1.getSettings().setJavaScriptEnabled(true);
        this.webview1.getSettings().setSupportZoom(true);
        this.dialog = new AlertDialog.Builder(this);

        // Setting up WebView with a DownloadListener
        this.webview1.setWebViewClient(new touhouflowerstap$2(this)); // Assuming touhouflowerstap$2 is your WebViewClient class
        this.webview1.setDownloadListener(new DownloadListener() {
            private BroadcastReceiver onComplete = new BroadcastReceiver() {
                public void onReceive(Context context, Intent intent) {
                    Toast.makeText(touhouflowerstap$1.this.getApplicationContext(), "Downloading Complete", Toast.LENGTH_SHORT).show();
                }
            };

            @Override
            public void onDownloadStart(String url, String userAgent, String contentDisposition, String mimeType, long contentLength) {
                DownloadManager.Request request = new DownloadManager.Request(Uri.parse(url));
                request.setTitle(URLUtil.guessFileName(url, contentDisposition, mimeType));
                request.setDescription("Downloading file...");
                request.setNotificationVisibility(DownloadManager.Request.VISIBILITY_VISIBLE_NOTIFY_COMPLETED);
                request.setDestinationInExternalPublicDir(Environment.DIRECTORY_DOWNLOADS, URLUtil.guessFileName(url, contentDisposition, mimeType));

                DownloadManager downloadManager = (DownloadManager) touhouflowerstap$1.this.getSystemService(Context.DOWNLOAD_SERVICE);
                downloadManager.enqueue(request);

                Toast.makeText(touhouflowerstap$1.this.getApplicationContext(), "Downloading...", Toast.LENGTH_SHORT).show();
                touhouflowerstap$1.this.registerReceiver(onComplete, new IntentFilter(DownloadManager.ACTION_DOWNLOAD_COMPLETE));
            }
        });
    }

    @Override
    protected void onCreate(Bundle bundle) {
        super.onCreate(bundle);
        setContentView(getResources().getIdentifier("update", "layout", getPackageName()));
        initialize(bundle);

        if (Build.VERSION.SDK_INT < 23) {
            initializeLogic();
        } else if (checkSelfPermission("android.permission.READ_EXTERNAL_STORAGE") == -1 || checkSelfPermission("android.permission.WRITE_EXTERNAL_STORAGE") == -1) {
            requestPermissions(new String[]{"android.permission.READ_EXTERNAL_STORAGE", "android.permission.WRITE_EXTERNAL_STORAGE"}, 1000);
        } else {
            initializeLogic();
        }
    }

    public void onRequestPermissionsResult(int requestCode, String[] permissions, int[] grantResults) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults);
        if (requestCode == 1000) {
            initializeLogic();
        }
    }

    private void initializeLogic() {
        this.Version_name = "null";
        try {
            this.Version_name = getPackageManager().getPackageInfo(getPackageName(), 0).versionName;
        } catch (PackageManager.NameNotFoundException e) {
            e.printStackTrace();
        }
        this.dialog.setMessage("Checar Atualização?\nCheck Update?");
        
        // Setting button actions manually without lambda
        this.dialog.setPositiveButton("Checar\nCheck", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                webview1.loadUrl(AssetUtils.getUpdateUrl(getApplicationContext()));
            }
        });

        this.dialog.setNegativeButton("Cancelar\nCancel", new DialogInterface.OnClickListener() {
            @Override
            public void onClick(DialogInterface dialog, int which) {
                dialog.dismiss();
                exit();
            }
        });

        this.dialog.create().show();
    }

    public void onBackPressed() {
    exit();
    }
    
    public void exit() {
        i.setAction(Intent.ACTION_MAIN);
        i.setClass(getApplicationContext(), touhouflowerstap.class);
        startActivity(i);
    }
}