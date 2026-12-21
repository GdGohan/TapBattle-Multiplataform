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

public class StoryRepository {

    public static HashMap<Integer, HashMap<Integer, StoryMenuModels.CharacterStory>> data =
            new HashMap<Integer, HashMap<Integer, StoryMenuModels.CharacterStory>>();

    public static void loadMenu() {

        try {
            BufferedReader br = new BufferedReader(
                    new InputStreamReader(ModLoader.openStory(Utility.activ))
            );

            int diff = -1;
            int charId = -1;
            boolean extra = false; // dentro de um StoryMode.ini extra (Multiple/Loja): acrescenta ao que já existe

            StoryMenuModels.CharacterStory cs = null;
            StoryMenuModels.Saga saga = null;
            StoryMenuModels.Episode ep = null;

            String line;
            while ((line = br.readLine()) != null) {

                line = line.trim();
                if (line.equals(ModLoader.STORY_EXTRA_MARK)) { extra = true; diff = -1; charId = -1; cs = null; saga = null; ep = null; continue; }
                if (line.length() == 0 || line.startsWith(";")) continue;

                if (line.equals("[Easy]")) diff = 0;
                else if (line.equals("[Normal]")) diff = 1;
                else if (line.equals("[Hard]")) diff = 2;
                else if (line.equals("[Generic]")) diff = 3;

                else if (line.startsWith("[char")) {
                    charId = Integer.parseInt(line.substring(5, line.length() - 1));
                    if (!data.containsKey(charId))
                        data.put(charId, new HashMap<Integer, StoryMenuModels.CharacterStory>());
                    cs = extra ? data.get(charId).get(diff) : null;
                    if (cs == null) {
                        cs = new StoryMenuModels.CharacterStory();
                        data.get(charId).put(diff, cs);
                    }
                    saga = null;
                    ep = null;
                }

                else if (line.equals("[menu_sagas]") && cs != null) {
                    cs.menu = new StoryMenuModels.MenuBase();
                }

                else if (line.startsWith("[saga")) {
                    saga = new StoryMenuModels.Saga();
                    saga.id = line.substring(6, line.length() - 1).trim();
                    cs.sagas.add(saga);
                    ep = null;
                }

                else if (line.startsWith("[episode")) {
                    ep = new StoryMenuModels.Episode();
                    ep.id = line.substring(8, line.length() - 1).trim();
                    saga.episodes.add(ep);
                }

                else if (line.matches("\\[\\d+\\]")) {
                    // frames pertencem ao StoryMode: não deixam saga/episódio "abertos"
                    saga = null;
                    ep = null;
                }

                else if (line.indexOf('=') != -1) {

                    String[] p = line.split("=", 2);
                    String k = p[0];
                    String v = p[1];
                    
                    if (ep != null) {
                        if (k.equals("name")) ep.name = v;
                        else if (k.equals("image")) ep.image = v;
                        else if (k.equals("story_start")) ep.storyStart = Integer.parseInt(v);
                        else if (k.equals("story_end")) ep.storyEnd = Integer.parseInt(v);
                        else if (k.equals("fights")) ep.iStageMax = Integer.parseInt(v);
                        else if (k.equals("boss")) ep.boss = Integer.parseInt(v);
                        else if (k.equals("dialogs")) ep.dialogs = Integer.parseInt(v);
                    } 
                    else if (saga != null) {
                        if (k.equals("name")) saga.name = v;
                        else if (k.equals("image")) saga.image = v;
                        else if (k.equals("bg")) saga.bg = v;
                        else if (k.equals("nframe")) saga.frame = v;
                        else if (k.equals("mouthpack")) saga.mouthpack = v;
                        else if (k.equals("text")) saga.text = v;
                        else if (k.equals("fights")) saga.iStageMax = Integer.parseInt(v);
                        else if (k.equals("boss")) saga.boss = Integer.parseInt(v);
                        else if (k.equals("dialogs")) saga.dialogs = Integer.parseInt(v);
                    }
                    else if (cs != null && cs.menu != null) {
                        if (k.equals("bg")) cs.menu.bg = v;
                        else if (k.equals("nframe")) cs.menu.frame = v;
                        else if (k.equals("mouthpack")) cs.menu.mouthpack = v;
                        else if (k.equals("text")) cs.menu.text = v;
                        else if (k.equals("music")) cs.menu.music = v;
                        else if (k.equals("musicloop")) cs.menu.musicloop = v;
                    }
                }
            }

            br.close();

        } catch (Exception e) {
            e.printStackTrace();
        }
    }
}