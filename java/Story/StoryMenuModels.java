package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.os.Build;
import android.view.View;
import android.view.ViewGroup;
import android.view.WindowManager;
import android.view.Gravity;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.TextView;
import android.widget.VideoView;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.content.res.AssetFileDescriptor;
import android.os.ParcelFileDescriptor;
import java.io.BufferedReader;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.FileInputStream;
import java.util.ArrayList;
import java.util.HashMap;
import android.media.MediaPlayer;
import android.os.Handler;
import android.os.Looper;
import android.app.Dialog;
import android.view.Window;
import android.content.Context;
import java.util.concurrent.Executors;
import java.util.concurrent.ScheduledExecutorService;
import java.util.concurrent.ExecutorService;
import android.view.ViewTreeObserver;

public class StoryMenuModels {

    public static class MenuBase {
        public String bg;
        public String frame;
        public String mouthpack;
        public String text;
        public String music;
        public String musicloop;
    }

    public static class Episode {
        public String id;
        public String name;
        public String image;
        public int storyStart;
        public int storyEnd;
        public int boss = -1;
        public int dialogs = -1;
        public int iStageMax = -1;
        public float playerSynchro = -1;
        public float cpuSynchro = -1;
    }

    public static class Saga {
        public String id;
        public String name;
        public String image;
        public String bg;
        public String frame;
        public String mouthpack;
        public String text;
        public int iStageMax = -1;
        public int boss = -1;
        public int dialogs = -1;
        public ArrayList<Episode> episodes = new ArrayList<Episode>();
        public float playerSynchro = -1;
        public float cpuSynchro = -1;
    }

    public static class CharacterStory {
        public MenuBase menu;
        public ArrayList<Saga> sagas = new ArrayList<Saga>();
    }
}