package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.DialogInterface;
import android.view.KeyEvent;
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
import java.io.ByteArrayOutputStream;
import java.io.IOException;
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

public class StoryMode {

    /* =========================
       ESTRUTURAS
       ========================= */

    static class StoryFrame {
        String frame;
        String charframe;
        String dialog;
        String dialogImage;
        String music;
        String musicloop;
        String pa;
        String paloop;
        String back;
        String player;
        String cpu;
        String cpuchar; // pasta em Config/Story/ com o pac exclusivo da CPU
        String cpusub;  // subforma inicial da CPU
        // gatilhos de diálogo durante a luta: trigger=<condição> | <frame>[-<frame>]
        ArrayList<String> triggers = new ArrayList<>();
        // Específicos do frame (-1 = não definido -> cai para episódio/saga/personagem)
        int dialogs = -1;
        int rounds = -1;
        int boss = -1;
        boolean triggerp = true;
        int duration = 5;
    }

    static class StoryCharacter {
        ArrayList<StoryFrame> frames = new ArrayList<>();
        // Padrão do [charNN] (último fallback da cascata), -1 = não definido
        int dialogs = -1;
        int fights = -1;
        int rounds = -1;
        int boss = -1;
    }
    
    public volatile static boolean none;

    public static HashMap<Integer, StoryCharacter> storyMap = new HashMap<Integer, StoryCharacter>();

    private static int currentChar = 0;
    public static volatile int currentIndex = 0;
    private static int currentDialog = 0;
    private static int currentDialogLimit = 0;
    // Seleção do menu: sobrevive ao reset() (o loadScript roda DEPOIS do clique no episódio)
    private static StoryMenuModels.Saga selSaga;
    private static StoryMenuModels.Episode selEp;
    private static boolean epiloguePending = false;
    /** true se o jogador saiu do menu de sagas com o botão voltar (o jogo deve ir para o menu principal). */
    public volatile static boolean cancelled = false;
    private static boolean inEpisodeMenu = false;
    private static int menuDifficulty = 0;
    private static int w = 0;
    private static int h = 0;
    private static boolean nonBlockingTrigger = false;

    /* =========================
       UI
       ========================= */

    private static ImageView imageView;
    private static VideoView videoView;
    private static ImageView dialogImage;
    private static TextView dialogText;
    public static FrameLayout dialogContainer;

    public static boolean isVisible = false;
    public static MediaPlayer audio;
    public volatile static boolean pauseGame = false;
    private static Dialog storyDialog;
    private static ImageView charFrameImage;
    public static ImageView charFrameImage2;
    public volatile static int charId = -1;
    public volatile static int iStagePoint = -1;
    public volatile static int iStageMax = -1;
    public volatile static int boss = -1;
    public volatile static SagaCarouselView carouselView;
    public volatile static int storyStart;
    public volatile static int storyEnd;
    public volatile static boolean newMenu = true;
    public volatile static StoryMenuModels.Saga currentSaga;
    public volatile static StoryMenuModels.Episode currentEp;
    
    /* =========================
       API
       ========================= */

    public static void loadScript(int i, int difficulty) {
        StoryMenuModels.Saga keepSaga = currentSaga;
        StoryMenuModels.Episode keepEp = currentEp;
        reset();
        currentSaga = keepSaga;
        currentEp = keepEp;
        if (audio != null) { try { audio.release(); } catch (Exception e) { } }
        audio = new MediaPlayer();
        storyMap.clear();
        StoryChar.invalidateSubNames();
        try {
            InputStream is = ModLoader.openStory(Utility.activ);
            BufferedReader br = new BufferedReader(new InputStreamReader(is));

            String line;
            StoryCharacter currentCharacter = null;
            StoryFrame currentFrame = null;
            boolean check = false;
            boolean inCharSection = false;
            boolean extra = false; // dentro de um StoryMode.ini extra (Multiple/Loja): acrescenta frames ao personagem existente

            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.equals(ModLoader.STORY_EXTRA_MARK)) { extra = true; check = false; currentCharacter = null; currentFrame = null; inCharSection = false; continue; }
                if (line.length() == 0 || line.startsWith(";")) continue;
                String[] difficultyStr = {"Easy", "Normal", "Hard", "Generic"};
                
                if (line.startsWith("[" + difficultyStr[3]) || !check && line.startsWith("[" + difficultyStr[difficulty])) {
                    check = true;
                    continue;
                }
                
                for (String str : difficultyStr) if (line.startsWith("[" + str) && check) check = false;
                if (!check) continue;
                
                if (line.startsWith("[char")) {
                    String num = line.substring(5, line.length() - 1);
                    int charNum = Integer.parseInt(num);
                    currentCharacter = extra ? storyMap.get(charNum) : null;
                    if (currentCharacter == null) {
                        currentCharacter = new StoryCharacter();
                        storyMap.put(charNum, currentCharacter);
                    }
                    currentFrame = null;
                    inCharSection = true;
                }
                else if (currentCharacter != null) {
                    if (line.matches("\\[\\d+\\]")) {
                        currentFrame = new StoryFrame();
                        currentCharacter.frames.add(currentFrame);
                        inCharSection = false;
                    }
                    else if (line.startsWith("[")) {
                        // [menu_sagas], [saga ...], [episode ...]: lidos pelo StoryRepository
                        inCharSection = false;
                    }
                    else if (line.indexOf('=') != -1) {
                        int separator = line.indexOf('=');
                        if (separator == -1) continue;
                        
                        String key = line.substring(0, separator).trim();
                        String val = line.substring(separator + 1).trim();
                        
                        if (key.isEmpty() || val.isEmpty()) continue;

                        if (currentFrame != null) {
                            if (key.equals("frame")) currentFrame.frame = val;
                            else if (key.equals("charframe")) currentFrame.charframe = val;
                            else if (key.equals("dialog")) currentFrame.dialog = val;
                            else if (key.equals("dialogImage")) currentFrame.dialogImage = val;
                            else if (key.equals("music")) currentFrame.music = val;
                            else if (key.equals("musicloop")) currentFrame.musicloop = val;
                            else if (key.equals("charaudio")) currentFrame.pa = val;
                            else if (key.equals("charaudioloop")) currentFrame.paloop = val;
                            else if (key.equals("back")) currentFrame.back = val;
                            else if (key.equals("player")) currentFrame.player = val;
                            else if (key.equals("cpu")) currentFrame.cpu = val;
                            else if (key.equals("cpuchar")) currentFrame.cpuchar = val;
                            else if (key.equals("cpusub")) currentFrame.cpusub = val;
                            else if (key.equals("trigger")) currentFrame.triggers.add(val);
                            else if (key.equals("triggerpause")) currentFrame.triggerp = val.equals("true");
                            else if (key.equals("duration")) currentFrame.duration = parseIntSafe(val, 5);
                            else if (key.equals("dialogs")) currentFrame.dialogs = parseIntSafe(val, -1);
                            else if (key.equals("rounds")) currentFrame.rounds = parseIntSafe(val, -1);
                            else if (key.equals("boss")) currentFrame.boss = parseIntSafe(val, -1);
                        }
                        else if (inCharSection) {
                            // formato antigo: valores direto em [charNN] (padrão do personagem)
                            if (key.equals("dialogs")) currentCharacter.dialogs = parseIntSafe(val, -1);
                            else if (key.equals("fights")) currentCharacter.fights = parseIntSafe(val, -1);
                            else if (key.equals("rounds")) currentCharacter.rounds = parseIntSafe(val, -1);
                            else if (key.equals("boss")) currentCharacter.boss = parseIntSafe(val, -1);
                        }
                    }
                }
            }

            br.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
        applySelection(); // frames já carregados: resolve fights/boss/rounds em cascata
    }
    
    private static void applyTouchMode(Dialog d, boolean passThrough) {
        Window w = d.getWindow();
        if (w == null) return;
        int f = WindowManager.LayoutParams.FLAG_NOT_TOUCHABLE
              | WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE;
        if (passThrough) w.addFlags(f); else w.clearFlags(f);
    }
    
    public static void showMenuSagas(final int id, final int difficulty) {
        try {
            // Inicializa variáveis globais
            charId = id;
            currentChar = id;
            pauseGame = true;
            cancelled = false;
            inEpisodeMenu = false;
            menuDifficulty = difficulty;
            
            ExecutorService executor = Executors.newSingleThreadExecutor();
            final Handler handler = new Handler(Looper.getMainLooper());
            executor.execute(new Runnable() {
                @Override
                public void run() {
                    handler.post(new Runnable() {
                        @Override
                        public void run() {
                        if (storyDialog != null && storyDialog.isShowing()) {
                            storyDialog.dismiss();
                        }
                        storyDialog = null;
                        
                        int diff = difficulty;
                
                        // Carrega menu do char e dificuldade
                        StoryRepository.loadMenu();
                        StoryMenuModels.CharacterStory cs = null;
                        try {
                            cs = StoryRepository.data.get(charId).get(difficulty);
                        } catch (Exception e) {
                        }
                        if (cs == null || cs.menu == null) {
                            if (StoryRepository.data == null) {
                                pauseGame = false;
                                none = true;
                                Utility.check[9] = false;
                                return;
                            }
                            HashMap<Integer, StoryMenuModels.CharacterStory> characterData = StoryRepository.data.get(charId);
                            if (characterData == null) {
                                pauseGame = false;
                                none = true;
                                Utility.check[9] = false;
                                return;
                            }
                            cs = characterData.get(3);
                            diff = 3;
                        }
                        if (cs == null || cs.menu == null) {
                            pauseGame = false;
                            none = true;
                            Utility.check[9] = false;
                            return;
                        }
                
                        Context ctx = Utility.activ;
                        
                        if (cs.menu.music != null && !cs.menu.music.isEmpty()) {
                            if (cs.menu.music.equals("null".toLowerCase()))
                                resetMP(SoundEffect.getInstance().getMP());
                            else startMusic(cs.menu.music, (float)((double)((float)(TCBManajer.ConfigData[2] & 255) / 100.0F) * 0.7D), SoundEffect.getInstance().getMP(), cs.menu.musicloop);
                        }
                        
                        // Cria diálogo/layout temporário se não existir
                        if (storyDialog == null) {
                            storyDialog = new Dialog(ctx, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
                            FrameLayout root = new FrameLayout(ctx);
                
                            // Background
                            imageView = new ImageView(ctx);
                            imageView.setScaleType(ImageView.ScaleType.FIT_XY);
                            root.addView(imageView, new FrameLayout.LayoutParams(
                                    FrameLayout.LayoutParams.MATCH_PARENT,
                                    FrameLayout.LayoutParams.MATCH_PARENT
                            ));
                
                            // CharFrame
                            charFrameImage = new ImageView(ctx);
                            charFrameImage.setScaleType(ImageView.ScaleType.FIT_XY);
                            root.addView(charFrameImage, new FrameLayout.LayoutParams(
                                    FrameLayout.LayoutParams.MATCH_PARENT,
                                    FrameLayout.LayoutParams.MATCH_PARENT
                            ));
                            
                            charFrameImage2 = new ImageView(ctx);
                            charFrameImage2.setScaleType(ImageView.ScaleType.FIT_XY);
                            root.addView(charFrameImage2, new FrameLayout.LayoutParams(
                                    FrameLayout.LayoutParams.MATCH_PARENT,
                                    FrameLayout.LayoutParams.MATCH_PARENT
                            ));
                
                            // Texto
                            dialogText = new TextView(ctx);
                            dialogText.setTextColor(0xFFFFFFFF);
                            dialogText.setTextSize(18);
                            dialogText.setPadding(40, 60, 40, 60);
                            dialogText.setGravity(Gravity.TOP | Gravity.LEFT);
                            FrameLayout.LayoutParams textParams = new FrameLayout.LayoutParams(
                                    FrameLayout.LayoutParams.MATCH_PARENT,
                                    FrameLayout.LayoutParams.WRAP_CONTENT
                            );
                            textParams.gravity = Gravity.BOTTOM | Gravity.CENTER_HORIZONTAL;
                            root.addView(dialogText, textParams);
                
                            // Carousel de sagas
                            carouselView = new SagaCarouselView(ctx);
                            FrameLayout.LayoutParams carouselParams = new FrameLayout.LayoutParams(
                                    FrameLayout.LayoutParams.MATCH_PARENT,
                                    dp(250)
                            );
                            carouselParams.gravity = Gravity.CENTER_VERTICAL | Gravity.CENTER_HORIZONTAL;
                            root.addView(carouselView, carouselParams);
                
                            storyDialog.setContentView(root);
                            installMenuBackHandler(storyDialog);
                        }
                
                        // Aplica BG
                        setMedia(imageView, "Config/" + cs.menu.bg, true);
                
                        // CharFrame
                        if (cs.menu.frame != null && !cs.menu.frame.isEmpty()) {
                            setMedia(charFrameImage, "Config/" + cs.menu.frame.split("\\|")[0].trim(), true);
                            charFrameImage.setVisibility(View.VISIBLE);
                            charFrameImage2.setVisibility(View.VISIBLE);
                        }
                
                        // Texto
                        dialogText.setText(cs.menu.text != null ? cs.menu.text : "");
                
                        // Boca animada
                        if (cs.menu.mouthpack != null && !cs.menu.mouthpack.isEmpty()) {
                            TalkingTextPlayer.play(cs.menu.text != null ? cs.menu.text : "", "Config/" + cs.menu.mouthpack);
                        }
                        
                        final int diff2 = diff;
                
                        // Carousel de sagas
                        carouselView.setSagas(cs.sagas);
                        carouselView.setOnSagaClickListener(new SagaCarouselView.OnSagaClickListener() {
                            @Override
                            public void onSagaClicked(StoryMenuModels.Saga saga) {
                                // Aqui o controlador externo pode iniciar o episódio
                                showEpisodeMenu(saga, diff2);
                            }
                        });
                
                        // Mostra o menu
                        if (!storyDialog.isShowing()) storyDialog.show();
                        applyFullscreenDialog(storyDialog);
                        isVisible = true;
                    }
                });
            }
        });
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
    
    private static void showEpisodeMenu(final StoryMenuModels.Saga saga, final int difficulty) {
        if (saga == null) return;
        inEpisodeMenu = true;
        if (saga.episodes != null) carouselView.setEpisodes(saga.episodes);
        
        currentSaga = saga;
        
        selSaga = saga;

        setMedia(imageView, "Config/" + saga.bg, true);

        // CharFrame
        if (saga.frame != null && !saga.frame.isEmpty()) {
            setMedia(charFrameImage, "Config/" + saga.frame.split("\\|")[0].trim(), true);
            charFrameImage.setVisibility(View.VISIBLE);
            charFrameImage2.setVisibility(View.VISIBLE);
        }

        // Texto
        dialogText.setText(saga.text != null ? saga.text : "");

        // Boca animada
        if (saga.mouthpack != null && !saga.mouthpack.isEmpty()) {
            TalkingTextPlayer.play(saga.text != null ? saga.text : "", "Config/" + saga.mouthpack);
        }

        carouselView.setOnEpisodeClickListener(
            new SagaCarouselView.OnEpisodeClickListener() {
                @Override
                public void onEpisodeClicked(StoryMenuModels.Episode ep) {
                    
                    inEpisodeMenu = false;
                    currentEp = ep;
                    selEp = ep;
                    storyStart = ep.storyStart;
                    storyEnd   = ep.storyEnd;
                    epiloguePending = false;
                    loadScript(currentChar, difficulty); // show() precisa do script desta dificuldade já carregado

                    hideMenuSagas(true);
                    storyDialog = null;
                    show();
                }
            }
        );
    }
    
    /** Voltar no menu: episódios -> lista de sagas; lista de sagas -> sai (cancelled = true). */
    private static void onMenuBack() {
        if (inEpisodeMenu) {
            inEpisodeMenu = false;
            showMenuSagas(currentChar, menuDifficulty);
        } else {
            cancelled = true;
            hideMenuSagas(false); // libera o pauseGame para a thread do jogo continuar
        }
    }

    private static void installMenuBackHandler(Dialog d) {
        d.setCancelable(false); // sem isso o Dialog fecha sozinho e o pauseGame fica true para sempre
        d.setOnKeyListener(new DialogInterface.OnKeyListener() {
            @Override
            public boolean onKey(DialogInterface dialog, int keyCode, KeyEvent event) {
                if (keyCode != KeyEvent.KEYCODE_BACK) return false;
                if (event.getAction() == KeyEvent.ACTION_UP) onMenuBack();
                return true;
            }
        });
    }

    public static void hideMenuSagas(boolean z) {
        stopAllAnimations();
        stopAudio();
        pauseGame = z;
        isVisible = false;
        if (storyDialog != null && storyDialog.isShowing()) storyDialog.dismiss();
    }

    public static void reset() {
        iStagePoint = -1;
        iStageMax = -1;
        boss = -1;
        currentSaga = null;
        currentEp = null;
    }
    
    public static void setStagePoint() {
        if (iStagePoint > 0) TCBManajer.iStagePoint = iStagePoint;
        else {
            TCBManajer.iStagePoint = -1;
            TCBManajer.WinPoint[0] = 2;
        }
    }
    
    private static int parseIntSafe(String v, int def) {
        try { return Integer.parseInt(v.trim().replaceAll("\\s+", "")); }
        catch (Exception e) { return def; }
    }

    private static StoryFrame frameAt(int idx) {
        StoryCharacter ch = storyMap.get(charId);
        if (ch == null || idx < 0 || idx >= ch.frames.size()) return null;
        return ch.frames.get(idx);
    }

    /** Intervalo de frames do episódio escolhido (sem menu: todos). */
    private static int rangeFrom() { return storyEnd > 0 ? storyStart - 1 : 0; }
    private static int rangeTo() {
        StoryCharacter ch = storyMap.get(charId);
        int n = ch == null ? 0 : ch.frames.size();
        return storyEnd > 0 ? Math.min(storyEnd, n) : n;
    }

    /**
     * Resolve fights, boss e rounds em cascata:
     * frame do episódio -> episódio -> saga -> padrão do [charNN] -> -1.
     * Roda no clique do episódio E no fim do loadScript (que faz reset()).
     */
    private static void applySelection() {
        StoryCharacter ch = storyMap.get(charId);
        StoryMenuModels.Episode e = selEp;
        StoryMenuModels.Saga sg = selSaga;

        // fights
        int fights = -1;
        if (e != null && e.iStageMax != -1) fights = e.iStageMax;
        else if (sg != null && sg.iStageMax != -1) fights = sg.iStageMax;
        else if (ch != null) fights = ch.fights;
        iStageMax = fights;

        // frames do episódio (o último que define o valor vence)
        int fBoss = -1, fRounds = -1;
        for (int i = rangeFrom(); i < rangeTo(); i++) {
            StoryFrame f = frameAt(i);
            if (f == null) continue;
            if (f.boss != -1) fBoss = f.boss;
            if (f.rounds != -1) fRounds = f.rounds;
        }

        // boss
        int b = fBoss;
        if (b == -1 && e != null) b = e.boss;
        if (b == -1 && sg != null) b = sg.boss;
        if (b == -1 && ch != null) b = ch.boss;
        boss = b;

        // rounds (só existe em frame ou no padrão do personagem)
        int r = fRounds != -1 ? fRounds : (ch != null ? ch.rounds : -1);
        iStagePoint = r == -1 ? -1 : r / 2 + 1;
    }

    /** dialogs do trecho que começa em startIdx: frame -> episódio -> saga -> personagem -> todos. */
    private static int resolveDialogs(int startIdx) {
        StoryFrame f = frameAt(startIdx);
        if (f != null && f.dialogs != -1) return f.dialogs;
        if (selEp != null && selEp.dialogs != -1) return selEp.dialogs;
        if (selSaga != null && selSaga.dialogs != -1) return selSaga.dialogs;
        StoryCharacter ch = storyMap.get(charId);
        if (ch != null && ch.dialogs != -1) return ch.dialogs;
        return storyEnd > 0 ? storyEnd - storyStart + 1 : Integer.MAX_VALUE;
    }

    /* =========================
       DIÁLOGOS DURANTE A LUTA (gatilhos trigger=)
       ========================= */

    // >= 0 enquanto um diálogo de batalha está na tela (nº de frames a mostrar); -1 = fluxo normal
    private static int battleLimit = -1;
    private static int savedIndex, savedDialog, savedLimit;
    private static boolean savedEpilogue;
    
    private static final Handler triggerHandler =
            new Handler(Looper.getMainLooper());

    private static Runnable triggerRunnable;

    /** Linhas trigger= dos frames do episódio escolhido (a luta). Formato: "<condição> | <frame>[-<frame>]". */
    public static ArrayList<String> collectTriggers() {
        ArrayList<String> out = new ArrayList<String>();
        for (int i = rangeFrom(); i < rangeTo(); i++) {
            StoryFrame f = frameAt(i);
            if (f != null) out.addAll(f.triggers);
        }
        return out;
    }

    /** Mostra os frames [startFrame .. startFrame+count-1] (numeração 1-based do StoryMode.ini) e devolve ao jogo. */
    public static boolean showBattleDialog(int startFrame, int count) {
        StoryCharacter ch = storyMap.get(charId);
        int idx = startFrame - 1;
        if (ch == null || idx < 0 || idx >= ch.frames.size()) return false;
        savedIndex = currentIndex;
        savedDialog = currentDialog;
        savedLimit = currentDialogLimit;
        savedEpilogue = epiloguePending;
        nonBlockingTrigger = !ch.frames.get(idx).triggerp;
        battleLimit = nonBlockingTrigger ? 1 : Math.max(1, Math.min(count, ch.frames.size() - idx));
        pauseGameplay(false, idx);
        showAt(idx - 1);
        return true;
    }

    private static void finishBattleDialog() {
        stopTriggerTimer();
    
        battleLimit = -1;
        nonBlockingTrigger = false;
    
        currentIndex = savedIndex;
        currentDialog = savedDialog;
        currentDialogLimit = savedLimit;
        epiloguePending = savedEpilogue;
    
        hide();
    }

    /** true se ainda há frames do episódio depois da luta (ex.: [22]-[25] do ep05). */
    public static boolean hasEpilogue() {
        return epiloguePending;
    }

    public static int getPlayer(int charId) {
        if (!storyMap.containsKey(charId)) return -1;
        try {
            int i = -1;
            for (int i2 = storyStart -1; i2 < storyEnd; i2++) {
                String str = storyMap.get(charId).frames.get(i2).player;
                if (str != null && !str.isEmpty()) i = Integer.parseInt(str);
            }
            return i;
        } catch (Exception e) {
            return -1;
        }
    }
    
    public static int getCpu(int charId) {
        if (!storyMap.containsKey(charId)) return -1;
        try {
            int i = -1;
            for (int i2 = storyStart -1; i2 < storyEnd; i2++) {
                StoryFrame f = storyMap.get(charId).frames.get(i2);
                if (f.cpu != null && !f.cpu.isEmpty()) i = Integer.parseInt(f.cpu); // 1º: cpu do frame
                else if (f.boss != -1) i = f.boss;                                   // 2º: boss do frame
            }
            if (i == -1) i = boss; // 3º: boss em cascata (episódio -> saga -> personagem)
            // cpuchar/cpusub sem nenhum cpu/boss: usa o char 0 como base
            if (i == -1 && (cpuValue(charId, true) != null || cpuValue(charId, false) != null)) i = 0;
            return i;
        } catch (Exception e) {
            return -1;
        }
    }
    
    /** Último cpuchar= (folder = true) ou cpusub= definido nos frames do episódio; null se nenhum. */
    static String cpuValue(int charId, boolean folder) {
        StoryCharacter ch = storyMap.get(charId);
        if (ch == null) return null;
        String out = null;
        for (int i = rangeFrom(); i < rangeTo(); i++) {
            StoryFrame f = ch.frames.get(i);
            String v = folder ? f.cpuchar : f.cpusub;
            if (v != null && !v.isEmpty()) out = v;
        }
        return out;
    }

    public static int getBack(int charId) {
        if (!storyMap.containsKey(charId)) return -1;
        try {
            int i = -1;
            for (int i2 = storyStart -1; i2 < storyEnd; i2++) {
                String str = storyMap.get(charId).frames.get(i2).back;
                if (str != null && !str.isEmpty()) i = Integer.parseInt(str);
            }
            return i;
        } catch (Exception e) {
            return -1;
        }
    }

    public static void show() {
        pauseGameplay(true, -1);
        showAt(newMenu ? storyStart - 2 : -1);
    }

    /** Chamar quando a luta termina: mostra os frames que sobraram (epílogo), sem reiniciar o episódio. */
    public static void resumeAfterFight() {
        epiloguePending = false;
        pauseGameplay(true, -1);
        showAt(currentIndex - 1);
    }

    private static void pauseGameplay(boolean z, int i) {
        if (z) pauseGame = true;
        else if (i >= 0) {
            StoryCharacter ch = storyMap.get(charId);
            if (ch != null && i < ch.frames.size()) {
                pauseGame = ch.frames.get(i).triggerp;
            }
        }
    }
    
    private static void startTriggerTimer(int seconds) {
        stopTriggerTimer();
    
        triggerRunnable = new Runnable() {
            @Override
            public void run() {
                if (battleLimit >= 0 && nonBlockingTrigger) {
                    finishBattleDialog();
                }
            }
        };
    
        triggerHandler.postDelayed(
                triggerRunnable,
                Math.max(1, seconds) * 1000L
        );
    }
    
    private static void stopTriggerTimer() {
        if (triggerRunnable != null) {
            triggerHandler.removeCallbacks(triggerRunnable);
            triggerRunnable = null;
        }
    }

    private static void showAt(final int startIndex) {
        if (!storyMap.containsKey(charId)) {
            pauseGame = false;
            return;
        }
        ExecutorService executor = Executors.newSingleThreadExecutor();
        final Handler handler = new Handler(Looper.getMainLooper());
        executor.execute(new Runnable() {
            @Override
            public void run() {
                handler.post(new Runnable() {
                    @Override
                    public void run() {
                        currentChar = charId;
                
                        if (storyDialog == null) {
                            createDialogLayout();
                        }
                        
                        applyTouchMode(storyDialog, nonBlockingTrigger);
                
                        storyDialog.show();
                        applyFullscreenDialog(storyDialog);
                
                        isVisible = true;
                        currentIndex = startIndex;
                        currentDialog = -1;
                        currentDialogLimit = -1;
                        next();
                    }
                });
            }
        });
    }

    public static void next() {
        StoryCharacter ch = storyMap.get(currentChar);
        if (ch == null) return;

        currentIndex++;
        currentDialog++;

        // Início de um trecho (1ª chamada após show/resume): resolve o limite em cascata
        if (currentDialog == 0) currentDialogLimit = battleLimit >= 0 ? battleLimit : resolveDialogs(currentIndex);

        // Acabou o trecho: fecha o diálogo (a luta roda) e marca se ainda sobram frames
        if (currentDialogLimit >= 0 && currentDialog >= currentDialogLimit) {
            if (battleLimit >= 0) {
                finishBattleDialog();
                return;
            }
            currentDialog = -1;
            epiloguePending = newMenu && storyEnd > 0 && currentIndex < storyEnd
                    && currentIndex < ch.frames.size();
            hide();
            return;
        }

        if (currentIndex >= ch.frames.size()) {
            if (battleLimit >= 0) {
                finishBattleDialog();
                return;
            }
            currentIndex = 0;
            currentDialog = -1;
            currentDialogLimit = 0;
            epiloguePending = false;
            reset();
            hide();
            return;
        }

        if (battleLimit < 0 && newMenu && storyEnd > 0 && currentIndex >= storyEnd) {
            epiloguePending = false;
            reset();
            hide();
            return;
        }

        showFrame();
    }

    public static void hide() {
        stopTriggerTimer();
        stopAllAnimations();
        stopAudio();
        pauseGame = false;
        if (storyDialog != null && storyDialog.isShowing()) {
            storyDialog.dismiss();
        }
        isVisible = false;
    }

    /* =========================
       INTERNO
       ========================= */

    private static void createDialogLayout() {
        Context context = Utility.activ;
        
        w = context.getResources().getDisplayMetrics().widthPixels / 2;
        h = context.getResources().getDisplayMetrics().heightPixels / 3;
        
        storyDialog = new Dialog(context, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
        Window window = storyDialog.getWindow();
        if (window != null) {
            window.setBackgroundDrawableResource(android.R.color.transparent);
        }
        FrameLayout root = new FrameLayout(context);
        // root.setBackgroundColor(0xFF000000);
        root.setBackgroundColor(0x00000000);
    
        imageView = new ImageView(context);
        imageView.setScaleType(ImageView.ScaleType.FIT_CENTER);
    
        videoView = new VideoView(context);
        videoView.setVisibility(View.GONE);
    
        dialogContainer = new FrameLayout(context);
        
        dialogImage = new ImageView(context);
        dialogImage.setAdjustViewBounds(true);
        dialogImage.setScaleType(ImageView.ScaleType.FIT_XY);
        
        dialogText = new TextView(context);
        dialogText.setTextColor(0xFFFFFFFF);
        dialogText.setTextSize(18);
        dialogText.setPadding(Utility.storyTextPadding(0), Utility.storyTextPadding(1), 
        Utility.storyTextPadding(2), Utility.storyTextPadding(3));
        dialogText.setGravity(Gravity.TOP | Gravity.LEFT);
        
        dialogContainer.addView(
                dialogImage,
                new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        FrameLayout.LayoutParams.WRAP_CONTENT
                )
        );
                
        FrameLayout.LayoutParams textParams =
                new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        FrameLayout.LayoutParams.WRAP_CONTENT
                );
        textParams.gravity = Gravity.TOP | Gravity.LEFT;
        
        dialogContainer.addView(dialogText, textParams);
        
        root.addView(imageView,
                new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        FrameLayout.LayoutParams.MATCH_PARENT
                ));
    
        root.addView(videoView,
                new FrameLayout.LayoutParams(
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        FrameLayout.LayoutParams.MATCH_PARENT,
                        Gravity.CENTER
                ));

        root.addView(
                dialogContainer,
                new FrameLayout.LayoutParams(
                        w,
                        h,
                        Gravity.BOTTOM | Gravity.CENTER_HORIZONTAL
                ));
        
        charFrameImage = new ImageView(context);
        charFrameImage.setAdjustViewBounds(true);
        charFrameImage.setScaleType(ImageView.ScaleType.FIT_CENTER);
        
        FrameLayout.LayoutParams charParams =
                new FrameLayout.LayoutParams(FrameLayout.LayoutParams.WRAP_CONTENT, 
                                                  FrameLayout.LayoutParams.WRAP_CONTENT);
        charParams.gravity = Gravity.TOP | Gravity.CENTER_HORIZONTAL;
        charFrameImage.setLayoutParams(charParams);
        
        root.addView(charFrameImage);
    
        root.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                if (!nonBlockingTrigger) next();
            }
        });
    
        storyDialog.setContentView(root);
        storyDialog.setCancelable(false); // voltar não pode fechar o diálogo sem chamar hide()
    }
    
    private static int dp(int v) {
        return (int) (v * Utility.activ.getResources().getDisplayMetrics().density);
    }

    private static void showFrame() {
        StoryFrame f = storyMap.get(currentChar).frames.get(currentIndex);
        
        dialogText.setText(f.dialog != null ? f.dialog : "");

        if (f.frame != null && f.frame.endsWith(".mp4")) {
            stopAnimation(imageView);
            imageView.setVisibility(View.GONE);
            SoundEffect.getInstance().stopBgm();
            videoView.setVisibility(View.VISIBLE);
            videoView.setVideoPath(Utility.getFile("Config/" + f.frame).getAbsolutePath());
            videoView.start();
        } else {
            videoView.stopPlayback();
            videoView.setVisibility(View.GONE);
            imageView.setVisibility(View.VISIBLE);
            setMedia(imageView, "Config/" + f.frame, false);
        }
        
        Bitmap db = null;
        int dw = 0;
        int dh = 0;
        if (f.dialogImage != null) {
            db = setMedia(dialogImage, "Config/" + f.dialogImage, false);
            FrameLayout.LayoutParams lp = (FrameLayout.LayoutParams) dialogContainer.getLayoutParams();
            dw = (db.getWidth() * w / h);
            dh = (db.getHeight() * w / h);
            lp.width = dw;
            lp.height = dh;
            dialogContainer.setLayoutParams(lp);
        } else {
            stopAnimation(dialogImage);
            dialogImage.setImageDrawable(null);
        }

        if (f.charframe != null && !f.charframe.isEmpty()) {
            String[] parts = f.charframe.split("\\|");
            String imgPath = parts[0].trim();
            String pos = parts.length > 1 ? parts[1].trim() : "left";
            String mirror = parts.length > 3 ? parts[3].trim() : "";
            int d = 0;
            if (parts.length > 2) {
                try {
                    d = Integer.parseInt(parts[2].trim().replaceAll("\\s+", ""));
                } catch (Exception e) {
                }
            }
            Bitmap bm = setMedia(charFrameImage, "Config/" + imgPath, false);
            if (bm != null) {
                charFrameImage.setVisibility(View.VISIBLE);
                if (mirror.equalsIgnoreCase("mirror")) charFrameImage.setScaleX(-1f);
                FrameLayout.LayoutParams lp = (FrameLayout.LayoutParams) charFrameImage.getLayoutParams();
                lp.width = (bm.getWidth() * w / h) - dw;
                lp.height = (bm.getHeight() * w / h) - dh;
            if (pos.equalsIgnoreCase("left")) {
                lp.leftMargin = (lp.width - dw) / 3 + d;
            } else if (pos.equalsIgnoreCase("right")) {
                lp.leftMargin = (dw - lp.width) / 3 + d;
            } else if (pos.equalsIgnoreCase("center")) {
                lp.leftMargin = 0 + d;
            }
            int top = dialogContainer.getTop();
            if (top > 0) lp.topMargin = top - lp.height;
            else lp.topMargin = h * 3 - dh - lp.height;
                charFrameImage.setLayoutParams(lp);
            } else {
                charFrameImage.setVisibility(View.GONE);
            }
        } else {
            stopAnimation(charFrameImage);
            charFrameImage.setVisibility(View.GONE);
        }

        startMusic(f.music, (float)((double)((float)(TCBManajer.ConfigData[2] & 255) / 100.0F) * 0.7D),
            SoundEffect.getInstance().getMP(), f.musicloop);
        startMusic(f.pa, (float)(TCBManajer.ConfigData[3] & 255) / 100.0F, audio, f.paloop);
        
        if (battleLimit >= 0 && nonBlockingTrigger) {
            StoryFrame currentFrame = storyMap.get(currentChar).frames.get(currentIndex);
            startTriggerTimer(currentFrame.duration);
        }
    }
    
    public static void startMusic(String audio, float f, MediaPlayer mp, String loop) {
        if (mp == null || audio == null || audio.isEmpty()) return;
        try {
            if (audio.equals("null".toLowerCase())) {
                resetMP(mp);
                return;
            }
            String filePath = Utility.getFile("Config/" + audio).getAbsolutePath();
            AssetFileDescriptor assetFileDescriptor = new AssetFileDescriptor(ParcelFileDescriptor.dup(new FileInputStream(filePath).getFD()), 0, -1);
            resetMP(mp);
            mp.setDataSource(assetFileDescriptor.getFileDescriptor(), assetFileDescriptor.getStartOffset(), assetFileDescriptor.getLength());
            mp.prepare();
            mp.setVolume(f, f);
            mp.setLooping(loop != null && loop.equals("true"));
            mp.start();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
    
    public static void resetMP(MediaPlayer mp) {
        if (mp != null) {
            if (mp.isPlaying()) mp.stop();
            mp.reset();
        }
        if (mp == null) mp = new MediaPlayer();
    }
    
    public static void stopMusic(MediaPlayer mp) {
        if (mp != null) {
            if (mp.isPlaying()) mp.stop();
            mp.reset();
        }
        if (mp == null) mp = new MediaPlayer();
    }
    
    public static void stopAudio() {
        if (audio != null) {
            if (audio.isPlaying()) audio.stop();
            audio.reset();
        }
        if (audio == null) audio = new MediaPlayer();
    }

    /* =========================
       IMAGENS ANIMADAS (GIF / APNG)
       ========================= */

    private static final Handler animHandler = new Handler(Looper.getMainLooper());
    private static final HashMap<ImageView, FrameAnimator> animators =
            new HashMap<ImageView, FrameAnimator>();

    private static class FrameAnimator implements Runnable {
        final ImageView view;
        final ImageDecoder decoder;
        final int maxPlays; // 0 = infinito
        int index = 1;      // o frame 0 ja foi exibido por setMedia
        int playsDone = 0;
        boolean stopped = false;

        FrameAnimator(ImageView view, ImageDecoder decoder) {
            this.view = view;
            this.decoder = decoder;
            this.maxPlays = decoder.plays;
        }

        void start() {
            animHandler.postDelayed(this, Math.max(decoder.getDelay(0), 20));
        }

        void stop() {
            stopped = true;
            animHandler.removeCallbacks(this);
        }

        @Override
        public void run() {
            if (stopped) return;

            view.setImageBitmap(decoder.getFrame(index));
            int delay = Math.max(decoder.getDelay(index), 20);

            index++;
            if (index >= decoder.getFrameCount()) {
                index = 0;
                playsDone++;
                if (maxPlays > 0 && playsDone >= maxPlays) {
                    // terminou: permanece no ultimo frame
                    stopped = true;
                    if (animators.get(view) == this) animators.remove(view);
                    return;
                }
            }
            animHandler.postDelayed(this, delay);
        }
    }

    private static void stopAnimation(ImageView view) {
        if (view == null) return;
        FrameAnimator a = animators.remove(view);
        if (a != null) a.stop();
    }

    private static void stopAllAnimations() {
        for (FrameAnimator a : animators.values()) a.stop();
        animators.clear();
    }

    private static byte[] readAll(InputStream is) throws IOException {
        try {
            ByteArrayOutputStream bos = new ByteArrayOutputStream();
            byte[] buf = new byte[8192];
            int n;
            while ((n = is.read(buf)) != -1) bos.write(buf, 0, n);
            return bos.toByteArray();
        } finally {
            is.close();
        }
    }

    /**
     * Carrega a imagem e a aplica no ImageView. GIF e APNG animados passam a tocar
     * sozinhos; PNG/JPG comuns continuam estaticos.
     * Retorna o primeiro frame (usado nos calculos de tamanho) ou null se falhar.
     * keepIfMissing = true mantem a imagem anterior caso o arquivo nao exista.
     */
    private static Bitmap setMedia(ImageView view, String name, boolean keepIfMissing) {
        byte[] data = null;
        if (name != null) {
            try {
                data = readAll(Utility.getFileIn(name));
            } catch (Exception e) {
                data = null;
            }
        }

        Bitmap first = null;
        ImageDecoder decoder = null;

        if (data != null && data.length > 0) {
            if (ImageDecoder.isGIF(data, 0, data.length) || ImageDecoder.isAPNG(data, 0, data.length)) {
                try {
                    ImageDecoder d = new ImageDecoder(data, 0, data.length);
                    if (d.getFrameCount() > 0) {
                        first = d.getFrame(0);
                        if (d.isAnimated()) decoder = d;
                    }
                } catch (Throwable t) {
                    t.printStackTrace();
                }
            }
            // estatico, ou falha no decoder animado: BitmapFactory cuida
            if (first == null) first = BitmapFactory.decodeByteArray(data, 0, data.length);
        }

        if (first == null && keepIfMissing) return null;

        stopAnimation(view);
        view.setImageBitmap(first);

        if (decoder != null) {
            FrameAnimator a = new FrameAnimator(view, decoder);
            animators.put(view, a);
            a.start();
        }
        return first;
    }

    private static Bitmap loadBitmap(String name) {
        if (name == null) return null;
        try {
            InputStream is = Utility.getFileIn(name);
            return BitmapFactory.decodeStream(is);
        } catch (Exception e) {
            return null;
        }
    }

    private static void applyFullscreenDialog(Dialog dialog) {
        Window window = dialog.getWindow();
        if (window == null) return;
    
        if (Build.VERSION.SDK_INT >= 28) {
            window.setFlags(
                    WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS,
                    WindowManager.LayoutParams.FLAG_LAYOUT_NO_LIMITS
            );
            WindowManager.LayoutParams lp = window.getAttributes();
            lp.layoutInDisplayCutoutMode =
                    WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
            window.setAttributes(lp);
        }
    
        window.addFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN);
    
        window.getDecorView().setSystemUiVisibility(
                View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                        | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
        );
    }
}