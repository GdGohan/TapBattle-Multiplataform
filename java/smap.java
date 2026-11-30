package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.Intent;
import android.media.MediaPlayer;
import android.net.Uri;
import android.os.Bundle;
import android.os.Environment;
import android.util.SparseBooleanArray;
import android.util.TypedValue;
import android.view.View;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ListView;
import android.widget.SeekBar;
import android.widget.Toast;
import fi.iki.elonen.NanoHTTPD;
import io.ghyeok.stickyswitch.R;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.Random;
import java.util.Timer;
import java.util.TimerTask;

public class smap extends Activity {
    /* access modifiers changed from: private */
    public Timer _timer = new Timer();
    private Button button1;
    private Button button10;
    private Button button11;
    private Button button12;
    private Button button13;
    private Button button14;
    private Button button15;
    private Button button16;
    private Button button17;
    private Button button18;
    private Button button19;
    private Button button2;
    private Button button20;
    private Button button3;
    private Button button4;
    private Button button5;
    private ArrayList<String> detectm = new ArrayList<>();
    //private HashMap<String, Object> detectmusic = "";
    private String detectmusic = "";
    /* access modifiers changed from: private */
    public LinearLayout linear2;
    private LinearLayout linear4;
    private LinearLayout linear5;
    /* access modifiers changed from: private */
    public MediaPlayer mp;
    private Button nm;
    private double playing = 0.0d;
    /* access modifiers changed from: private */
    public SeekBar seekbar1;
    private double song = 0.0d;
    private String song2 = "";
    private HashMap song4 = new HashMap();
    /* access modifiers changed from: private */
    public boolean song5 = false;
    /* access modifiers changed from: private */
    public TimerTask t;
    private String test2cache = "";
    private boolean testcache = false;

    private void initialize(Bundle bundle) {
        this.linear2 = (LinearLayout) findViewById(getResources().getIdentifier("linear2", "id", getPackageName()));
        this.button1 = (Button) findViewById(getResources().getIdentifier("button1", "id", getPackageName()));
        this.button2 = (Button) findViewById(getResources().getIdentifier("button2", "id", getPackageName()));
        this.button3 = (Button) findViewById(getResources().getIdentifier("button3", "id", getPackageName()));
        this.button4 = (Button) findViewById(getResources().getIdentifier("button4", "id", getPackageName()));
        this.button5 = (Button) findViewById(getResources().getIdentifier("button5", "id", getPackageName()));
        this.linear5 = (LinearLayout) findViewById(getResources().getIdentifier("linear5", "id", getPackageName()));
        this.linear4 = (LinearLayout) findViewById(getResources().getIdentifier("linear4", "id", getPackageName()));
        this.button16 = (Button) findViewById(getResources().getIdentifier("button16", "id", getPackageName()));
        this.button17 = (Button) findViewById(getResources().getIdentifier("button17", "id", getPackageName()));
        this.button18 = (Button) findViewById(getResources().getIdentifier("button18", "id", getPackageName()));
        this.button19 = (Button) findViewById(getResources().getIdentifier("button19", "id", getPackageName()));
        this.button20 = (Button) findViewById(getResources().getIdentifier("button20", "id", getPackageName()));
        this.seekbar1 = (SeekBar) findViewById(getResources().getIdentifier("seekbar1", "id", getPackageName()));
        this.button10 = (Button) findViewById(getResources().getIdentifier("button10", "id", getPackageName()));
        this.button11 = (Button) findViewById(getResources().getIdentifier("button11", "id", getPackageName()));
        this.button12 = (Button) findViewById(getResources().getIdentifier("button12", "id", getPackageName()));
        this.button13 = (Button) findViewById(getResources().getIdentifier("button13", "id", getPackageName()));
        this.button14 = (Button) findViewById(getResources().getIdentifier("button14", "id", getPackageName()));
        this.button15 = (Button) findViewById(getResources().getIdentifier("button15", "id", getPackageName()));
        this.nm = (Button) findViewById(getResources().getIdentifier("nm", "id", getPackageName()));
        this.nm.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View view) {
                startActivity(new Intent(smap.this, MusicPlayerActivity.class));
            }
        });
        this.button1.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_00.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_00.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_00.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_00", "drawable", getPackageName()));
            }
        });
        this.button2.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_01.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_01.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_01.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_01", "drawable", getPackageName()));
            }
        });
        this.button3.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_02.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_02.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_02.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_02", "drawable", getPackageName()));
            }
        });
        this.button4.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_03.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_03.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_03.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_03", "drawable", getPackageName()));
            }
        });
        this.button5.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_04.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_04.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_04.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_04", "drawable", getPackageName()));
            }
        });
        this.button16.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_05.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_05.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_05.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_05", "drawable", getPackageName()));
            }
        });
        this.button17.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_13.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_13.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_13.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_13", "drawable", getPackageName()));
            }
        });
        this.button18.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_14.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_14.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_14.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_14", "drawable", getPackageName()));
            }
        });
        this.button19.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_15.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_15.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_15.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_15", "drawable", getPackageName()));
            }
        });
        this.button20.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_16.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_16.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_16.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_16", "drawable", getPackageName()));
            }
        });
        this.seekbar1.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar seekBar, int i, boolean z) {
            }

            public void onStartTrackingTouch(SeekBar seekBar) {
            }

            public void onStopTrackingTouch(SeekBar seekBar) {
                smap.this.mp.seekTo(smap.this.seekbar1.getProgress());
            }
        });
        this.button10.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_06.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_06.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_06.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_06", "drawable", getPackageName()));
            }
        });
        this.button11.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_07.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_07.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_07.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_07", "drawable", getPackageName()));
            }
        });
        this.button12.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_08.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_08.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_08.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_08", "drawable", getPackageName()));
            }
        });
        this.button13.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_09.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_09.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_09.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_09", "drawable", getPackageName()));
            }
        });
        this.button14.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_10.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_10.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_10.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_10", "drawable", getPackageName()));
            }
        });
        this.button15.setOnClickListener(new View.OnClickListener() {
            public void onClick(View view) {
                if (smap.this.song5) {
                    smap.this.song5 = false;
                    smap.this.mp.pause();
                    return;
                }
                smap.this.song5 = true;
                File file = new File(smap.this.getCacheDir(), "bgm_11.ogg");
                if (!file.exists()) {
                    try {
                        InputStream open = smap.this.getAssets().open("bgm_11.ogg");
                        FileOutputStream fileOutputStream = new FileOutputStream(file);
                        byte[] bArr = new byte[1024];
                        while (true) {
                            int read = open.read(bArr);
                            if (read == -1) {
                                break;
                            }
                            fileOutputStream.write(bArr, 0, read);
                        }
                        open.close();
                        fileOutputStream.close();
                    } catch (Exception e) {
                        file = AndroidData.getFile(smap.this, "bgm_11.ogg");
                    }
                }
                smap.this.mp = MediaPlayer.create(smap.this.getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
                smap.this.mp.setLooping(true);
                smap.this.mp.start();
                smap.this.seekbar1.setMax(smap.this.mp.getDuration());
                smap.this.t = new TimerTask() {
                    public void run() {
                        smap.this.runOnUiThread(new Runnable() {
                            public void run() {
                                smap.this.seekbar1.setProgress(smap.this.mp.getCurrentPosition());
                            }
                        });
                    }
                };
                smap.this._timer.scheduleAtFixedRate(smap.this.t, 0, 250);
                smap.this.linear2.setBackgroundResource(getResources().getIdentifier("bgm_11", "drawable", getPackageName()));
            }
        });
    }

    private void initializeLogic() {
    }

    public void _MediaPSet() {
    }

    public void _MediaPlayer() {
    }

    @Deprecated
    public ArrayList<Double> getCheckedItemPositionsToArray(ListView listView) {
        ArrayList<Double> arrayList = new ArrayList<>();
        SparseBooleanArray checkedItemPositions = listView.getCheckedItemPositions();
        for (int i = 0; i < checkedItemPositions.size(); i++) {
            if (checkedItemPositions.valueAt(i)) {
                arrayList.add(Double.valueOf((double) checkedItemPositions.keyAt(i)));
            }
        }
        return arrayList;
    }

    @Deprecated
    public float getDip(int i) {
        return TypedValue.applyDimension(1, (float) i, getResources().getDisplayMetrics());
    }

    @Deprecated
    public int getDisplayHeightPixels() {
        return getResources().getDisplayMetrics().heightPixels;
    }

    @Deprecated
    public int getDisplayWidthPixels() {
        return getResources().getDisplayMetrics().widthPixels;
    }

    @Deprecated
    public int getLocationX(View view) {
        int[] iArr = new int[2];
        view.getLocationInWindow(iArr);
        return iArr[0];
    }

    @Deprecated
    public int getLocationY(View view) {
        int[] iArr = new int[2];
        view.getLocationInWindow(iArr);
        return iArr[1];
    }

    @Deprecated
    public int getRandom(int i, int i2) {
        return new Random().nextInt((i2 - i) + 1) + i;
    }

    /* access modifiers changed from: protected */
    public void onCreate(Bundle bundle) {
        super.onCreate(bundle);
        setContentView(getResources().getIdentifier("musicroom", "layout", getPackageName()));
        initialize(bundle);
        initializeLogic();
    }

    public void onStop() {
        super.onStop();
        if (this.song5) {
            this.song5 = false;
            this.mp.pause();
            this.seekbar1.setProgress(0);
            return;
        }
        this.song5 = false;
        File file = new File(getCacheDir(), "bgm_00.ogg");
        if (!file.exists()) {
            try {
                InputStream open = getAssets().open("bgm_00.ogg");
                FileOutputStream fileOutputStream = new FileOutputStream(file);
                byte[] bArr = new byte[1024];
                while (true) {
                    int read = open.read(bArr);
                    if (read == -1) {
                        break;
                    }
                    fileOutputStream.write(bArr, 0, read);
                }
                open.close();
                fileOutputStream.close();
            } catch (Exception e) {
                file = AndroidData.getFile(smap.this, "bgm_00.ogg");
            }
        }
        this.mp = MediaPlayer.create(getApplicationContext(), Uri.fromFile(new File(file.getAbsolutePath())));
        this.mp.start();
        this.mp.reset();
        this.seekbar1.setProgress(0);
    }

    @Deprecated
    public void showMessage(String str) {
        Toast.makeText(getApplicationContext(), str, 0).show();
    }
}
