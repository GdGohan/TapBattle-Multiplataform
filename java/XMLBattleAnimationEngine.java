package com.gdgohan.tapbattle.apk;

import android.animation.AnimatorSet;
import android.animation.ObjectAnimator;
import android.content.Context;
import android.app.Dialog;
import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.media.MediaPlayer;
import android.net.Uri;
import android.os.*;
import android.util.DisplayMetrics;
import android.view.*;
import android.view.animation.*;
import android.widget.*;

import org.w3c.dom.*;
import java.io.File;
import java.util.*;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import android.os.Handler;
import android.os.Looper;
import javax.xml.parsers.*;

import android.media.AudioManager;
import android.media.AudioAttributes;

import android.animation.TimeInterpolator;

import android.graphics.Bitmap;
import android.graphics.BitmapFactory;

import java.io.File;
import java.io.FileInputStream;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.io.IOException;

public class XMLBattleAnimationEngine {

    /* ===== FLAGS GLOBAIS PADRÃO VIDEO ===== */

    public static volatile boolean animationShow = false;
    public static volatile boolean pausegm = false;
    public static volatile boolean blocktouch = false;
    public static volatile boolean animationDialogShow = false;

    private static Handler handler =
            new Handler(Looper.getMainLooper());

    private static Dialog dialog;
    private static FrameLayout rootLayer;
    private static FrameLayout playerLayer;
    private static FrameLayout cpuLayer;
    private static FrameLayout videoLayer;
    private static FrameLayout touchBlockView;

    private static int screenWidth;
    private static int screenHeight;

    private static Map<String, Bitmap> bitmapCache =
            new HashMap<String, Bitmap>();
    
    private static int baseWidth = 0;
    private static int baseHeight = 0;
    private static float offsetX = 0f;
    private static float offsetY = 0f;
    private static String fitMode = "contain";
    private static float scaleFactor = 1f;
    private static float scaleXFactor = 1f;
    private static float scaleYFactor = 1f;
    public String interpolator = "linear";
    
    private static long animationStartTime = 0; // timestamp do início da animação
    private static int animationOffset = 0;     // offset em ms (para scrubbing)
    private static List<Runnable> scheduledRunnables = new ArrayList<>();
    private static Handler animationHandler = new Handler(Looper.getMainLooper());
    private static String currentXmlPath;
    private static int currentPlayerIndex;
    private static int currentCpuIndex;
    private static VideoView currentVideoView = null;
    private static AnimEvent currentVideoEvent = null;
    private static int eventAbsoluteStart = 0;

    // settings exclusive="true": cada novo evento (mesmo tipo+layer) substitui o anterior
    // no mesmo instante em que fica visivel (sem sobreposicao nem buraco => sem piscar).
    private static boolean exclusiveFrames = false;
    private static Map<String, ImageView> lastView = new HashMap<String, ImageView>();
    // slot (0/1) de quem executa o golpe; o dano vai para o outro slot.
    private static int currentAttackerSlot = 0;
    
    /* ================= PLAY ================= */
    
    public static void play2(
            final Context context,
            final String xmlPath,
            final int playerIndex,
            final int cpuIndex) {
        play2(context, xmlPath, playerIndex, cpuIndex, 0);
    }

    /** attackerSlot: 0 = jogador 1 (LoadData[3]) ataca, 1 = jogador 2 (LoadData[4]) ataca. */
    public static void play2(
            final Context context,
            final String xmlPath,
            final int playerIndex,
            final int cpuIndex,
            final int attackerSlot) {
            
        currentAttackerSlot = (attackerSlot == 1) ? 1 : 0;
        ExecutorService executor = Executors.newSingleThreadExecutor();
        final Handler handler = new Handler(Looper.getMainLooper());
        
        executor.execute(new Runnable() {
            @Override
            public void run() {
                // Background work here
                handler.post(new Runnable() {
                    @Override
                    public void run() {
                        play(context, xmlPath, playerIndex, cpuIndex, false);
                    }
                });
            }
        });
    }
    
    public static void play(
            final Context context,
            final String xmlPath,
            final int playerIndex,
            final int cpuIndex,
            final boolean debug) {

        animationShow = true;
        lastView.clear();
        reportedSprites.clear();
        exclusiveFrames = false;
        
        currentXmlPath = xmlPath;
        currentPlayerIndex = playerIndex;
        currentCpuIndex = cpuIndex;

        DisplayMetrics dm =
                context.getResources().getDisplayMetrics();

        screenWidth = dm.widthPixels;
        screenHeight = dm.heightPixels;

        /* ===== DIALOG FULLSCREEN ===== */

        dialog = new Dialog(context,
                android.R.style.Theme_Black_NoTitleBar_Fullscreen);
        
        dialog.requestWindowFeature(Window.FEATURE_NO_TITLE);
        
        dialog.getWindow().setBackgroundDrawable(
                new android.graphics.drawable.ColorDrawable(android.graphics.Color.TRANSPARENT)
        );

        dialog.getWindow().getDecorView().setSystemUiVisibility(
                View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                | View.SYSTEM_UI_FLAG_FULLSCREEN
                | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
        );

        rootLayer = new FrameLayout(context);
        
        rootLayer.setLayoutParams(
                new FrameLayout.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT
                )
        );
        
        playerLayer = new FrameLayout(context);
        cpuLayer = new FrameLayout(context);
        videoLayer = new FrameLayout(context);
        
        FrameLayout.LayoutParams full =
                new FrameLayout.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT
                );
        
        videoLayer.setLayoutParams(full);
        playerLayer.setLayoutParams(full);
        cpuLayer.setLayoutParams(full);
        
        rootLayer.addView(videoLayer);
        rootLayer.addView(playerLayer);
        rootLayer.addView(cpuLayer);

        dialog.setContentView(rootLayer);

        animationDialogShow = true;

        try {

            DocumentBuilder builder =
                    DocumentBuilderFactory.newInstance()
                            .newDocumentBuilder();

            Document doc =
                    builder.parse(new File(xmlPath));

            Element root =
                    doc.getDocumentElement();

            /* ===== SETTINGS ===== */

            NodeList settingsList =
                    root.getElementsByTagName("settings");

            if (settingsList.getLength() > 0) {

                Element settings =
                        (Element) settingsList.item(0);

                pausegm =
                        "true".equals(
                                settings.getAttribute("pause"));

                blocktouch =
                        "true".equals(
                                settings.getAttribute("blockTouch"));
                
                exclusiveFrames =
                        "true".equals(
                                settings.getAttribute("exclusive"));

                /* fundo da tela: background="black" | "#RRGGBB" | "RRGGBB" (opcional bgAlpha="0..1")
                   fica no indice 0 do rootLayer = cobre a tela e por baixo de tudo */
                String bgAttr = settings.getAttribute("background");
                if (bgAttr != null && bgAttr.length() > 0
                        && !"none".equalsIgnoreCase(bgAttr)) {
                    int bgColor = android.graphics.Color.BLACK;
                    try {
                        if (!"black".equalsIgnoreCase(bgAttr))
                            bgColor = android.graphics.Color.parseColor(
                                    bgAttr.startsWith("#") ? bgAttr : "#" + bgAttr);
                    } catch (Exception ex) {
                        bgColor = android.graphics.Color.BLACK;
                    }
                    View bgView = new View(context);
                    bgView.setBackgroundColor(bgColor);
                    bgView.setAlpha(getFloat(settings, "bgAlpha", 1f));
                    rootLayer.addView(bgView, 0,
                            new FrameLayout.LayoutParams(
                                    ViewGroup.LayoutParams.MATCH_PARENT,
                                    ViewGroup.LayoutParams.MATCH_PARENT));
                }

                fitMode = settings.getAttribute("fit");
                if (fitMode == null || fitMode.length() == 0)
                    fitMode = "contain";
                
                baseWidth = getInt(settings, "baseWidth", 0);
                baseHeight = getInt(settings, "baseHeight", 0);
                
                if (baseWidth > 0 && baseHeight > 0) {
                
                    float sx = (float) screenWidth / baseWidth;
                    float sy = (float) screenHeight / baseHeight;
                
                    if ("stretch".equals(fitMode)) {
                
                        scaleXFactor = sx;
                        scaleYFactor = sy;
                
                        offsetX = 0f;
                        offsetY = 0f;
                
                    } else if ("cover".equals(fitMode)) {
                
                        scaleFactor = Math.max(sx, sy);
                        scaleXFactor = scaleFactor;
                        scaleYFactor = scaleFactor;
                
                        float scaledWidth = baseWidth * scaleFactor;
                        float scaledHeight = baseHeight * scaleFactor;
                
                        offsetX = (screenWidth - scaledWidth) / 2f;
                        offsetY = (screenHeight - scaledHeight) / 2f;
                
                    } else { // contain (padrão)
                
                        scaleFactor = Math.min(sx, sy);
                        scaleXFactor = scaleFactor;
                        scaleYFactor = scaleFactor;
                
                        float scaledWidth = baseWidth * scaleFactor;
                        float scaledHeight = baseHeight * scaleFactor;
                
                        offsetX = (screenWidth - scaledWidth) / 2f;
                        offsetY = (screenHeight - scaledHeight) / 2f;
                    }
                
                } else {
                
                    baseWidth = screenWidth;
                    baseHeight = screenHeight;
                
                    scaleXFactor = 1f;
                    scaleYFactor = 1f;
                
                    offsetX = 0f;
                    offsetY = 0f;
                }
            }

            /* ===== BLOCK TOUCH ===== */

            if (blocktouch) {
                
                dialog.setCancelable(false);
                dialog.setCanceledOnTouchOutside(false);

                /*touchBlockView =
                        new FrameLayout(context);

                touchBlockView.setClickable(true);

                dialog.addContentView(
                        touchBlockView,
                        new ViewGroup.LayoutParams(
                                ViewGroup.LayoutParams.MATCH_PARENT,
                                ViewGroup.LayoutParams.MATCH_PARENT));*/
            }
            
            dialog.getWindow().setLayout(
                    ViewGroup.LayoutParams.MATCH_PARENT,
                    ViewGroup.LayoutParams.MATCH_PARENT
            );
            
            dialog.show();

            NodeList timelines =
                    root.getElementsByTagName("timeline");
            
            /* ===== TIMELINE E SCRUBBING ===== */
    
            int globalOffset = 0;
            int totalDuration = 0;
            
            if (debug) {
    
            // Calcula duração total de todos os timelines
            for (int t = 0; t < timelines.getLength(); t++) {
                Element timeline = (Element) timelines.item(t);
                int loop = getInt(timeline, "loop", 1);
                List<AnimEvent> events = parseEvents(timeline);
                int duration = calculateTotalDuration(events);
                totalDuration += duration * loop;
            }
    
            // Adiciona timeline e botão fechar
            addTimelineAndCloseButton(context, totalDuration);
            }
            
            for (int t = 0; t < timelines.getLength(); t++) {

                Element timeline =
                        (Element) timelines.item(t);

                int loop =
                        getInt(timeline, "loop", 1);

                List<AnimEvent> events =
                        parseEvents(timeline);

                totalDuration =
                        calculateTotalDuration(events);

                for (int l = 0; l < loop; l++) {

                    final int offset =
                            l * totalDuration;

                    for (int i = 0;
                         i < events.size();
                         i++) {

                        final AnimEvent e =
                                events.get(i);
                        
                        eventAbsoluteStart = globalOffset + e.start + offset;
                        
                        Runnable r = new Runnable() {
                            @Override
                            public void run() {
                                execute(context, e, playerIndex, cpuIndex);
                            }
                        };
                        scheduledRunnables.add(r);
                        handler.postDelayed(r, globalOffset + e.start + offset);
                    }
                }
                globalOffset += totalDuration * loop;
            }
            AnimationTime(globalOffset);
            animationStartTime = SystemClock.uptimeMillis();
            animationOffset = 0;
            scheduledRunnables.clear();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
    
    // ================= TIMELINE & CLOSE BUTTON =================
    private static void addTimelineAndCloseButton(final Context ctx, final int totalDuration) {
    
        LinearLayout controls = new LinearLayout(ctx);
        controls.setOrientation(LinearLayout.VERTICAL);
        controls.setBackgroundColor(0x88000000);
        FrameLayout.LayoutParams params = new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT,
                Gravity.BOTTOM
        );
        controls.setLayoutParams(params);
        rootLayer.addView(controls);
    
        // Botão fechar
        Button closeBtn = new Button(ctx);
        closeBtn.setText("Close");
        closeBtn.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                if (dialog != null && dialog.isShowing()) {
                    dialog.dismiss();
                }
                animationShow = false;
                animationDialogShow = false;
                pausegm = false;
                blocktouch = false;
                animationHandler.removeCallbacksAndMessages(null);
            }
        });
        controls.addView(closeBtn);
    
        // Barra de timeline
        final SeekBar timeline = new SeekBar(ctx);
        timeline.setMax(totalDuration);
        timeline.setProgress(0);
        controls.addView(timeline);
    
        // Atualização contínua da barra
        final Runnable updateTimeline = new Runnable() {
            @Override
            public void run() {
                if (animationShow) {
                    int pos = getCurrentAnimationPosition();
                    timeline.setProgress(pos);
                    animationHandler.postDelayed(this, 30);
                }
            }
        };
        animationHandler.post(updateTimeline);
    
        // Scrubbing
        timeline.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            boolean wasPlaying = false;
    
            @Override
            public void onStartTrackingTouch(SeekBar seekBar) {
                wasPlaying = animationShow;
                animationShow = false; // pausa a animação
            }
    
            @Override
            public void onProgressChanged(SeekBar seekBar, int progress, boolean fromUser) {
                if (fromUser) {
                    seekAnimationTo(progress);
                }
            }
    
            @Override
            public void onStopTrackingTouch(SeekBar seekBar) {
                animationShow = wasPlaying; // retoma
            }
        });
    }
    
    private static int getCurrentAnimationPosition() {
            if (!animationShow) return animationOffset;
            return (int) (SystemClock.uptimeMillis() - animationStartTime + animationOffset);
        }
        
    private static void seekAnimationTo(int progress) {
    
        animationOffset = progress;
        animationStartTime = SystemClock.uptimeMillis();
    
        // Remove todos os Runnables futuros
        for (Runnable r : scheduledRunnables) {
            animationHandler.removeCallbacks(r);
        }
        scheduledRunnables.clear();
    
        try {
            DocumentBuilder builder = DocumentBuilderFactory.newInstance().newDocumentBuilder();
            Document doc = builder.parse(new File(currentXmlPath));
            Element root = doc.getDocumentElement();
            NodeList timelines = root.getElementsByTagName("timeline");
    
            int globalOffset = 0;
            playerLayer.removeAllViews();
            cpuLayer.removeAllViews();
            for (int t = 0; t < timelines.getLength(); t++) {
                Element timeline = (Element) timelines.item(t);
                int loop = getInt(timeline, "loop", 1);
                List<AnimEvent> events = parseEvents(timeline);
                int totalDuration = calculateTotalDuration(events);
                int relativeTime = progress - globalOffset;
                Utility.showToast("relativeTime: " + relativeTime);
                
                for (int l = 0; l < loop; l++) {
                    final int offsetLoop = l * totalDuration;
    
                    for (int i = 0; i < events.size(); i++) {
                        final AnimEvent e = events.get(i);

                        if (relativeTime >= e.start && relativeTime <= e.start + e.duration) {
                            if ("video".equals(e.type)) {
                                int videoPos = relativeTime - e.start;
                                if (videoPos < 0) videoPos = 0;
                                else if (videoPos > e.duration) videoPos = e.duration;

                                // Só criar/usar o VideoView se for o vídeo correto
                                if (currentVideoView != null) {
                                    currentVideoView.stopPlayback(); // libera o anterior
                                    videoLayer.removeView(currentVideoView);
                                    currentVideoView = null;
                                }
                                showVideo(Utility.activ, e); // cria VideoView para este evento
                            
                                currentVideoView.seekTo(videoPos);
                            } else {
                                Runnable r = new Runnable() {
                                    @Override
                                    public void run() {
                                        execute(Utility.activ, e, currentPlayerIndex, currentCpuIndex);
                                    }
                                };
                                scheduledRunnables.add(r);
                                animationHandler.postDelayed(r, e.start - relativeTime);
                            }
                        }
                    }
                }
                globalOffset += totalDuration * loop;
            }
        } catch (Exception ex) {
            ex.printStackTrace();
        }
    }

    /* ===== EXECUTOR PADRÃO VIDEO ===== */

    private static void AnimationTime(
            final int duration) {

        ExecutorService executor =
                Executors.newSingleThreadExecutor();

        final Handler mainHandler =
                new Handler(Looper.getMainLooper());

        executor.execute(new Runnable() {

            @Override
            public void run() {

                mainHandler.postDelayed(
                        new Runnable() {

                            @Override
                            public void run() {

                                if (dialog != null
                                        && dialog.isShowing()) {

                                    dialog.dismiss();
                                }

                                animationShow = false;
                                pausegm = false;
                                blocktouch = false;
                                animationDialogShow = false;

                            }

                        }, duration);
            }
        });
    }
    
    private static void addLayeredView(
            FrameLayout layer,
            View view,
            FrameLayout.LayoutParams params,
            int priority) {
    
        int index = 0;
    
        for (int i = 0; i < layer.getChildCount(); i++) {
    
            View child = layer.getChildAt(i);
    
            Object tag = child.getTag();
    
            if (!(tag instanceof AnimEvent)) {
                index = i + 1;
                continue;
            }
    
            AnimEvent existing = (AnimEvent) tag;
    
            // Camadas maiores ficam atrás.
            // Camadas menores ficam na frente.
            if (existing.layer >= priority) {
                index = i + 1;
            } else {
                break;
            }
        }
    
        layer.addView(view, index, params);
    }

    /* ================= EVENT ================= */

    private static class AnimEvent {

        String type;
        String image;
        String videoFile;
        String interpolator;

        int start;
        int duration;
        int damage;
        int seId;
        boolean keep;

        float x;
        float y;
        float moveToX;
        float moveToY;
        float scale = 1f;
        float alpha = 1f;
        float rotation = 0f;
        int layer = 0;
        
        int cropX;
        int cropY;
        int cropWidth;
        int cropHeight;
        
        int sprIndex = -1;
        int sprAno = -1;     // alternativa a sprimg: numero da animacao (ano) do personagem
        int sprPat = 0;      // padrao (quadro) dentro do ano
        String sprPac;
    }

    private static List<AnimEvent> parseEvents(
            Element timeline) {

        List<AnimEvent> list =
                new ArrayList<AnimEvent>();

        NodeList children =
                timeline.getChildNodes();

        for (int i = 0;
             i < children.getLength();
             i++) {

            if (!(children.item(i) instanceof Element))
                continue;

            Element el =
                    (Element) children.item(i);

            AnimEvent e = new AnimEvent();

            e.type = el.getTagName();
            e.start = getInt(el, "start", 0);
            e.duration = getInt(el, "duration", 0);
            e.keep = "true".equals(el.getAttribute("keep"));
            e.damage = getInt(el, "damage", 0);
            e.seId = getInt(el, "se", -1);
            e.layer = getInt(el, "layer", 0);

            e.x = getFloat(el, "x", 0.5f);
            e.y = getFloat(el, "y", 0.5f);

            e.moveToX =
                    getFloat(el, "moveToX", e.x);

            e.moveToY =
                    getFloat(el, "moveToY", e.y);

            e.scale =
                    getFloat(el, "scale", 1f);

            e.alpha =
                    getFloat(el, "alpha", 1f);

            e.rotation =
                    getFloat(el, "rotation", 0f);

            e.interpolator = el.getAttribute("interpolator");
            if (e.interpolator == null || e.interpolator.length() == 0)
                e.interpolator = "linear";

            if ("frame".equals(e.type)
                    || "cpuimage".equals(e.type))
                e.image =
                        el.getAttribute("image");

            if ("video".equals(e.type)) {
                e.videoFile =
                        el.getAttribute("file");
            }
            
            e.cropX = getInt(el, "cropX", -1);
            e.cropY = getInt(el, "cropY", -1);
            e.cropWidth = getInt(el, "cropWidth", -1);
            e.cropHeight = getInt(el, "cropHeight", -1);
            
            if (el.hasAttribute("sprimg")) {
                e.sprIndex = Integer.parseInt(el.getAttribute("sprimg"));
            }
            
            if (el.hasAttribute("sprano")) {
                e.sprAno = Integer.parseInt(el.getAttribute("sprano"));
            }
            
            if (el.hasAttribute("sprpat")) {
                e.sprPat = Integer.parseInt(el.getAttribute("sprpat"));
            }
            
            if (el.hasAttribute("sprpac")) {
                e.sprPac = el.getAttribute("sprpac");
            }
            
            list.add(e);
        }

        return list;
    }

    private static void execute(
            Context ctx,
            AnimEvent e,
            int player,
            int cpu) {
            
        try {

            if ("frame".equals(e.type)) {
    
                if (e.sprIndex >= 0 || e.sprAno >= 0) {
    
                    Bitmap bmp = loadSprite(e, 3 + currentAttackerSlot);
                    if (bmp != null) showImage(ctx, playerLayer, bmp, e);
            
                } else {
            
                    showImage(ctx, playerLayer,
                            "char" + Utility.InttoString(2, player) + "/" + e.image, e);
                }
            } else if ("cpuimage".equals(e.type)) {
                
                // o dano NAO depende mais de o sprite carregar
                if (SPRITE_DEBUG && reportedSprites.add("run:" + e.layer))
                    Utility.showToast("XML cpuimage rodando (layer " + e.layer
                            + ", cpu=" + cpu + ", spr=" + e.sprIndex + ")", true);
                try {
                    if (e.sprIndex >= 0 || e.sprAno >= 0) {
                        Bitmap bmp = loadSprite(e, 3 + (1 - currentAttackerSlot));
                        if (bmp != null) showImage(ctx, cpuLayer, bmp, e);
                    } else {
                        showImage(ctx, cpuLayer,
                                "char" + Utility.InttoString(2, cpu) + "/" + e.image, e);
                    }
                } catch (Throwable t) {
                    android.util.Log.e("XMLAnim", "cpuimage: falha ao desenhar", t);
                }
                if (e.damage > 0)
                    applyDamage(e.damage);
                    
            } else if ("video".equals(e.type)) {
    
                showVideo(ctx, e);
            }
    
            if (e.seId >= 0) {
                final int i = e.seId;
                new Thread(new Runnable() {
                    @Override
                    public void run() {
                        playSE(Utility.activ, i);
                    }
                }).start();
            }
        
        } catch (Throwable e2) {
            android.util.Log.e("XMLAnim", "execute (" + e.type + ")", e2);
        }
    }

    /** true = avisa (toast + log) o resultado de cada sprite do .pac, 1x por animacao. */
    private static final boolean SPRITE_DEBUG = true;
    private static final Set<String> reportedSprites = new HashSet<String>();

    /** Sprite do personagem do slot (3/4) lido como o jogo le (ou de sprpac="nome"). null + aviso se falhar. */
    private static Bitmap loadSprite(AnimEvent e, int slot) {
        String quem = e.sprPac != null ? e.sprPac + ".pac" : "slot" + slot
                + "(char " + TCBManajer.LoadData[slot] + ")";
        String ref = e.sprAno >= 0 ? "ano " + e.sprAno + "/" + e.sprPat : "spr " + e.sprIndex;
        Bitmap bmp = null;
        String erro = null;
        try {
            bmp = e.sprPac != null
                    ? PacSpriteReader.getSpriteForPac(e.sprPac, e.sprIndex, e.sprAno, e.sprPat)
                    : PacSpriteReader.getSpriteForSlot(slot, e.sprIndex, e.sprAno, e.sprPat);
        } catch (Throwable t) {
            erro = t.toString();
            android.util.Log.e("XMLAnim", "sprite " + quem + " " + ref, t);
        }
        if (SPRITE_DEBUG) {
            String key = e.type + ":" + quem + ":" + ref;
            if (reportedSprites.add(key)) {
                Utility.showToast("XML " + e.type + " " + quem + " " + ref + ": "
                        + (bmp != null ? bmp.getWidth() + "x" + bmp.getHeight()
                                : "NULO" + (erro != null ? " (" + erro + ")" : "")), true);
            }
        }
        if (bmp == null)
            android.util.Log.e("XMLAnim", "sprite nulo: " + quem + " " + ref);
        return bmp;
    }

    /* ===== APPLY DAMAGE (mesma regra do TCBManajer.LIFE_DEC) ===== */

    private static void applyDamage(int dmg) {

        int target = 1 - currentAttackerSlot;   // quem apanha

        System.out.println("Damage: " + dmg + " -> slot " + target);

        if (TCBManajer.iTimer == 0 || TCBManajer.Life[1 - target] <= 0)
            return;

        TCBManajer.OldLifeWait[target] = 1;     // anima a barra
        TCBManajer.Life[target] -= dmg;
        if (TCBManajer.Life[target] < 0)
            TCBManajer.Life[target] = 0;
        if (TCBManajer.iPlayMode == 2 && TCBManajer.Life[target] == 0)
            TCBManajer.Life[target] = 1;
    }

    /* ===== IMAGE ===== */
    
    private static void showImage(
            final Context ctx,
            final FrameLayout layer,
            String path,
            final AnimEvent e) {

        Bitmap original = getBitmap(ctx, path);
        if (original == null) return;
        
        Bitmap bmp = original;
        
        if (e.cropWidth > 0 && e.cropHeight > 0) {
            bmp = Bitmap.createBitmap(
                    original,
                    e.cropX,
                    e.cropY,
                    e.cropWidth,
                    e.cropHeight
            );
        }
        
        showImage(ctx, layer, bmp, e);
    }
        
    private static void showImage(
            final Context ctx,
            final FrameLayout layer,
            Bitmap bmp,
            final AnimEvent e) {

        final ImageView iv = new ImageView(ctx);
        iv.setTag(e);
        iv.setImageBitmap(bmp);
        iv.setAlpha(e.alpha);
        iv.setScaleX(e.scale * scaleXFactor);
        iv.setScaleY(e.scale * scaleYFactor);
        // Invisivel ate ser posicionado: antes ele aparecia 1 quadro no canto (0,0),
        // ampliado -> o "clone" no lado esquerdo superior.
        iv.setVisibility(View.INVISIBLE);

        final String key = e.type + ":" + e.layer;
        
        final RotateAnimation rotateAnim = new RotateAnimation(
                0, e.rotation, // de 0° até o valor desejado
                Animation.RELATIVE_TO_SELF, 0.5f,
                Animation.RELATIVE_TO_SELF, 0.5f
        );
        rotateAnim.setDuration(e.duration);
        rotateAnim.setFillAfter(e.keep);
        rotateAnim.setInterpolator(getLegacyInterpolator(e.interpolator));
        
        FrameLayout.LayoutParams lp = new FrameLayout.LayoutParams(
                ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT
        );
    
        addLayeredView(
                layer,
                iv,
                lp,
                e.layer
        );
    
        iv.post(new Runnable() {
            @Override
            public void run() {
                float refWidth = baseWidth;
                float refHeight = baseHeight;
    
                float logicalStartX = refWidth * e.x;
                float logicalStartY = refHeight * e.y;
    
                float logicalEndX = refWidth * e.moveToX;
                float logicalEndY = refHeight * e.moveToY;
    
                float startX = offsetX + logicalStartX * scaleXFactor - iv.getWidth() / 2f;
                float startY = offsetY + logicalStartY * scaleYFactor - iv.getHeight() / 2f;
                final float endX = offsetX + logicalEndX * scaleXFactor - iv.getWidth() / 2f;
                final float endY = offsetY + logicalEndY * scaleYFactor - iv.getHeight() / 2f;
    
                iv.setX(startX);
                iv.setY(startY);
                iv.setVisibility(View.VISIBLE);

                // modo exclusivo: o anterior sai no mesmo instante em que este aparece
                if (exclusiveFrames && !e.keep) {
                    ImageView prev = lastView.put(key, iv);
                    if (prev != null && prev != iv && prev.getParent() == layer) {
                        prev.clearAnimation();
                        layer.removeView(prev);
                    }
                }
    
                // ---- Animação compatível API 9 ----
                TranslateAnimation translate = new TranslateAnimation(
                        0, endX - startX,
                        0, endY - startY
                );
                translate.setDuration(e.duration);
                translate.setFillAfter(e.keep);
                translate.setInterpolator(getLegacyInterpolator(e.interpolator));
    
                AlphaAnimation alpha = new AlphaAnimation(iv.getAlpha(), e.alpha);
                alpha.setDuration(e.duration);
                alpha.setFillAfter(e.keep);
                alpha.setInterpolator(getLegacyInterpolator(e.interpolator));

                // Combina animações
                AnimationSet set = new AnimationSet(true);
                set.addAnimation(translate);
                set.addAnimation(alpha);
                set.addAnimation(rotateAnim);
    
                set.setAnimationListener(new Animation.AnimationListener() {
                    @Override
                    public void onAnimationStart(Animation animation) {}
    
                    @Override
                    public void onAnimationEnd(Animation animation) {
                        if (!e.keep) {
                            if (exclusiveFrames && "frame".equals(e.type)) {
                                // segura o quadro ate o proximo substitui-lo (max 150 ms):
                                // se o proximo atrasar, nao abre buraco
                                iv.postDelayed(new Runnable() {
                                    @Override
                                    public void run() {
                                        layer.removeView(iv);
                                        if (lastView.get(key) == iv)
                                            lastView.remove(key);
                                    }
                                }, 150);
                            } else {
                                layer.removeView(iv);
                            }
                        } else {
                            iv.clearAnimation();
                            iv.setX(endX);
                            iv.setY(endY);
                        }
                    }
    
                    @Override
                    public void onAnimationRepeat(Animation animation) {}
                });
    
                iv.startAnimation(set);
            }
        });
    }
    
    // ---- Interpoladores compatíveis API 9 ----
    private static Interpolator getLegacyInterpolator(String name) {
        if (name == null) return new LinearInterpolator();
        switch (name) {
            case "easeIn": return new AccelerateInterpolator();
            case "easeOut": return new DecelerateInterpolator();
            case "easeInOut": return new AccelerateDecelerateInterpolator();
            case "bounce": return new BounceInterpolator();
            case "overshoot": return new OvershootInterpolator();
            case "linear":
            default: return new LinearInterpolator();
        }
    }

    private static void showVideo(
            Context ctx,
            AnimEvent e) {
            
        final VideoView vv =
                new VideoView(ctx);
                
        currentVideoView = vv;
        currentVideoEvent = e;
                
        FrameLayout.LayoutParams layoutParams =
                new FrameLayout.LayoutParams(
                        ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT
                );
    
        layoutParams.gravity = Gravity.CENTER;
    
        videoLayer.addView(vv, layoutParams);

        File file = AndroidData.getFile(ctx, "Config/xml/" + e.videoFile);
        vv.setVideoPath(file.getAbsolutePath());
        
        vv.setOnPreparedListener(new MediaPlayer.OnPreparedListener() {
            @Override
            public void onPrepared(MediaPlayer vp) {
                vp.setVolume(1f, 1f);
                AudioManager audioManager =
                    (AudioManager) Utility.activ.getSystemService(Context.AUDIO_SERVICE);
                audioManager.requestAudioFocus(
                        null,
                        AudioManager.STREAM_MUSIC,
                        AudioManager.AUDIOFOCUS_GAIN
                );
                if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.LOLLIPOP) {
                    vp.setAudioAttributes(
                            new AudioAttributes.Builder()
                                    .setUsage(AudioAttributes.USAGE_MEDIA)
                                    .setContentType(AudioAttributes.CONTENT_TYPE_MOVIE)
                                    .build()
                    );
                } else {
                    vp.setAudioStreamType(AudioManager.STREAM_MUSIC);
                }
                vv.start();
            }
        });
        vv.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
            @Override
            public void onCompletion(MediaPlayer mp) {
                videoLayer.removeView(vv);
            }
        });
    }

    private static Bitmap getBitmap(
            Context ctx,
            String path) {

        if (bitmapCache.containsKey(path))
            return bitmapCache.get(path);

        Bitmap bmp =
                BitmapFactory.decodeFile(
                        AndroidData.getFile(ctx, "Config/xml/" + path).getAbsolutePath());

        if (bmp != null)
            bitmapCache.put(path, bmp);
        else Utility.showToast("getBitmap: null");

        return bmp;
    }

    private static void playSE(
            Context ctx,
            int id) {

        if (id > 65535) {
            String path = AndroidData.getFile(ctx, "se_" + id + ".ogg").getAbsolutePath();
    
            final MediaPlayer mp =
                    MediaPlayer.create(ctx, Uri.parse(path));
    
            if (mp == null) return;
    
            mp.setOnCompletionListener(
                    new MediaPlayer.OnCompletionListener() {
                        @Override
                        public void onCompletion(MediaPlayer mp) {
                            mp.release();
                        }
                    });
    
            mp.start();
        } else {
            Utility.GetGlobalWork().getTCBM().PlaySE2(Utility.GetGlobalWork(), id);
        }
    }

    private static int calculateTotalDuration(
            List<AnimEvent> list) {

        int max = 0;

        for (int i = 0;
             i < list.size();
             i++) {

            AnimEvent e = list.get(i);
            max = Math.max(max,
                    e.start + e.duration);
        }

        return max;
    }

    private static int getInt(
            Element e,
            String a,
            int d) {

        if (e.hasAttribute(a))
            return Integer.parseInt(
                    e.getAttribute(a));

        return d;
    }

    private static float getFloat(
            Element e,
            String a,
            float d) {

        if (e.hasAttribute(a))
            return Float.parseFloat(
                    e.getAttribute(a));

        return d;
    }
    
    /**
     * Leitor de sprites do .pac IGUAL ao do jogo (GameData.readPacBytes/Init/InitFromZip + TCBManajer.DrawImage):
     *  - bytes do pac: pelo proprio jogo (GetResData2 -> mesmo nome, slotpath/slotprefix, char/chardemo/charf, assets);
     *  - criptografia "gdgohan" (a versao anterior decifrava e DESCARTAVA o resultado);
     *  - pac em ZIP (.cnv/.dac/imagens ordenados por nome) ou tabela de entradas (tags png/cnv/dac);
     *  - todas as texturas contam no indice (png, jpg, webp, gif...), como em imageList do jogo;
     *  - cnv: registros de 9 bytes [src, x, y, w, h] (short BE), x2 nos chars (var13 = 2 no DrawImage);
     *  - dac: ano -> padrao -> img (mesma conta do _ActReqMain).
     */
    public static class PacSpriteReader {

        private static class PacData {
            List<Bitmap> images = new ArrayList<Bitmap>();   // null = textura que nao decodifica (mantem o indice)
            byte[] cnv;
            byte[] dac;
            boolean isChar = true;
            // modo Dump antigo (cortes ja prontos)
            List<Bitmap> dumpSprites;
        }

        private static final Map<String, PacData> cache = new HashMap<String, PacData>();

        private PacSpriteReader() {}

        /* ---------- API ---------- */

        /** Sprite do personagem que esta no slot 3/4 do jogo (nome do pac resolvido pelo proprio jogo). */
        public static Bitmap getSpriteForSlot(int slot, int sprIndex, int ano, int pat) throws Exception {
            GlobalWork gw = Utility.GetGlobalWork();
            TCBManajer t = gw.getTCBM();
            int type = t.IDList[slot];
            int id = TCBManajer.LoadData[slot];
            String normal = t.GetResName2(gw, type, id);
            String name = StoryChar.resName(slot, id, normal);
            String key = "slot:" + name;
            PacData d = cache.get(key);
            if (d == null) {
                byte[] raw = name.equals(normal) ? t.GetResData2(gw, type, id) : Utility.readDataRaw(Utility.activ, name + ".pac");
                d = parsePac(raw, true);
                if (d == null || (d.cnv == null && d.dumpSprites == null))
                    d = fromDump(name + ".pac", d);
                if (d == null)
                    throw new IllegalStateException("pac nao encontrado: " + name + ".pac");
                if (cache.size() > 6) cache.clear();
                cache.put(key, d);
            }
            return crop(d, sprIndex, ano, pat);
        }

        /** Sprite de um pac escolhido pelo XML (sprpac="nome", sem .pac). */
        public static Bitmap getSpriteForPac(String pacName, int sprIndex, int ano, int pat) throws Exception {
            String key = "pac:" + pacName;
            PacData d = cache.get(key);
            if (d == null) {
                byte[] raw = Utility.readDataRaw(Utility.activ, pacName + ".pac");
                boolean isChar = pacName.matches("(?i).*char\\d+$");
                d = parsePac(raw, isChar);
                if (d == null || (d.cnv == null && d.dumpSprites == null))
                    d = fromDump(pacName + ".pac", d);
                if (d == null)
                    throw new IllegalStateException("pac nao encontrado: " + pacName + ".pac");
                if (cache.size() > 6) cache.clear();
                cache.put(key, d);
            }
            return crop(d, sprIndex, ano, pat);
        }

        /** Compatibilidade: caminho de arquivo .pac. */
        public static Bitmap getSprite(String pacPath, int index) throws Exception {
            String n = new File(pacPath).getName();
            if (n.toLowerCase().endsWith(".pac")) n = n.substring(0, n.length() - 4);
            return getSpriteForPac(n, index, -1, 0);
        }

        /* ---------- recorte ---------- */

        private static int s16be(byte[] b, int p) {
            return (short) (((b[p] & 0xFF) << 8) | (b[p + 1] & 0xFF));
        }

        private static int s16le(byte[] b, int p) {
            return (short) (((b[p + 1] & 0xFF) << 8) | (b[p] & 0xFF));
        }

        private static Bitmap crop(PacData d, int index, int ano, int pat) {
            if (ano >= 0) {
                index = imgOfAno(d.dac, ano, pat);
                if (index < 0) return null;
            }
            if (d.dumpSprites != null)
                return (index >= 0 && index < d.dumpSprites.size()) ? d.dumpSprites.get(index) : null;
            if (d.cnv == null || index < 0) return null;
            int p = index * 9;
            if (p + 8 >= d.cnv.length) return null;
            int src = d.cnv[p] & 0xFF;
            int x = s16be(d.cnv, p + 1);
            int y = s16be(d.cnv, p + 3);
            int w = s16be(d.cnv, p + 5);
            int h = s16be(d.cnv, p + 7);
            if (d.isChar) { x <<= 1; y <<= 1; w <<= 1; h <<= 1; }
            if (src >= d.images.size()) return null;
            Bitmap base = d.images.get(src);
            if (base == null || w <= 0 || h <= 0) return null;
            if (x < 0) { w += x; x = 0; }
            if (y < 0) { h += y; y = 0; }
            if (x + w > base.getWidth()) w = base.getWidth() - x;
            if (y + h > base.getHeight()) h = base.getHeight() - y;
            if (w <= 0 || h <= 0) return null;
            return Bitmap.createBitmap(base, x, y, w, h);
        }

        /** ano -> img do primeiro (ou N-esimo) padrao. Mesma conta do TCBManajer (_SetAct/_ActReqMain). -1 se nao existe. */
        static int imgOfAno(byte[] dac, int ano, int pat) {
            try {
                if (dac == null || dac.length < 8) return -1;
                int nAno = s16le(dac, 2);
                int tbl = s16le(dac, 4);
                int base = s16le(dac, 6);
                if (ano < 0 || ano >= nAno) return -1;
                int v = s16le(dac, ano * 2 + tbl);
                if (v == -1) return -1;
                int p = (v << 2) + base;
                int flags = dac[p] & 0xFF; p++;
                int mpt = dac[p] & 0xFF; p++;
                if ((flags & 4) != 0) p++;
                int apt = p;
                if ((flags & 2) != 0) apt = p + (dac[p] & 0xFF) * 6 + 1;
                if (pat < 0 || pat >= mpt) pat = 0;
                int q = apt + (pat << 1);
                int off = (((dac[q + 1] & 0xFF) << 8) | (dac[q] & 0xFF)) + apt + (mpt << 1);
                int f2 = dac[off] & 0xFF; off++;
                if ((f2 & 32) != 0) off += ((dac[off] & 0x80) == 0) ? 1 : 2;
                return s16le(dac, off);
            } catch (RuntimeException e) {
                return -1;
            }
        }

        /* ---------- leitura do pac ---------- */

        private static byte[] decrypt(byte[] bytes) throws Exception {
            byte[] marker = "gdgohan".getBytes("UTF-8");
            if (bytes == null || !GameData.startsWith(bytes, marker)) return bytes;
            if (GameData.key1 == null) GameData.key1 = GameData.hexStringToByteArray("EFC12001DCF7BB72FACBF201");
            if (GameData.key2 == null) GameData.key2 = GameData.hexStringToByteArray("7A7565206D6F64736D6F6473");
            bytes = bytes.clone();   // nao mexe no array do chamador
            for (int i = 0; i < bytes.length; i++) {
                if (bytes[i] == 1) bytes[i] = 5;
                else if (bytes[i] == 5) bytes[i] = 1;
            }
            byte[] out = new byte[bytes.length - marker.length];
            System.arraycopy(bytes, marker.length, out, 0, out.length);
            GameData.xorInPlace(out, GameData.key1);
            GameData.xorInPlace(out, GameData.key2);
            return out;                       // <- a versao antiga esquecia de usar isto
        }

        private static PacData parsePac(byte[] raw, boolean isChar) throws Exception {
            if (raw == null || raw.length < 4) return null;
            byte[] bytes = decrypt(raw);
            PacData d = new PacData();
            d.isChar = isChar;
            if (GameData.isZip(bytes)) parseZip(bytes, d);
            else parseTable(bytes, d);
            return d;
        }

        private static Bitmap decode(byte[] b, int off, int len) {
            try {
                return BitmapFactory.decodeByteArray(b, off, len);
            } catch (Throwable t) {
                return null;
            }
        }

        private static void parseTable(byte[] src, PacData d) {
            int count = (src[0] & 0xFF) | ((src[1] & 0xFF) << 8);
            for (int i = 0; i < count; i++) {
                int tp = (i << 4) + 2;
                if (tp + 11 >= src.length) break;
                int rel = (src[tp] & 0xFF) | ((src[tp + 1] & 0xFF) << 8)
                        | ((src[tp + 2] & 0xFF) << 16) | ((src[tp + 3] & 0xFF) << 24);
                int size = (src[tp + 4] & 0xFF) | ((src[tp + 5] & 0xFF) << 8)
                        | ((src[tp + 6] & 0xFF) << 16) | ((src[tp + 7] & 0xFF) << 24);
                int tag = tp + 8;
                int pos = (count << 4) + 2 + rel;
                if (pos < 0 || size < 0 || pos + size > src.length) continue;
                boolean png = src[tag] == 112 && src[tag + 1] == 110 && src[tag + 2] == 103;
                if (png || FormatDetector.isTexture(src, pos, size)) {
                    d.images.add(decode(src, pos, size));
                } else if (src[tag] == 99 && src[tag + 1] == 110 && src[tag + 2] == 118) {          // "cnv"
                    d.cnv = Arrays.copyOfRange(src, pos, pos + size);
                } else if (src[tag] == 100 && src[tag + 1] == 97 && src[tag + 2] == 99) {           // "dac"
                    d.dac = Arrays.copyOfRange(src, pos, pos + size);
                }
            }
        }

        private static void parseZip(byte[] zip, PacData d) throws Exception {
            List<String> names = new ArrayList<String>();
            Map<String, byte[]> data = new HashMap<String, byte[]>();
            java.util.zip.ZipInputStream zis =
                    new java.util.zip.ZipInputStream(new java.io.ByteArrayInputStream(zip));
            try {
                java.util.zip.ZipEntry en;
                while ((en = zis.getNextEntry()) != null) {
                    if (en.isDirectory()) continue;
                    java.io.ByteArrayOutputStream bo = new java.io.ByteArrayOutputStream();
                    byte[] buf = new byte[8192];
                    int n;
                    while ((n = zis.read(buf)) > 0) bo.write(buf, 0, n);
                    names.add(en.getName());
                    data.put(en.getName(), bo.toByteArray());
                }
            } finally {
                zis.close();
            }
            Collections.sort(names, new Comparator<String>() {
                @Override
                public int compare(String a, String b) {
                    return a.compareToIgnoreCase(b);
                }
            });
            for (String en : names) {
                String name = en.replace('\\', '/').toLowerCase();
                int slash = name.indexOf('/');
                String first = slash > 0 ? name.substring(0, slash) : null;
                if (first != null && CharT.isSubFolder(first)) continue;   // subforma
                if (first == null && name.endsWith(".zip")
                        && CharT.isSubFolder(name.substring(0, name.length() - 4))) continue;
                byte[] b = data.get(en);
                if (name.endsWith(".dac.txt")) {
                    d.dac = com.zue.gd.util.PacBuilder.buildDacBinary(b);
                } else if (name.endsWith(".cnv.txt") || name.endsWith(".bin.txt")
                        || name.endsWith(".act") || name.endsWith(".bin")) {
                    continue;
                } else if (name.endsWith(".cnv")) {
                    d.cnv = b;
                } else if (name.endsWith(".dac")) {
                    d.dac = b;
                } else if (FormatDetector.isTexture(b)) {
                    d.images.add(decode(b, 0, b.length));
                }
            }
        }

        /* ---------- modo Dump (pasta extraida) ---------- */

        private static PacData fromDump(String pacFileName, PacData fallback) {
            try {
                // a pasta do Dump nao leva o ".pac"; dumpRoot procura nos mods e no jogo base
                String folder = pacFileName.endsWith(".pac") ? pacFileName.substring(0, pacFileName.length() - 4) : pacFileName;
                File dumpDir = new File(new File(com.zue.gd.util.Compiler.dumpRoot(folder), "Dump"), folder);
                if (!dumpDir.exists()) return fallback;
                File cnvFile = findCnvFile(dumpDir);
                if (cnvFile == null) return fallback;
                PacData d = new PacData();
                d.dumpSprites = new ArrayList<Bitmap>();
                int[][] sp = parseCnvTxt(cnvFile);
                for (int[] e : sp) {
                    File img = new File(dumpDir, Utility.InttoString(3, e[0]) + ".png");
                    Bitmap base = img.exists() ? BitmapFactory.decodeFile(img.getAbsolutePath()) : null;
                    Bitmap piece = null;
                    if (base != null && e[3] > 0 && e[4] > 0
                            && e[1] + e[3] <= base.getWidth() && e[2] + e[4] <= base.getHeight())
                        piece = Bitmap.createBitmap(base, e[1], e[2], e[3], e[4]);
                    d.dumpSprites.add(piece);
                }
                return d;
            } catch (Throwable t) {
                android.util.Log.e("XMLAnim", "dump", t);
                return fallback;
            }
        }

        private static File findCnvFile(File dir) {
            File[] files = dir.listFiles();
            if (files == null) return null;
            for (File f : files)
                if (f.getName().endsWith(".cnv.txt")) return f;
            return null;
        }

        private static int[][] parseCnvTxt(File file) throws Exception {
            List<int[]> list = new ArrayList<int[]>();
            BufferedReader reader = new BufferedReader(
                    new InputStreamReader(new FileInputStream(file), "UTF-8"));
            String line;
            while ((line = reader.readLine()) != null) {
                line = line.trim();
                if (!line.startsWith("$SPR_")) continue;
                list.add(new int[]{extractValue(line, "$src:"), extractValue(line, "$x:"),
                        extractValue(line, "$y:"), extractValue(line, "$w:"), extractValue(line, "$h:")});
            }
            reader.close();
            return list.toArray(new int[0][]);
        }

        private static int extractValue(String line, String key) {
            int start = line.indexOf(key);
            if (start == -1) return 0;
            start += key.length();
            int end = line.indexOf(",", start);
            if (end == -1) end = line.indexOf("}", start);
            return Integer.parseInt(line.substring(start, end).trim());
        }
    }
}
