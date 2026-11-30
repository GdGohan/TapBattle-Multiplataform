package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.media.MediaPlayer;
import android.net.Uri;
import android.os.Bundle;
import android.os.Environment;
import android.view.ViewGroup;
import android.widget.ArrayAdapter;
import android.widget.LinearLayout;
import android.widget.AdapterView;
import android.view.View;
import android.widget.ListView;
import android.widget.SeekBar;
import java.io.File;
import java.io.FilenameFilter;
import java.util.ArrayList;

public class MusicPlayerActivity extends Activity {
    private File currentFile;
    private boolean isPlaying = false;
    private LinearLayout mainLayout;
    private MediaPlayer mediaPlayer;
    private File[] musicFiles;
    private SeekBar seekBar;

    private void updateSeekBar() {
        if (mediaPlayer != null) {
            seekBar.setProgress(mediaPlayer.getCurrentPosition());
            if (mediaPlayer.isPlaying()) {
                seekBar.postDelayed(new Runnable() {
    @Override
    public void run() {
        updateSeekBar();
    }
}, 100L);
            }
        }
    }

    @Override
    protected void onCreate(Bundle bundle) {
        super.onCreate(bundle);
        mainLayout = new LinearLayout(this);
        mainLayout.setOrientation(LinearLayout.VERTICAL);
        mainLayout.setBackgroundResource(getResources().getIdentifier("back", "drawable", getPackageName()));
        setContentView(mainLayout);

        File musicDir = AndroidData.getFile(this, "");
        if (musicDir.exists() && musicDir.isDirectory()) {
            musicFiles = musicDir.listFiles(new OggFileFilter());
        } else {
            musicFiles = new File[0];
        }

        ListView listView = new ListView(this);
        listView.setBackgroundColor(-2130706433);
        ArrayList<String> musicNames = new ArrayList<>();
        for (File file : musicFiles) {
            musicNames.add(file.getName());
        }
        listView.setAdapter(new ArrayAdapter<>(this, 0x01090003, musicNames));

        seekBar = new SeekBar(this);
        mainLayout.addView(seekBar, new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT));
        mainLayout.addView(listView, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));

        listView.setOnItemClickListener(new MusicItemClickListener());
        seekBar.setOnSeekBarChangeListener(new SeekBarListener());
    }

    @Override
    protected void onDestroy() {
        if (mediaPlayer != null) {
            mediaPlayer.release();
        }
        super.onDestroy();
    }

    @Override
    public void onStop() {
        super.onStop();
        if (mediaPlayer != null) {
            if (isPlaying) {
                mediaPlayer.pause();
                isPlaying = false;
                seekBar.setProgress(0);
            } else {
                mediaPlayer.release();
                String filePath = AndroidData.getFile(this, "bgm_00.ogg").getAbsolutePath();
                mediaPlayer = MediaPlayer.create(getApplicationContext(), Uri.fromFile(new File(filePath)));
                mediaPlayer.start();
                seekBar.setProgress(0);
            }
        }
    }

    private class OggFileFilter implements FilenameFilter {
        @Override
        public boolean accept(File dir, String name) {
            return name.toLowerCase().endsWith(".ogg");
        }
    }

    private class MusicItemClickListener implements AdapterView.OnItemClickListener {
        @Override
        public void onItemClick(AdapterView<?> parent, View view, int position, long id) {
            File selectedFile = musicFiles[position];

            if (isPlaying && currentFile != null && currentFile.equals(selectedFile)) {
                mediaPlayer.pause();
                isPlaying = false;
                return;
            }

            if (mediaPlayer != null && isPlaying) {
                mediaPlayer.stop();
                mediaPlayer.release();
            }

            currentFile = selectedFile;
            mediaPlayer = MediaPlayer.create(getApplicationContext(), Uri.fromFile(currentFile));
            mediaPlayer.setLooping(true);
            mediaPlayer.start();
            isPlaying = true;

            seekBar.setMax(mediaPlayer.getDuration());
            updateSeekBar();
        }
    }

    private class SeekBarListener implements SeekBar.OnSeekBarChangeListener {
        @Override
        public void onProgressChanged(SeekBar seekBar, int progress, boolean fromUser) {
            if (fromUser && mediaPlayer != null) {
                mediaPlayer.seekTo(progress);
            }
        }

        @Override
        public void onStartTrackingTouch(SeekBar seekBar) {}

        @Override
        public void onStopTrackingTouch(SeekBar seekBar) {}
    }
}