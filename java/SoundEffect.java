package com.gdgohan.tapbattle.apk;

import android.app.AlertDialog;
import android.app.Dialog;
import android.content.Context;
import android.content.DialogInterface;
import android.content.res.AssetFileDescriptor;
import android.graphics.BitmapFactory;
import android.graphics.drawable.BitmapDrawable;
import android.media.AudioTrack;
import android.media.MediaPlayer;
import android.media.SoundPool;
import android.os.Environment;
import android.os.Handler;
import android.os.Looper;
import android.os.ParcelFileDescriptor;
import android.util.Log;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.AdapterView;
import android.widget.ArrayAdapter;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ListView;
import android.widget.RelativeLayout;
import android.widget.TextView;
//import com.gdgohan.touhouflowerstap.apk.R;
import java.io.BufferedReader;
import android.util.TypedValue;
import android.graphics.Color;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileReader;
import java.io.FileWriter;
import java.io.IOException;
import java.io.InputStream;
import java.lang.reflect.Field;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashMap;
import java.util.List;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import ext.o;
import android.widget.Toast;
import android.media.AudioManager;
import android.media.AudioFormat;
import java.io.FileOutputStream;
import android.util.Base64;

public final class SoundEffect implements MediaPlayer.OnCompletionListener {
    public static volatile String BGSE = "";
    private static SoundEffect Instance = null;
    public static volatile int SEBG = -1;
    private static final String TAG = "SoundEffect";
    private static String[] ars;
    private final int AUDIO_MAX = 3;
    private final int SE_MAX = 999;
    public volatile boolean arr = false;
    /* access modifiers changed from: private */
    public AudioTrack[] at = null;
    private int audio_count = 0;
    private int audio_play_index = 0;
    /* access modifiers changed from: private */
    public int[] audio_playno = new int[3];
    public int[] audio_status = new int[3];
    private audioThread[] audio_thread = new audioThread[3];
    /* access modifiers changed from: private */
    public float audio_volume = 1.0f;
    public Context context;
    public float f2 = 1.0f;
    public int intValue = -1;
    public MediaPlayer mp = new MediaPlayer();
    public MediaPlayer mp2 = new MediaPlayer();
    public volatile boolean mshow = false;
    private int play_id = -1;
    private Thread[] play_thread = new Thread[3];
    private SoundPool soundPool = null;
    private HashMap<Integer, Integer> soundPoolMap = null;
    private int sound_count = 0;
    /* access modifiers changed from: private */
    // Clips carregados (índice = ordem de carga). WAV de qualquer taxa/bits/canais é convertido p/ PCM 16-bit mono/estéreo.
    private static final int CLIP_MAX = 256;
    public byte[][] wave = new byte[CLIP_MAX][];
    private int[] waveRate = new int[CLIP_MAX];
    private int[] waveCh = new int[CLIP_MAX];
    private File[] waveFile = new File[CLIP_MAX];   // WAV comprimido / não-PCM: toca via MediaPlayer
    private int[] trackRate = new int[3];
    private int[] trackCh = new int[3];
    List<File> mediaFiles = new ArrayList<>();
    public static String lastBgm;
    
    class audioThread implements Runnable {
        private boolean _end = false;
        private int _index = -1;

        audioThread() {
        }

        public void End() {
            this._end = true;
        }
        
        public int findWavDataOffset(byte[] data) {
            int pos = 12;
            while (pos + 8 < data.length) {
                String chunkId = new String(data, pos, 4);
                int chunkSize =
                        (data[pos + 4] & 0xFF) |
                        ((data[pos + 5] & 0xFF) << 8) |
                        ((data[pos + 6] & 0xFF) << 16) |
                        ((data[pos + 7] & 0xFF) << 24);
        
                if ("data".equals(chunkId)) {
                    return pos + 8;
                }
                pos += 8 + chunkSize;
            }
            return 44;
        }

        public void run() {
            while (true) {
                boolean z = false;
                if (!this._end) {
                    if (SoundEffect.this.audio_status[this._index] == 1) {
                        SoundEffect.this.playVoice(this._index);
                        z = true;
                    }
                    try {
                        Thread.sleep(10);
                        if (z) {
                            SoundEffect.this.audio_status[this._index] = 0;
                        }
                    } catch (InterruptedException e) {
                        return;
                    }
                } else {
                    return;
                }
            }
        }

        public void setData(int i) {
            this._index = i;
        }
    }

    private int getAudioIndex() {
        if (this.at != null) {
            for (int i = 0; i < this.at.length; i++) {
                int i2 = (this.audio_play_index + i) % 3;
                if (this.audio_status[i2] != 0) continue;
                try {
                    AudioTrack t = this.at[i2];
                    // voz sem track ainda (criada sob demanda, no formato do som) também está livre
                    if (t == null || (t.getPlayState() == 1 && (t.getState() == 1 || t.getState() == 2))) {
                        this.audio_play_index++;
                        return i2;
                    }
                } catch (Exception e) {
                }
            }
        }
        return -1;
    }

    public static SoundEffect getInstance() {
        if (Instance == null) {
            Instance = new SoundEffect();
        }
        return Instance;
    }

    private static int getSound(String str) throws Exception {
        /*if (ars == null) {
            Field[] fields = R.raw.class.getFields();
            ars = new String[fields.length];
            for (int i = 0; i < fields.length; i++) {
                ars[i] = fields[i].getName();
            }
            Arrays.sort(fields);
        }
        return R.raw.class.getField(ars[Arrays.binarySearch(ars, str)]).getInt((Object) null);*/
        return 0;
    }

    // ---- se_NNN.ogg proprio de cada char ----
    private final java.util.IdentityHashMap<byte[], Integer> charSeIds = new java.util.IdentityHashMap<byte[], Integer>();
    private final java.util.HashSet<Integer> charSeReady = new java.util.HashSet<Integer>();
    private final java.util.HashMap<Integer, Float> charSePending = new java.util.HashMap<Integer, Float>();

    private final java.util.ArrayList<File> charSeFiles = new java.util.ArrayList<File>();

    public synchronized int loadCharSe(Context context, byte[] data) {
        Integer id = charSeIds.get(data);
        if (id != null) return id.intValue();
        try {
            ensurePool();
            File temp = File.createTempFile("se_char_", ".snd", context.getCacheDir());
            FileOutputStream out = new FileOutputStream(temp);
            out.write(data);
            out.close();
            charSeFiles.add(temp);
            int sample = soundPool.load(temp.getAbsolutePath(), 1);
            charSeIds.put(data, sample);
            return sample;
        } catch (Exception e) {
            Log.e(TAG, "charSe: " + e);
            return -1;
        }
    }

    /** Cria o SoundPool unico (padrao + chars) e o listener que marca amostras prontas / toca as pendentes. */
    private synchronized void ensurePool() {
        if (soundPool != null) return;
        soundPool = new SoundPool(20, 3, 80);
        soundPool.setOnLoadCompleteListener(new SoundPool.OnLoadCompleteListener() {
            @Override
            public void onLoadComplete(SoundPool pool, int sample, int status) {
                if (status != 0) return;
                synchronized (SoundEffect.this) {
                    charSeReady.add(sample);
                    Float vol = charSePending.remove(sample);
                    if (vol != null) play_id = pool.play(sample, vol, vol, 1, 0, 1.0f);
                }
            }
        });
    }

    /** Unico ponto de play do SoundPool: serve para se_xxx padrao e se_xxx de char. */
    private synchronized void playSample(int sample, float vol) {
        if (soundPool == null || sample <= 0) return;
        if (charSeReady.contains(sample)) play_id = soundPool.play(sample, vol, vol, 1, 0, 1.0f);
        else charSePending.put(sample, vol); // toca assim que terminar de carregar
    }

    private synchronized void playCharSe(byte[] data, float vol) {
        playSample(loadCharSe(Utility.activ, data), vol);
    }

    public void dispose() {
        synchronized (this) {
            charSeIds.clear();
            charSeReady.clear();
            charSePending.clear();
            for (File temp : charSeFiles) temp.delete();
            charSeFiles.clear();
        }
        if (this.soundPool != null) {
            this.soundPool.release();
            this.soundPool = null;
            if (this.soundPoolMap != null) this.soundPoolMap.clear();
            this.soundPoolMap = null;
        }
        this.sound_count = 0;
        this.play_id = -1;
        if (this.mp != null) {
            stopBgm();
            this.mp.release();
            this.mp = null;
        }
        for (int i = 0; i < 3; i++) {
            try {
                if (this.play_thread[i] != null) {
                    this.audio_thread[i].End();
                    this.play_thread[i].join();
                }
            } catch (Exception e) {
            }
            this.audio_thread[i] = null;
            this.play_thread[i] = null;
        }
        try {
            Thread.sleep(20);
        } catch (InterruptedException e2) {
        }
        if (this.at != null) {
            stopAudio();
            for (int i2 = 0; i2 < this.at.length; i2++) {
                this.audio_status[i2] = 0;
                if (this.at[i2] != null) {
                    this.at[i2].release();
                    this.at[i2] = null;
                }
            }
            this.at = null;
        }
    }

    /*public int loadAudioTrack(Context context2, byte[] bArr) {
        try {
            if (this.at == null) {
                int sampleRate = getWavSampleRate(bArr);
                if (sampleRate == -1) sampleRate = 22050;
                int minBufferSize = AudioTrack.getMinBufferSize(!o.a && !GlobalH.isPriv ? sampleRate : 44100, 2, 2);
                this.at = new AudioTrack[3];
                for (int i = 0; i < this.at.length; i++) {
                    this.at[i] = new AudioTrack(3, !o.a && !GlobalH.isPriv ? sampleRate : 22050, 2, 2, minBufferSize, 1);
                }
                for (int i2 = 0; i2 < 3; i2++) {
                    if (this.audio_thread[i2] == null) {
                        this.audio_thread[i2] = new audioThread();
                    }
                    this.audio_thread[i2].setData(i2);
                    this.play_thread[i2] = new Thread(this.audio_thread[i2]);
                    this.play_thread[i2].start();
                }
            }
            this.wave[this.audio_count] = bArr;
            this.audio_count++;
            return this.audio_count;
        } catch (Exception e) {
            Log.e(TAG, "233:" + e);
            return -1;
        }
    }*/
    
    private boolean isValidWav(byte[] data) {
        if (data.length < 12) return false;
        return  data[0] == 'R' &&
                data[1] == 'I' &&
                data[2] == 'F' &&
                data[3] == 'F' &&
                data[8] == 'W' &&
                data[9] == 'A' &&
                data[10] == 'V' &&
                data[11] == 'E';
    }
    
    private boolean isPcmWav(byte[] data) {
        if (data.length < 20) return false;
        int audioFormat = ((data[21] & 0xFF) << 8) | (data[20] & 0xFF);
        return audioFormat == 1;
    }

    private static int le16(byte[] d, int i) {
        return (d[i] & 0xFF) | ((d[i + 1] & 0xFF) << 8);
    }

    private static int le32(byte[] d, int i) {
        return (d[i] & 0xFF) | ((d[i + 1] & 0xFF) << 8) | ((d[i + 2] & 0xFF) << 16) | ((d[i + 3] & 0xFF) << 24);
    }

    private static final class WavInfo {
        int fmt, ch, rate, bits, dataOff = -1, dataLen;
        boolean pcmOk;
    }

    /** Lê os chunks 'fmt ' e 'data' (em qualquer ordem, com chunks extras), inclusive WAVE_FORMAT_EXTENSIBLE. */
    private WavInfo parseWav(byte[] d) {
        if (d == null || d.length < 12 || !isValidWav(d)) return null;
        WavInfo w = new WavInfo();
        boolean gotFmt = false;
        int pos = 12;
        while (pos + 8 <= d.length) {
            int size = le32(d, pos + 4);
            String id = new String(d, pos, 4);
            int body = pos + 8;
            if (id.equals("fmt ") && body + 16 <= d.length) {
                w.fmt = le16(d, body);
                w.ch = le16(d, body + 2);
                w.rate = le32(d, body + 4);
                w.bits = le16(d, body + 14);
                if (w.fmt == 0xFFFE && size >= 40 && body + 26 <= d.length) w.fmt = le16(d, body + 24);
                gotFmt = true;
            } else if (id.equals("data")) {
                long len = size & 0xFFFFFFFFL;
                if (len == 0 || body + len > d.length) len = d.length - body;
                w.dataOff = body;
                w.dataLen = (int) len;
                if (body + len >= d.length) break;
            }
            if (size < 0) break;
            long next = (long) body + (size & 0xFFFFFFFFL) + (size & 1);
            if (next > d.length) break;
            pos = (int) next;
        }
        if (!gotFmt || w.dataOff < 0 || w.ch < 1 || w.rate <= 0) return w.dataOff >= 0 && gotFmt ? w : null;
        w.pcmOk = (w.fmt == 1 && (w.bits == 8 || w.bits == 16 || w.bits == 24 || w.bits == 32))
                || (w.fmt == 3 && (w.bits == 32 || w.bits == 64));
        return w;
    }

    private static int readSample16(byte[] d, int i, WavInfo w) {
        if (w.fmt == 3) {
            double v;
            if (w.bits == 32) {
                v = Float.intBitsToFloat(le32(d, i));
            } else {
                long lo = le32(d, i) & 0xFFFFFFFFL, hi = le32(d, i + 4) & 0xFFFFFFFFL;
                v = Double.longBitsToDouble((hi << 32) | lo);
            }
            if (v > 1.0) v = 1.0;
            if (v < -1.0) v = -1.0;
            return (int) (v * 32767.0);
        }
        switch (w.bits) {
            case 8:
                return ((d[i] & 0xFF) - 128) << 8;
            case 16:
                return (short) le16(d, i);
            case 24:
                return (short) le16(d, i + 1);
            default:
                return (short) le16(d, i + 2);
        }
    }

    /** Converte qualquer PCM/float (8/16/24/32/64 bits, N canais) para PCM 16-bit mono ou estéreo. */
    private byte[] toPcm16(byte[] d, WavInfo w, int[] outCh) {
        int bytes = w.bits / 8, ch = w.ch;
        int frame = bytes * ch;
        int frames = Math.min(w.dataLen, d.length - w.dataOff) / frame;
        int oc = ch == 1 ? 1 : 2;
        outCh[0] = oc;
        byte[] out = new byte[frames * oc * 2];
        int p = w.dataOff, o = 0;
        for (int f = 0; f < frames; f++) {
            if (oc == 1) {
                int s = readSample16(d, p, w);
                out[o++] = (byte) s;
                out[o++] = (byte) (s >> 8);
            } else {
                int ls = 0, rs = 0, nl = 0, nr = 0;
                for (int c = 0; c < ch; c++) {
                    int s = readSample16(d, p + c * bytes, w);
                    if ((c & 1) == 0) {
                        ls += s;
                        nl++;
                    } else {
                        rs += s;
                        nr++;
                    }
                }
                int l = ls / nl, r = nr > 0 ? rs / nr : l;
                out[o++] = (byte) l;
                out[o++] = (byte) (l >> 8);
                out[o++] = (byte) r;
                out[o++] = (byte) (r >> 8);
            }
            p += frame;
        }
        return out;
    }

    private void ensureVoices() {
        if (this.at == null) {
            this.at = new AudioTrack[3];
            for (int i = 0; i < 3; i++) {
                if (this.audio_thread[i] == null) {
                    this.audio_thread[i] = new audioThread();
                }
                this.audio_thread[i].setData(i);
                this.play_thread[i] = new Thread(this.audio_thread[i]);
                this.play_thread[i].start();
            }
        }
    }

    /** AudioTrack da voz no formato do clip (recriado só quando taxa/canais mudam). */
    private AudioTrack trackFor(int voice, int rate, int ch) {
        AudioTrack t = this.at[voice];
        try {
            if (t != null && trackRate[voice] == rate && trackCh[voice] == ch && t.getState() == 1) return t;
            if (t != null) t.release();
        } catch (Exception e) {
        }
        this.at[voice] = null;
        int chCfg = ch == 1 ? AudioFormat.CHANNEL_OUT_MONO : AudioFormat.CHANNEL_OUT_STEREO;
        int r = Math.max(4000, Math.min(192000, rate));
        int min = AudioTrack.getMinBufferSize(r, chCfg, AudioFormat.ENCODING_PCM_16BIT);
        if (min <= 0) return null;
        AudioTrack nt = new AudioTrack(3, r, chCfg, AudioFormat.ENCODING_PCM_16BIT, min, 1);
        if (nt.getState() != 1) {
            nt.release();
            return null;
        }
        this.at[voice] = nt;
        trackRate[voice] = rate;
        trackCh[voice] = ch;
        return nt;
    }

    /** Toca o clip da voz (chamado pela thread da voz). */
    private void playVoice(int voice) {
        try {
            int idx = this.audio_playno[voice];
            byte[] pcm = this.wave[idx];
            if (pcm == null || pcm.length == 0) return;
            AudioTrack t = trackFor(voice, this.waveRate[idx], this.waveCh[idx]);
            if (t == null) return;
            t.setStereoVolume(this.audio_volume, this.audio_volume);
            t.play();
            t.write(pcm, 0, pcm.length);
            t.flush();
            t.stop();
        } catch (Exception e) {
            Log.e(TAG, "playVoice:" + e);
        }
    }

    public int loadAudioTrack(Context ctx, byte[] bArr) {
        try {
            if (bArr == null || this.audio_count >= CLIP_MAX) return -1;
            ensureVoices();
            int idx = this.audio_count;
            if (o.a || GlobalH.isPriv) {
                // modo legado: PCM cru, 22050 Hz mono 16-bit
                this.wave[idx] = bArr;
                this.waveRate[idx] = 22050;
                this.waveCh[idx] = 1;
            } else {
                WavInfo w = parseWav(bArr);
                if (w != null && w.pcmOk) {
                    int[] oc = new int[1];
                    this.wave[idx] = toPcm16(bArr, w, oc);
                    this.waveRate[idx] = w.rate;
                    this.waveCh[idx] = oc[0];
                } else if (AndroidData.privatem) {
                    // sem cabeçalho utilizável: dados crus 22050 Hz mono (comportamento antigo)
                    int off = w != null ? w.dataOff : 44;
                    if (off < 0 || off >= bArr.length) off = 0;
                    this.wave[idx] = Arrays.copyOfRange(bArr, off, bArr.length);
                    this.waveRate[idx] = 22050;
                    this.waveCh[idx] = 1;
                } else {
                    // WAV comprimido (ADPCM...), OGG/MP3 etc.: deixa o MediaPlayer decodificar
                    File temp = File.createTempFile("snd_", ".tmp", ctx.getCacheDir());
                    FileOutputStream fos = new FileOutputStream(temp);
                    fos.write(bArr);
                    fos.close();
                    this.waveFile[idx] = temp;
                    this.wave[idx] = new byte[0];
                }
            }
            this.audio_count++;
            return this.audio_count;
        } catch (Exception e) {
            Log.e(TAG, "233:" + e);
            return -1;
        }
    }

    public int getWavBitsPerSample(byte[] data) {
        if (data == null || data.length < 44) return 0;
    
        return (data[34] & 0xFF) | ((data[35] & 0xFF) << 8);
    }
    
    public int getWavChannels(byte[] data) {
        if (data == null || data.length < 24)
            return AudioFormat.CHANNEL_OUT_MONO;
        int channels = (data[22] & 0xFF) | ((data[23] & 0xFF) << 8);
        if (channels == 1) return AudioFormat.CHANNEL_OUT_MONO;
        if (channels == 2) return AudioFormat.CHANNEL_OUT_STEREO;
        return AudioFormat.CHANNEL_OUT_MONO;
    }
    
    public int getAudioEncoding(int bits) {
        switch (bits) {
            case 8:
                return AudioFormat.ENCODING_PCM_8BIT;
            case 16:
            case 24:
                return AudioFormat.ENCODING_PCM_16BIT;
            case 32:
                return AudioFormat.ENCODING_PCM_FLOAT;
            default:
                return AudioFormat.ENCODING_PCM_16BIT;
        }
    }
    
    public int getWavSampleRate(byte[] data) {
        if (data == null || data.length < 44) return 22050;
        if (data[0] != 'R' || data[1] != 'I' || data[2] != 'F' || data[3] != 'F') return 22050;
        if (data[8] != 'W' || data[9] != 'A' || data[10] != 'V' || data[11] != 'E') return 22050;
        if (data[12] != 'f' || data[13] != 'm' || data[14] != 't' || data[15] != ' ') return 22050;
        return (data[24] & 0xFF) |
               ((data[25] & 0xFF) << 8) |
               ((data[26] & 0xFF) << 16) |
               ((data[27] & 0xFF) << 24);
    }

    public void onCompletion(MediaPlayer mediaPlayer) {
    }

    public void playAudioTrack(int i, float f) {
        int audioIndex;
        if (i >= 0 && i < this.audio_count && this.wave[i] != null && (audioIndex = getAudioIndex()) >= 0) {
            this.audio_volume = f;
            this.audio_status[audioIndex] = 1;
            this.audio_playno[audioIndex] = i;
        }
    }

    public void playAudio(int i, float f) {
        if (i >= 0 && i < CLIP_MAX && this.waveFile[i] != null) {
            playAudioMP(i, f);
        } else {
            playAudioTrack(i, f);
        }
    }

    public void playAudioMP(final int i, final float volume) {
        final File file = this.waveFile[i];
        if (file == null) return;

        Thread t = new Thread(new Runnable() {
            @Override
            public void run() {
                try {
                    MediaPlayer mp = new MediaPlayer();
                    mp.setDataSource(file.getAbsolutePath());
                    mp.setVolume(volume, volume);
                    mp.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
                        @Override
                        public void onCompletion(MediaPlayer p) {
                            p.release();   // o arquivo só é apagado em releaseAudio(), para poder tocar de novo
                        }
                    });
                    mp.prepare();
                    mp.start();
                } catch (Exception e) {
                    // ignora
                }
            }
        });
        t.start();
    }

    public void releaseAudio() {
        for (int i = 0; i < this.wave.length; i++) {
            this.wave[i] = null;
            if (this.waveFile[i] != null) {
                try {
                    this.waveFile[i].delete();
                } catch (Exception e) {
                }
                this.waveFile[i] = null;
            }
        }
        this.audio_count = 0;
    }

    public void stopAudio() {
        if (this.at != null) {
            for (int i = 0; i < this.at.length; i++) {
                if (this.at[i] != null && this.at[i].getPlayState() == 3) {
                    this.at[i].stop();
                }
            }
        }
    }

    public void pauseBgm() {
        if (this.mp != null && this.mp.isPlaying()) {
            this.mp.pause();
        }
    }

    public void stopBgm() {
        if (this.mp != null && this.mp.isPlaying()) {
            this.mp.stop();
        }
    }
    
    private boolean bgmSilenced;

    /** Volume 0: cala na hora, mesmo que a musica esteja so pausada (menu de pausa). */
    private void silenceBgm() {
        if (this.mp != null) {
            try {
                this.mp.reset();
            } catch (IllegalStateException ignored) {
            }
            bgmSilenced = true;
        }
    }

    public MediaPlayer getMP() {
        return mp;
    }

    public void stopSE() {
        if (this.soundPool != null && this.play_id != -1) {
            this.play_id = -1;
        }
    }

    public int load(Context context, String str) {
        Log.e("Era 4", str);
        /*if (this.sound_count >= 100) {
            return -1;
        }*/
        try {
            int i = Integer.parseInt(str.substring(3)); //this.sound_count;
            ensurePool();
            if (this.soundPoolMap == null) {
                this.soundPoolMap = new HashMap<>();
            }
            AssetFileDescriptor assetFileDescriptor = null;
            String path = null;
            if (AndroidData.assets) {
                try {
                assetFileDescriptor = context.getAssets().openFd(str + ".ogg");
                } catch (IOException e) {
                    try {
                    assetFileDescriptor = context.getAssets().openFd(str.replaceFirst("_0", "_") + ".ogg");
                    } catch (IOException e2) {
                        path = copyAssetToInternal(context, str + ".ogg");
                        if (path == null) {
                            str = str.replaceFirst("_0", "_");
                            path = copyAssetToInternal(context, str + ".ogg");
                        }
                        if (path != null) assetFileDescriptor = new AssetFileDescriptor(ParcelFileDescriptor.dup(new FileInputStream(path).getFD()), 0, -1);
                    }
                }
                if (assetFileDescriptor != null) {
                    this.soundPoolMap.put(i, Integer.valueOf(this.soundPool.load(assetFileDescriptor.getFileDescriptor(), assetFileDescriptor.getStartOffset(), assetFileDescriptor.getLength(), 1)));
                    this.sound_count++;
                    return i;
                }
            }
            File file = AndroidData.getFile(context, str + ".ogg");
            if (!file.exists() && str.startsWith("se_0")) file = AndroidData.getFile(context, str.replaceFirst("_0", "_") + ".ogg");
            if (!file.exists()) return -1;
            String filePath = file.getAbsolutePath();
            assetFileDescriptor = new AssetFileDescriptor(ParcelFileDescriptor.dup(new FileInputStream(filePath).getFD()), 0, -1);
            this.soundPoolMap.put(i, Integer.valueOf(this.soundPool.load(assetFileDescriptor.getFileDescriptor(), assetFileDescriptor.getStartOffset(), assetFileDescriptor.getLength(), 1)));
            this.sound_count++;
            return i;
        } catch (Exception e) {
            e.printStackTrace();
            Log.e(TAG, "388:[" + this.sound_count + "]" + e);
            return -1;
        }
    }
    
    public String copyAssetToInternal(Context context, String filename) {
        try {
            File outFile = new File(context.getCacheDir(), filename);
            //if (!outFile.exists()) {
                InputStream in = context.getAssets().open(filename);
                FileOutputStream out = new FileOutputStream(outFile);
    
                byte[] buffer = new byte[1024];
                int read;
                while ((read = in.read(buffer)) != -1) {
                    out.write(buffer, 0, read);
                }
    
                in.close();
                out.flush();
                out.close();
            //}
            return outFile.getAbsolutePath();
        } catch (Exception e) {
            e.printStackTrace();
            return null;
        }
    }

    public void MPControl(final int i) {
        if (this.mp != null && this.mp.isPlaying()) {
            this.mp.pause();
        } else if (this.mp != null && !this.mp.isPlaying()) {
            ExecutorService newSingleThreadExecutor = Executors.newSingleThreadExecutor();
            final Handler handler = new Handler(Looper.getMainLooper());
            newSingleThreadExecutor.execute(new Runnable() {
                public void run() {
                    handler.postDelayed(new Runnable() {
                        public void run() {
                            if (SoundEffect.this.mp != null && !SoundEffect.this.mp.isPlaying()) {
                                SoundEffect.this.mp.start();
                            }
                        }
                    }, ((long) i) * 1000);
                }
            });
        }
    }

    // ---- Config/Audio.dac em cache (antes era reaberto — e às vezes regravado — a cada efeito sonoro) ----
    private final java.util.HashSet<Integer> seMpSet = new java.util.HashSet<Integer>();
    private final java.util.ArrayList<int[]> stopBgmRules = new java.util.ArrayList<int[]>(); // {se, tempo}
    private long audioDacStamp = Long.MIN_VALUE;

    private synchronized void refreshAudioDac() {
        File file = AndroidData.getFile(Utility.activ, "Config/Audio.dac");
        long m = file.isFile() ? file.lastModified() : -1L;
        if (m == audioDacStamp) return;
        seMpSet.clear();
        stopBgmRules.clear();
        if (m == -1L) { audioDacStamp = m; return; }
        BufferedReader br = null;
        try {
            br = new BufferedReader(new FileReader(file));
            String first = br.readLine();
            boolean rewrite = first == null || !first.equals("Extra audio function made by GdGohan");
            java.util.ArrayList<String> lines = new java.util.ArrayList<String>();
            String line;
            while ((line = br.readLine()) != null) lines.add(line);
            br.close();
            br = null;
            if (rewrite) { // comportamento original: arquivo sem o cabeçalho é recriado só com ele
                FileWriter fw = new FileWriter(file, false);
                fw.write("Extra audio function made by GdGohan\n");
                fw.close();
                lines.clear();
            }
            for (String l : lines) {
                try {
                    if (l.startsWith("$SE_MP:")) {
                        for (String v : l.substring("$SE_MP:".length()).trim().split("\\s+")) {
                            try { seMpSet.add(Integer.valueOf(Integer.parseInt(v))); } catch (NumberFormatException ignored) {}
                        }
                    } else if (l.startsWith("$SE_STOPBGM:")) {
                        String[] split = l.split("\\s+");
                        int se = Integer.parseInt(split[0].substring("$SE_STOPBGM:".length()).trim());
                        int time;
                        if (split[1].startsWith("$TIME:")) {
                            time = Integer.parseInt(split[1].substring("$TIME:".length()).trim());
                        } else {
                            time = split[2].startsWith("$TIME:") ? Integer.parseInt(split[2].substring("$TIME:".length()).trim()) : 0;
                        }
                        stopBgmRules.add(new int[]{se, time});
                    }
                } catch (RuntimeException ignored) {
                    // linha malformada
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        } finally {
            if (br != null) try { br.close(); } catch (IOException ignored) {}
        }
        audioDacStamp = file.isFile() ? file.lastModified() : -1L;
    }

    public void readAudioDacAndPlay(final int i, final MediaPlayer mp2, float f, int intValue) {
        refreshAudioDac();
        boolean hit;
        synchronized (this) { hit = seMpSet.contains(Integer.valueOf(i)); }
        if (!hit || mp2 == null) return;
        try {
            mp2.reset();  // reinicia o MediaPlayer antes de carregar o novo áudio
            String audioFilePath = AndroidData.getFile(Utility.activ, "se_+" + i + ".ogg").getAbsolutePath();
            mp2.setDataSource(audioFilePath);
            mp2.prepare();
            mp2.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
                @Override
                public void onCompletion(MediaPlayer mediaPlayer) {
                    mp2.stop();
                }
            });
            mp2.setVolume(f, f);
            mp2.start();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    /**
     * Abre o menu de escolha de música (veja MusicMenu). playBgm() espera por mshow == false.
     * A música que já está tocando fica pausada enquanto o menu está aberto; se o jogador
     * cancelar (ou escolher a mesma), ela continua de onde parou.
     */
    public void MenuSM(final Context context, final String str, final float f, final boolean z, final String str2) {
        mshow = true; // síncrono: playBgm() já vai esperar por este flag
        final boolean resume = pauseCurrentBgm();
        MenuKit.runOnUi(new Runnable() {
            @Override
            public void run() {
                MusicMenu.show(context, str2, f, new MusicMenu.Listener() {
                    @Override
                    public void onChosen(String bgmFile) {
                        if (bgmFile.equals(str2)) {
                            if (resume) resumeCurrentBgm();
                        } else {
                            playBgm2(context, bgmFile, f, z);
                        }
                    }

                    @Override
                    public void onCancel() {
                        if (resume) resumeCurrentBgm();
                    }

                    @Override
                    public void onClosed() {
                        synchronized (menuLock) {
                            mshow = false;
                            menuLock.notifyAll();
                        }
                    }
                });
            }
        });
    }

    private final Object menuLock = new Object();

    boolean pauseCurrentBgm() {
        try {
            if (mp != null && mp.isPlaying()) {
                mp.pause();
                return true;
            }
        } catch (IllegalStateException ignored) {
        }
        return false;
    }

    void resumeCurrentBgm() {
        try {
            if (mp != null) mp.start();
        } catch (IllegalStateException ignored) {
        }
    }

    public void playSEPlus(int i, float f) {
        if (i < 80 || i > 1000) {
            readAudioDacAndPlay(i, this.mp2, f, this.intValue);
        }
    }
    
    public void playTitle(String str, float f) {
        if (Utility.useTitleSound()) {
            try {
                File TitleSound = AndroidData.getFile(Utility.activ, str);
                if (!TitleSound.exists()) return;
                //Utility.Base64toFile(TitleSound, Extra.TitleSound);
                String audioFilePath = TitleSound.getAbsolutePath();
                MediaPlayer title = new MediaPlayer();
                title.setDataSource(audioFilePath);
                title.prepare();
                title.setVolume(f,f);
                title.start();
            } catch (Exception e) {
            }
        }
    }

    public void playSE(int i, float f) {
        playSE(i, f, null);
    }

    /** own != null: toca o se_NNN.ogg do char no lugar do da pasta principal. */
    public void playSE(int i, float f, byte[] own) {
        BufferedReader bufferedReader;
        int parseInt;
        MPControlNonStatic(i);
        SEBG = i;
        MPControlNonStaticBGSE(BGSE, SEBG);
        if (own != null) {
            if (this.intValue != i) playCharSe(own, f);
        } else if (this.intValue != i && this.soundPoolMap != null && /*i < this.sound_count*/ this.soundPoolMap.containsKey(i) && this.soundPool != null /*&& i <= 79*/) {
            playSample(this.soundPoolMap.get(i).intValue(), f);
        }
        refreshAudioDac();
        java.util.ArrayList<int[]> hits = null;
        synchronized (this) {
            for (int k = 0; k < stopBgmRules.size(); k++) {
                int[] r = stopBgmRules.get(k);
                if (r[0] == i) {
                    if (hits == null) hits = new java.util.ArrayList<int[]>();
                    hits.add(r);
                }
            }
        }
        if (hits != null) {
            for (int[] r : hits) {
                MPControl(0);
                MPControl(r[1]);
            }
        }
    }

    public void MPControlNonStatic(int i) {
        if (Video.VideoIndex.hasSe(Utility.activ, i)) MPControlNonStaticSlow(i);
        else waitVideoPause();
    }

    private void waitVideoPause() {
        if (Video.dialogisshow) {
            while (Video.pausegm) {
                try { Thread.sleep(4L); } catch (InterruptedException e) { break; }
            }
        }
    }

    private void MPControlNonStaticSlow(int i) {
        try {
            //String.valueOf(Environment.getExternalStorageDirectory().getAbsolutePath() + "/Documents/TFTB/");
            String filePath = AndroidData.getFile(Utility.activ, "Config/Video.dac").getAbsolutePath();
            BufferedReader bufferedReader = new BufferedReader(new FileReader(String.valueOf(filePath)));
            if (bufferedReader != null) {
                while (true) {
                    String readLine = bufferedReader.readLine();
                    if (readLine == null) {
                        break;
                    } else if (readLine.startsWith("SEPV:") && readLine.split("SEPV:")[1].split("PLAYER:")[0].trim().replaceAll("\\s+", "").equals(String.valueOf(i))) {
                        int parseInt = Integer.parseInt(readLine.split("TIME:")[1].split("PAUSE:")[0].trim().replaceAll("\\s+", ""));
                        if (readLine.contains("STOPBGM:") && readLine.split("STOPBGM:")[1].trim().replaceAll("\\s+", "").equals(String.valueOf(1))) {
                            if (this.mp != null && this.mp.isPlaying()) {
                                this.mp.pause();
                            }
                            if (this.mp != null && !this.mp.isPlaying()) {
                                MPControl(parseInt);
                            }
                        }
                        if (readLine.contains("PAUSE:")) {
                            String replaceAll = readLine.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                            if (replaceAll.equals(String.valueOf(1))) {
                                Video.pausegm = true;
                            }
                            if (replaceAll.equals(String.valueOf(3))) {
                                Video.pausegm = true;
                            }
                        }
                        if (Video.pausegm) {
                            Video.VideoTimeFS(parseInt);
                        }
                    }
                }
            }
            bufferedReader.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
        if (Video.dialogisshow) {
            while (Video.pausegm) {
                try { Thread.sleep(4L); } catch (InterruptedException e) { break; }
            }
        }
    }

    public void playBgm(Context context, String str, float f, boolean z) {
        Throwable th;
        if (f <= 0) {
            lastBgm = str;
            silenceBgm();
            return;
        }
        lastBgm = str;
        if (bgmSilenced) {
            // o player foi resetado no volume 0: nao ha o que retomar, carrega de novo
            bgmSilenced = false;
            touhouflowerstap.pause = false;
        }
        if (touhouflowerstap.pause) {
            /*if (lastBgm != null && !lastBgm.isEmpty()) str = lastBgm;
            playBgm2(context, str, f, z);*/
            if (this.mp != null) {
                this.mp.setVolume(f, f); // o volume pode ter mudado no menu de pausa
                if (!this.mp.isPlaying()) this.mp.start();
            }
            touhouflowerstap.pause = false;
            return;
        }
        Video.VideoBG(str, context);
        BGSE = str;
        Video.VideoBGSE(BGSE, SEBG, context);
        Log.e("Era 5", str);
        if (this.mp != null) {
            if (this.mp.isPlaying()) {
                this.mp.stop();
            }
            this.mp.reset();
        }
        if (this.mp == null) {
            this.mp = new MediaPlayer();
        }
        try {
            File groupTrack = ModLoader.findTrack(context, str);
            if (groupTrack != null) {
                this.mp.setDataSource(groupTrack.getAbsolutePath());
            } else if (AndroidData.assets) {
                AssetFileDescriptor openFd = null;
                try {
                    openFd = context.getAssets().openFd(str + ".ogg");
                } catch (IOException e) {
                    String path = copyAssetToInternal(context, str + ".ogg");
                    if (path != null) openFd = new AssetFileDescriptor(ParcelFileDescriptor.dup(new FileInputStream(path).getFD()), 0, -1);
                }
                if (openFd != null) this.mp.setDataSource(openFd.getFileDescriptor(), openFd.getStartOffset(), openFd.getLength());
            } else {
                String filePath = AndroidData.getFile(context, str + ".ogg").getAbsolutePath();
                AssetFileDescriptor assetFileDescriptor = new AssetFileDescriptor(ParcelFileDescriptor.dup(new FileInputStream(filePath).getFD()), 0, -1);
                this.mp.setDataSource(assetFileDescriptor.getFileDescriptor(), assetFileDescriptor.getStartOffset(), assetFileDescriptor.getLength());
            }
            this.mp.prepare();
        } catch (Exception e) {
            e.printStackTrace();
        }
        this.mp.setVolume(f, f);
        this.mp.setLooping(z);
        this.mp.start();
        this.mp.setOnCompletionListener(this);
        MPControlNonStaticBG(BGSE);
        MPControlNonStaticBGSE(BGSE, SEBG);
        //Toast.makeText(context2, str, Toast.LENGTH_SHORT).show();
        // O menu de música agora aparece ANTES da tela de loading (PreBattle); a varredura de
        // AudioSND.dac que abria o menu aqui, a cada BGM, foi removida.
    }

    public void playBgm2(Context context, String str, float f, boolean z) {
        Log.e("Era 5", str);
        if (f <= 0) {
            silenceBgm();
            return;
        }
        bgmSilenced = false;
        if (this.mp != null) {
            if (this.mp.isPlaying()) {
                this.mp.stop();
            }
            this.mp.reset();
        }
        if (this.mp == null) {
            this.mp = new MediaPlayer();
        }
        try {
            File groupTrack = ModLoader.findTrack(context, str);
            if (groupTrack != null) {
                this.mp.setDataSource(groupTrack.getAbsolutePath());
            } else if (AndroidData.assets) {
                AssetFileDescriptor openFd = null;
                try {
                    openFd = context.getAssets().openFd(str + ".ogg");
                } catch (IOException e) {
                    String path = copyAssetToInternal(context, str + ".ogg");
                    if (path != null) openFd = new AssetFileDescriptor(ParcelFileDescriptor.dup(new FileInputStream(path).getFD()), 0, -1);
                }
                if (openFd != null) this.mp.setDataSource(openFd.getFileDescriptor(), openFd.getStartOffset(), openFd.getLength());
            } else {
                String filePath = AndroidData.getFile(context, str + ".ogg").getAbsolutePath();
                AssetFileDescriptor assetFileDescriptor = new AssetFileDescriptor(ParcelFileDescriptor.dup(new FileInputStream(filePath).getFD()), 0, -1);
                this.mp.setDataSource(assetFileDescriptor.getFileDescriptor(), assetFileDescriptor.getStartOffset(), assetFileDescriptor.getLength());
            }
            this.mp.prepare();
        } catch (Exception e) {
            e.printStackTrace();
        }
        this.mp.setVolume(f, f);
        this.mp.setLooping(z);
        this.mp.start();
        this.mp.setOnCompletionListener(this);
    }

    public void MPControlNonStaticBG(String str) {
        if (Video.VideoIndex.hasBg(Utility.activ, str)) MPControlNonStaticBGSlow(str);
        else waitVideoPause();
    }

    private void MPControlNonStaticBGSlow(String str) {
        try {
            //String.valueOf(Environment.getExternalStorageDirectory().getAbsolutePath() + "/Documents/TFTB/");
            String filePath = AndroidData.getFile(Utility.activ, "Config/Video.dac").getAbsolutePath();
            BufferedReader bufferedReader = new BufferedReader(new FileReader(String.valueOf(filePath)));
            if (bufferedReader != null) {
                while (true) {
                    String readLine = bufferedReader.readLine();
                    if (readLine == null) {
                        break;
                    } else if (readLine.startsWith("BGPV:") && readLine.split("BGPV:")[1].split("PLAYER:")[0].trim().replaceAll("\\s+", "").equals(str)) {
                        int parseInt = Integer.parseInt(readLine.split("TIME:")[1].split("PAUSE:")[0].trim().replaceAll("\\s+", ""));
                        if (readLine.contains("STOPBGM:") && readLine.split("STOPBGM:")[1].trim().replaceAll("\\s+", "").equals(String.valueOf(1))) {
                            if (this.mp != null && this.mp.isPlaying()) {
                                this.mp.pause();
                            }
                            if (this.mp != null && !this.mp.isPlaying()) {
                                MPControl(parseInt);
                            }
                        }
                        if (readLine.contains("PAUSE:")) {
                            String replaceAll = readLine.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                            if (replaceAll.equals(String.valueOf(1))) {
                                Video.pausegm = true;
                            }
                            if (replaceAll.equals(String.valueOf(3))) {
                                Video.pausegm = true;
                            }
                        }
                        if (Video.pausegm) {
                            Video.VideoTimeFS(parseInt);
                        }
                    }
                }
            }
            bufferedReader.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
        if (Video.dialogisshow) {
            while (Video.pausegm) {
                try { Thread.sleep(4L); } catch (InterruptedException e) { break; }
            }
        }
    }

    public void MPControlNonStaticBGSE(String str, int i) {
        if (Video.VideoIndex.hasBgSe(Utility.activ, str, i)) MPControlNonStaticBGSESlow(str, i);
        else waitVideoPause();
    }

    private void MPControlNonStaticBGSESlow(String str, int i) {
        try {
            //String.valueOf(Environment.getExternalStorageDirectory().getAbsolutePath() + "/Documents/TFTB/");
            String filePath = AndroidData.getFile(Utility.activ, "Config/Video.dac").getAbsolutePath();
            BufferedReader bufferedReader = new BufferedReader(new FileReader(String.valueOf(filePath)));
            if (bufferedReader != null) {
                while (true) {
                    String readLine = bufferedReader.readLine();
                    if (readLine == null) {
                        break;
                    } else if (readLine.startsWith("BGPV:")) {
                        String replaceAll = readLine.split("BGPV:")[1].split("SEPV:")[0].trim().replaceAll("\\s+", "");
                        String replaceAll2 = readLine.split("SEPV:")[1].split("PLAYER:")[0].trim().replaceAll("\\s+", "");
                        if (replaceAll.equals(str) && replaceAll2.equals(String.valueOf(i))) {
                            int parseInt = Integer.parseInt(readLine.split("TIME:")[1].split("PAUSE:")[0].trim().replaceAll("\\s+", ""));
                            if (readLine.contains("STOPBGM:") && readLine.split("STOPBGM:")[1].trim().replaceAll("\\s+", "").equals(String.valueOf(1))) {
                                if (this.mp != null && this.mp.isPlaying()) {
                                    this.mp.pause();
                                }
                                if (this.mp != null && !this.mp.isPlaying()) {
                                    MPControl(parseInt);
                                }
                            }
                            if (readLine.contains("PAUSE:")) {
                                String replaceAll3 = readLine.split("PAUSE:")[1].split("STOPBGM:")[0].trim().replaceAll("\\s+", "");
                                if (replaceAll3.equals(String.valueOf(1))) {
                                    Video.pausegm = true;
                                }
                                if (replaceAll3.equals(String.valueOf(3))) {
                                    Video.pausegm = true;
                                }
                            }
                            if (Video.pausegm) {
                                Video.VideoTimeFS(parseInt);
                            }
                        }
                    }
                }
            }
            bufferedReader.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
        if (Video.dialogisshow) {
            while (Video.pausegm) {
                try { Thread.sleep(4L); } catch (InterruptedException e) { break; }
            }
        }
    }
}
