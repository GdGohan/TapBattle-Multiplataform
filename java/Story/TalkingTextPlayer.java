package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.media.MediaPlayer;
import android.os.Handler;
import android.os.Looper;

import java.io.File;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.HashMap;

public class TalkingTextPlayer {

    private static final Handler handler = new Handler(Looper.getMainLooper());

    private static boolean open = false;
    private static boolean isTalking = false;
    private static MediaPlayer currentPlayer = null;
    private static int playbackGeneration = 0;
    private static boolean first = true;

    private static final HashMap<String, File> soundFiles = new HashMap<String, File>();

    /* ===============================
       LOAD VOICE PACK
       =============================== */

    public static void loadMouthPack(String pack) {
        soundFiles.clear();
        
        if (first) {
            open = true;
            tm(pack);
        }

        try {
            File folder = Utility.getFile(pack + "/Voice");
            if (folder == null || !folder.exists()) return;

            File[] files = folder.listFiles();
            if (files == null) return;

            for (File f : files) {
                if (f == null || !f.isFile()) continue;

                String name = f.getName().toLowerCase();
                if (name.endsWith(".wav")) {
                    String key = name.substring(0, name.length() - 4);
                    soundFiles.put(key, f);
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    /* ===============================
       PUBLIC PLAY
       =============================== */

    public static void play(final String text, final String pack) {
        stop();

        loadMouthPack(pack);

        final ArrayList<String> sequence = buildSequence(
                text == null ? "" : text.toLowerCase());

        if (sequence.isEmpty()) return;

        final int session = playbackGeneration;
        isTalking = true;
        playNext(sequence, pack, session);
    }

    /* ===============================
       BUILD SOUND SEQUENCE
       =============================== */

    private static ArrayList<String> buildSequence(String text) {
        ArrayList<String> sequence = new ArrayList<String>();
        int i = 0;

        while (i < text.length()) {
            String remaining = text.substring(i);
            String key = null;
            int usedLength = 1;

            for (int len = 3; len > 0; len--) {
                if (remaining.length() >= len) {
                    String sub = remaining.substring(0, len);
                    if (soundFiles.containsKey(sub)) {
                        key = sub;
                        usedLength = len;
                        break;
                    }
                }
            }

            if (key != null) sequence.add(key);
            i += usedLength;
        }

        return sequence;
    }

    /* ===============================
       SEQUENTIAL PLAYBACK
       =============================== */

    private static void playNext(final ArrayList<String> sequence,
                                 final String pack,
                                 final int session) {
        if (!isTalking || session != playbackGeneration) return;

        if (sequence.isEmpty()) {
            finish(session);
            return;
        }

        final String key = sequence.remove(0);
        final File file = soundFiles.get(key);

        if (file == null || !file.isFile()) {
            playNext(sequence, pack, session);
            return;
        }

        final MediaPlayer player = new MediaPlayer();

        try {
            player.setDataSource(file.getAbsolutePath());

            // Register callbacks before starting playback so very short clips
            // cannot finish before the completion listener is installed.
            player.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
                @Override
                public void onCompletion(MediaPlayer mp) {
                    releasePlayer(mp);

                    if (session != playbackGeneration || !isTalking
                            || currentPlayer != mp) {
                        return;
                    }

                    currentPlayer = null;
                    playNext(sequence, pack, session);
                }
            });

            player.setOnErrorListener(new MediaPlayer.OnErrorListener() {
                @Override
                public boolean onError(MediaPlayer mp, int what, int extra) {
                    releasePlayer(mp);

                    if (session == playbackGeneration && isTalking
                            && currentPlayer == mp) {
                        currentPlayer = null;
                        playNext(sequence, pack, session);
                    }
                    return true;
                }
            });

            player.prepare();

            if (!isTalking || session != playbackGeneration) {
                releasePlayer(player);
                return;
            }

            currentPlayer = player;
            player.start();

            if (isTalking && session == playbackGeneration) tm(pack);

        } catch (Exception e) {
            releasePlayer(player);

            if (currentPlayer == player) currentPlayer = null;

            if (session == playbackGeneration && isTalking) {
                playNext(sequence, pack, session);
            }
        }
    }
    
    private static void tm(final String pack) {
        handler.post(new Runnable() {
            @Override
            public void run() {
                toggleMouth(pack);
            }
        });
    }

    private static void releasePlayer(MediaPlayer player) {
        if (player == null) return;
        try {
            player.setOnCompletionListener(null);
            player.setOnErrorListener(null);
        } catch (Exception ignored) {}
        try {
            player.release();
        } catch (Exception ignored) {}
    }

    private static void finish(int session) {
        if (session != playbackGeneration) return;

        isTalking = false;
        open = false;

        if (currentPlayer != null) {
            releasePlayer(currentPlayer);
            currentPlayer = null;
        }
    }

    /* ===============================
       STOP / CANCEL
       =============================== */

    public static void stop() {
        // Invalidates callbacks belonging to any previous playback session.
        playbackGeneration++;
        isTalking = false;

        MediaPlayer player = currentPlayer;
        currentPlayer = null;

        if (player != null) {
            try {
                player.stop();
            } catch (Exception ignored) {}
            releasePlayer(player);
        }

        open = false;
    }

    /* ===============================
       MOUTH ANIMATION
       =============================== */

    private static void toggleMouth(String pack) {
        InputStream is = null;

        try {
            if (pack.equalsIgnoreCase("null")) {
                StoryMode.charFrameImage2.setImageDrawable(null);
                open = false;
                return;
            }
            String frame = open ? "close.png" : "open.png";
            open = !open;

            is = Utility.getFileIn(pack + "/" + frame);
            if (is == null) return;

            Bitmap bm = BitmapFactory.decodeStream(is);
            if (bm != null && StoryMode.charFrameImage2 != null) {
                StoryMode.charFrameImage2.setImageBitmap(bm);
            }
        } catch (Exception e) {
            e.printStackTrace();
        } finally {
            if (is != null) {
                try {
                    is.close();
                } catch (Exception ignored) {}
            }
        }
    }
}
