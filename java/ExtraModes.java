package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.app.Dialog;
import android.content.Context;
import android.content.DialogInterface;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.animation.ValueAnimator;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.PorterDuff;
import android.graphics.PorterDuffXfermode;
import android.graphics.RectF;
import android.view.MotionEvent;
import android.graphics.drawable.GradientDrawable;
import android.media.MediaPlayer;
import android.os.Handler;
import android.os.Looper;
import android.view.Gravity;
import android.view.KeyEvent;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.VideoView;

import java.io.BufferedReader;
import java.io.BufferedWriter;
import java.io.File;
import java.io.FileReader;
import java.io.FileWriter;
import java.util.ArrayList;
import java.util.Calendar;
import java.util.Collections;
import java.util.HashMap;
import java.util.Locale;
import java.util.Random;

/**
 * Modos extras do Tap Battle (todos usam o fluxo de lutas em sequência do Arcade/Story):
 *  - Tournament  (chave estilo Budokai Tenkaichi, oponentes aleatórios, nunca o personagem do jogador)
 *  - Mission 100 (100 lutas seguidas, dificuldade crescente, recorde salvo)
 *  - Events      (Config/Events.ini: séries de lutas com período, recompensa em Zeni)
 *  - Game Introduction (Config/Intro.ini: slides/vídeos antes do título)
 *
 * Configuração: Config/Modes.ini (criado automaticamente se não existir).
 */
public class ExtraModes {

    public static final int NONE = 0, TOURNAMENT = 1, MISSION100 = 2, EVENT = 3;

    /** true enquanto algum diálogo deste modo está aberto (a thread do jogo espera, igual ao StoryMode). */
    public static volatile boolean pauseGame = false;
    public static volatile boolean cancelled = false;

    public static int mode = NONE;
    public static int fights = 0;
    public static int forcedPlayer = -1;
    public static boolean started = false;

    static int[] opponents = new int[0];
    static int[] backs = null;
    static int playerChar = -1;
    static int difficulty = 0;
    static boolean cleared = false;
    static Event currentEvent = null;

    // torneio
    static int tRounds, tSize, playerSlot;
    static int[] slots;
    static int[][] aiWin;

    // config
    static boolean cfgLoaded = false;
    static boolean cfgUse = true;
    static int[] cfgTournamentSize = {4, 8, 16};
    static int cfgMissionFights = 100;
    static boolean cfgIntroShown = false;

    static final Random rnd = new Random();
    static Dialog dialog;
    static MediaPlayer introPlayer;

    // =====================================================================
    // CONFIG
    // =====================================================================

    static String tr(String pt, String en) {
        return Locale.getDefault().getLanguage().equals("pt") ? pt : en;
    }

    static ArrayList<String> readLines(String path) {
        ArrayList<String> out = new ArrayList<String>();
        try {
            File f = Utility.getFile(path);
            if (!f.exists()) return out;
            BufferedReader br = new BufferedReader(new FileReader(f));
            try {
                String l;
                while ((l = br.readLine()) != null) out.add(l);
            } finally {
                br.close();
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        return out;
    }

    static void writeText(String path, String text) {
        try {
            File f = Utility.getFile(path);
            if (f.getParentFile() != null) f.getParentFile().mkdirs();
            BufferedWriter bw = new BufferedWriter(new FileWriter(f, false));
            try {
                bw.write(text);
            } finally {
                bw.close();
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    static int toInt(String v, int def) {
        try {
            return Integer.parseInt(v.trim().replaceAll("\\s+", ""));
        } catch (Exception e) {
            return def;
        }
    }

    static boolean isComment(String l) {
        return l.length() == 0 || l.startsWith(";") || l.startsWith("//") || l.startsWith("#");
    }

    static void loadConfig() {
        if (cfgLoaded) return;
        cfgLoaded = true;
        File f = Utility.getFile("Config/Modes.ini");
        if (!f.exists()) {
            writeText("Config/Modes.ini",
                    "// Modos extras (Tournament / Mission 100 / Events)\n"
                            + "UseModes=true\n"
                            + "// Quantidade de lutadores na chave do torneio por dificuldade (potência de 2: 2,4,8,16,32)\n"
                            + "TournamentEasy=4\n"
                            + "TournamentNormal=8\n"
                            + "TournamentHard=16\n"
                            + "// Número de lutas do Mission 100\n"
                            + "Mission100Fights=100\n");
        }
        for (String raw : readLines("Config/Modes.ini")) {
            String l = raw.trim();
            if (isComment(l) || l.indexOf('=') < 0) continue;
            String k = l.substring(0, l.indexOf('=')).trim();
            String v = l.substring(l.indexOf('=') + 1).trim();
            if (k.equalsIgnoreCase("UseModes")) cfgUse = v.equalsIgnoreCase("true");
            else if (k.equalsIgnoreCase("TournamentEasy")) cfgTournamentSize[0] = toInt(v, 4);
            else if (k.equalsIgnoreCase("TournamentNormal")) cfgTournamentSize[1] = toInt(v, 8);
            else if (k.equalsIgnoreCase("TournamentHard")) cfgTournamentSize[2] = toInt(v, 16);
            else if (k.equalsIgnoreCase("Mission100Fights")) cfgMissionFights = Math.max(1, Math.min(999, toInt(v, 100)));
        }
    }

    public static boolean enabled() {
        loadConfig();
        return cfgUse;
    }

    public static void reset() {
        mode = NONE;
        fights = 0;
        opponents = new int[0];
        backs = null;
        forcedPlayer = -1;
        started = false;
        cleared = false;
        currentEvent = null;
        playerChar = -1;
        slots = null;
        aiWin = null;
    }

    // =====================================================================
    // UI HELPERS
    // =====================================================================

    static void ui(Runnable r) {
        new Handler(Looper.getMainLooper()).post(r);
    }

    static int dp(Context c, float v) {
        return (int) (v * c.getResources().getDisplayMetrics().density + 0.5f);
    }

    static void closeDialog() {
        try {
            if (dialog != null && dialog.isShowing()) dialog.dismiss();
        } catch (Exception ignored) {
        }
        dialog = null;
    }

    /** Fecha o diálogo e libera a thread do jogo. */
    static void done() {
        closeDialog();
        pauseGame = false;
    }

    static void cancel() {
        cancelled = true;
        done();
    }

    static Dialog newDialog(Context ctx) {
        Dialog d = new Dialog(ctx, android.R.style.Theme_Black_NoTitleBar_Fullscreen);
        d.setCancelable(false);
        d.setOnKeyListener(new DialogInterface.OnKeyListener() {
            @Override
            public boolean onKey(DialogInterface di, int keyCode, KeyEvent ev) {
                if (keyCode != KeyEvent.KEYCODE_BACK) return false;
                if (ev.getAction() == KeyEvent.ACTION_UP) onBack();
                return true;
            }
        });
        return d;
    }

    static Runnable backAction = null;

    static void onBack() {
        if (backAction != null) backAction.run();
        else cancel();
    }

    /** Decodifica uma imagem da pasta de dados (null se não existir / falhar). */
    static Bitmap loadBitmap(String path) {
        try {
            File f = Utility.getFile(path);
            if (!f.exists()) return null;
            android.util.DisplayMetrics dm = Utility.activ.getResources().getDisplayMetrics();
            BitmapFactory.Options o = new BitmapFactory.Options();
            o.inJustDecodeBounds = true;
            BitmapFactory.decodeFile(f.getAbsolutePath(), o);
            int sample = 1;
            while (o.outWidth / (sample * 2) >= dm.widthPixels && o.outHeight / (sample * 2) >= dm.heightPixels) sample *= 2;
            o = new BitmapFactory.Options();
            o.inSampleSize = sample;
            return BitmapFactory.decodeFile(f.getAbsolutePath(), o);
        } catch (Throwable t) {
            return null;
        }
    }

    /** Fundo padrão: degradê azul. Se bgPath existir, usa a imagem (fallback = degradê). */
    static FrameLayout newRoot(Context ctx, String bgPath) {
        FrameLayout root = new FrameLayout(ctx);
        GradientDrawable bg = new GradientDrawable(GradientDrawable.Orientation.TOP_BOTTOM,
                new int[]{0xFF06182B, 0xFF020812});
        root.setBackground(bg);
        Bitmap b = bgPath == null ? null : loadBitmap(bgPath);
        if (b != null) {
            ImageView iv = new ImageView(ctx);
            iv.setScaleType(ImageView.ScaleType.CENTER_CROP);
            iv.setImageBitmap(b);
            root.addView(iv, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                    ViewGroup.LayoutParams.MATCH_PARENT));
        }
        return root;
    }

    static FrameLayout newRoot(Context ctx) {
        return newRoot(ctx, null);
    }

    static TextView label(Context ctx, String t, float sp, int color, boolean bold) {
        TextView tv = new TextView(ctx);
        tv.setText(t);
        tv.setTextSize(sp);
        tv.setTextColor(color);
        tv.setGravity(Gravity.CENTER);
        if (bold) tv.setTypeface(android.graphics.Typeface.DEFAULT_BOLD);
        return tv;
    }

    static TextView button(Context ctx, String t, final Runnable action) {
        TextView b = label(ctx, t, 17, Color.WHITE, true);
        GradientDrawable g = new GradientDrawable();
        g.setColor(0xFF0B2A4A);
        g.setStroke(dp(ctx, 2), 0xFF39C6FF);
        g.setCornerRadius(dp(ctx, 10));
        b.setBackground(g);
        b.setPadding(dp(ctx, 16), dp(ctx, 10), dp(ctx, 16), dp(ctx, 10));
        b.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                action.run();
            }
        });
        return b;
    }

    static LinearLayout.LayoutParams lp(Context ctx, int wDp, int topDp) {
        LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(
                wDp <= 0 ? ViewGroup.LayoutParams.MATCH_PARENT : dp(ctx, wDp),
                ViewGroup.LayoutParams.WRAP_CONTENT);
        p.topMargin = dp(ctx, topDp);
        p.gravity = Gravity.CENTER_HORIZONTAL;
        return p;
    }

    /** Mostra (ou troca) o conteúdo do diálogo atual. */
    static void setContent(Context ctx, View content) {
        if (dialog == null) {
            dialog = newDialog(ctx);
            dialog.show();
        }
        dialog.setContentView(content);
    }

    /** Imagem mostrada abaixo do título do próximo menuLayout. */
    static Bitmap menuPicture;

    static View menuLayout(Context ctx, String title, ArrayList<TextView> buttons) {
        FrameLayout root = newRoot(ctx, "Config/Modes/bg.png");
        ScrollView sv = new ScrollView(ctx);
        LinearLayout col = new LinearLayout(ctx);
        col.setOrientation(LinearLayout.VERTICAL);
        col.setGravity(Gravity.CENTER_HORIZONTAL);
        col.setPadding(dp(ctx, 24), dp(ctx, 20), dp(ctx, 24), dp(ctx, 20));
        col.addView(label(ctx, title, 24, 0xFFFFD34D, true), lp(ctx, 0, 0));
        if (menuPicture != null) {
            ImageView iv = new ImageView(ctx);
            iv.setScaleType(ImageView.ScaleType.FIT_CENTER);
            iv.setImageBitmap(menuPicture);
            LinearLayout.LayoutParams ip = lp(ctx, 84, 6);
            ip.height = dp(ctx, 84);
            col.addView(iv, ip);
            menuPicture = null;
        }
        if (buttons.size() <= 5) {
            for (TextView b : buttons) col.addView(b, lp(ctx, 320, 12));
        } else {                          // muitas opcoes (camera, VR, arena): duas colunas para caber sem rolar
            LinearLayout row = null;
            for (int i = 0; i < buttons.size(); i++) {
                if (i % 2 == 0) {
                    row = new LinearLayout(ctx);
                    row.setOrientation(LinearLayout.HORIZONTAL);
                    row.setGravity(Gravity.CENTER_HORIZONTAL);
                    col.addView(row, new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                            ViewGroup.LayoutParams.WRAP_CONTENT));
                }
                LinearLayout.LayoutParams bp = lp(ctx, 205, 10);
                bp.leftMargin = bp.rightMargin = dp(ctx, 5);
                row.addView(buttons.get(i), bp);
            }
        }
        sv.addView(col, new ScrollView.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.WRAP_CONTENT));
        FrameLayout.LayoutParams fp = new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.MATCH_PARENT);
        root.addView(sv, fp);
        return root;
    }

    // =====================================================================
    // MENU DE MODOS  (chamado em loadMenu case 0)
    // =====================================================================

    public static void showModeMenu() {
        loadConfig();
        pauseGame = true;
        cancelled = false;
        reset();
        ui(new Runnable() {
            @Override
            public void run() {
                try {
                    closeDialog();
                    buildModeMenu();
                } catch (Exception e) {
                    e.printStackTrace();
                    done();
                }
            }
        });
    }

    /** Texto do botao que troca o cenario da luta pela camera do aparelho. */
    static String cameraText() {
        int m = Stereo.cameraMode();
        if (m == 1) return tr("Câmera no cenário: traseira", "Camera stage: rear");
        if (m == 2) return tr("Câmera no cenário: frontal", "Camera stage: front");
        return tr("Câmera no cenário: desligada", "Camera stage: off");
    }

    static String anchorText() {
        int m = Stereo.anchorMode();
        if (m == 1) return tr("Arena no mundo: distante", "World arena: far");
        if (m == 2) return tr("Arena no mundo: média", "World arena: medium");
        if (m == 3) return tr("Arena no mundo: grande", "World arena: large");
        return tr("Arena no mundo: desligada", "World arena: off");
    }

    static String vrText() {
        int m = Stereo.vrMode();
        if (m == 1) return tr("VR: óculos de celular", "VR: phone headset");
        if (m == 2) return tr("VR: TV 3D (lado a lado)", "VR: 3D TV (side by side)");
        if (m == 3) return "VR: OpenXR";
        return tr("VR: desligado", "VR: off");
    }

    static void buildModeMenu() {
        final Context ctx = Utility.activ;
        backAction = null;
        ArrayList<TextView> b = new ArrayList<TextView>();
        b.add(button(ctx, tr("Arcade / História", "Arcade / Story"), new Runnable() {
            public void run() {
                mode = NONE;
                done();
            }
        }));
        b.add(button(ctx, "Tournament", new Runnable() {
            public void run() {
                mode = TOURNAMENT;
                done();
            }
        }));
        b.add(button(ctx, "Mission 100", new Runnable() {
            public void run() {
                mode = MISSION100;
                done();
            }
        }));
        if (loadEvents().size() > 0) {
            b.add(button(ctx, "Events", new Runnable() {
                public void run() {
                    buildEventMenu();
                }
            }));
        }
        addCameraButtons(ctx, b);
        b.add(button(ctx, tr("Voltar", "Back"), new Runnable() {
            public void run() {
                cancel();
            }
        }));
        setContent(ctx, menuLayout(ctx, tr("Modos de Jogo", "Game Modes"), b));
    }

    // =====================================================================
    // EVENTS
    // =====================================================================

    static class Event {
        String id, name = "", desc = "";
        int[] cpu = new int[0];
        int[] back = null;
        int player = -1;
        int cpuLevel = -1;
        int rewardZeni = 0;
        boolean repeat = true;
        long start = 0, end = Long.MAX_VALUE;
    }

    /** Data vazia = sem limite; data inválida = nunca disponível. */
    static long parseDate(String v, boolean endOfDay) {
        if (v.trim().length() == 0) return endOfDay ? Long.MAX_VALUE : 0;
        try {
            String[] p = v.trim().split("-");
            Calendar c = Calendar.getInstance();
            c.set(Integer.parseInt(p[0]), Integer.parseInt(p[1]) - 1, Integer.parseInt(p[2]),
                    endOfDay ? 23 : 0, endOfDay ? 59 : 0, endOfDay ? 59 : 0);
            return c.getTimeInMillis();
        } catch (Exception e) {
            return endOfDay ? 0 : Long.MAX_VALUE;
        }
    }

    static boolean charExists(int c) {
        return c < touhouflowerstap.totalchars && Utility.GetGlobalWork().getTCBM().CheckCharctorFiles(Utility.GetGlobalWork(), c);
    }

    /** Dentro do período e com todos os personagens e cenários presentes nos dados do jogo. */
    static boolean eventAvailable(Event e) {
        long now = System.currentTimeMillis();
        if (now < e.start || now > e.end || e.cpu.length == 0) return false;
        for (int c : e.cpu) if (c != -2 && !charExists(c)) return false;
        if (e.player >= 0 && !charExists(e.player)) return false;
        if (e.back != null) {
            for (int k : e.back) if (k >= 0 && !Utility.checkFile(Utility.activ, "back" + Utility.InttoString(2, k) + ".pac")) return false;
        }
        return true;
    }

    static int[] parseList(String v, int[] avail) {
        String[] p = v.split(",");
        int[] r = new int[p.length];
        for (int i = 0; i < p.length; i++) {
            String s = p[i].trim();
            if (s.equalsIgnoreCase("r") || s.equalsIgnoreCase("random")) r[i] = -2;
            else r[i] = toInt(s, -1);
        }
        return r;
    }

    static ArrayList<Event> loadEvents() {
        ArrayList<Event> list = new ArrayList<Event>();
        Event cur = null;
        for (String raw : readLines("Config/Events.ini")) {
            String l = raw.trim();
            if (isComment(l)) continue;
            if (l.startsWith("[") && l.endsWith("]")) {
                if (cur != null) list.add(cur);
                cur = new Event();
                cur.id = l.substring(1, l.length() - 1).trim();
                cur.name = cur.id;
                continue;
            }
            if (cur == null || l.indexOf('=') < 0) continue;
            String k = l.substring(0, l.indexOf('=')).trim().toLowerCase(Locale.ROOT);
            String v = l.substring(l.indexOf('=') + 1).trim();
            if (k.equals("name")) cur.name = v;
            else if (k.equals("description")) cur.desc = v;
            else if (k.equals("cpu")) cur.cpu = parseList(v, null);
            else if (k.equals("back")) cur.back = parseList(v, null);
            else if (k.equals("player")) cur.player = toInt(v, -1);
            else if (k.equals("cpulevel")) cur.cpuLevel = toInt(v, -1);
            else if (k.equals("rewardzeni")) cur.rewardZeni = toInt(v, 0);
            else if (k.equals("repeat")) cur.repeat = !v.equalsIgnoreCase("false");
            else if (k.equals("start")) cur.start = parseDate(v, false);
            else if (k.equals("end")) cur.end = parseDate(v, true);
        }
        if (cur != null) list.add(cur);
        return list;
    }

    static boolean eventDone(String id) {
        for (String l : readLines("Config/Events.sav")) if (l.trim().equals("done:" + id)) return true;
        return false;
    }

    static void markEventDone(String id) {
        if (eventDone(id)) return;
        StringBuilder sb = new StringBuilder();
        for (String l : readLines("Config/Events.sav")) sb.append(l).append('\n');
        sb.append("done:").append(id).append('\n');
        writeText("Config/Events.sav", sb.toString());
    }

    static void buildEventMenu() {
        final Context ctx = Utility.activ;
        ArrayList<TextView> b = new ArrayList<TextView>();
        for (final Event e : loadEvents()) {
            boolean active = eventAvailable(e);
            boolean done = eventDone(e.id);
            String t = (done ? "\u2714 " : "") + e.name;
            if (!active) t += tr("  (indisponível)", "  (unavailable)");
            else if (done && !e.repeat) t += tr("  (concluído)", "  (completed)");
            TextView btn = button(ctx, t, new Runnable() {
                public void run() {
                    if (!eventAvailable(e)) return;
                    if (eventDone(e.id) && !e.repeat) return;
                    currentEvent = e;
                    mode = EVENT;
                    forcedPlayer = e.player < touhouflowerstap.totalchars ? e.player : -1;
                    done();
                }
            });
            if (!active || (done && !e.repeat)) btn.setAlpha(0.45f);
            b.add(btn);
        }
        b.add(button(ctx, tr("Voltar", "Back"), new Runnable() {
            public void run() {
                backAction = null;
                buildModeMenu();
            }
        }));
        backAction = new Runnable() {
            public void run() {
                backAction = null;
                buildModeMenu();
            }
        };
        setContent(ctx, menuLayout(ctx, "Events", b));
    }

    // =====================================================================
    // CONSTRUÇÃO DAS LUTAS
    // =====================================================================

    /** Chamado uma vez, na primeira luta do modo (personagem do jogador já escolhido). */
    public static void begin(int player, int diff, int[] avail) {
        started = true;
        cleared = false;
        playerChar = player;
        difficulty = Math.max(0, Math.min(2, diff));
        if (avail == null || avail.length == 0) avail = new int[]{player};
        if (mode == TOURNAMENT) buildTournament(avail);
        else if (mode == MISSION100) buildMission(avail);
        else if (mode == EVENT) buildEvent(avail);
    }

    static void buildTournament(int[] avail) {
        int size = cfgTournamentSize[difficulty];
        int rounds = 1;
        while ((1 << rounds) < size && rounds < 5) rounds++;
        tRounds = rounds;
        tSize = 1 << rounds;

        ArrayList<Integer> pool = new ArrayList<Integer>();
        for (int c : avail) if (c != playerChar) pool.add(c);
        if (pool.isEmpty()) pool.add(playerChar);
        Collections.shuffle(pool, rnd);

        slots = new int[tSize];
        playerSlot = rnd.nextInt(tSize);
        int pi = 0;
        for (int i = 0; i < tSize; i++) {
            if (i == playerSlot) slots[i] = playerChar;
            else slots[i] = pool.get((pi++) % pool.size());
        }
        aiWin = new int[rounds + 1][];
        aiWin[0] = slots.clone();
        for (int L = 1; L <= rounds; L++) {
            int n = tSize >> L;
            aiWin[L] = new int[n];
            for (int b = 0; b < n; b++) {
                int a = aiWin[L - 1][2 * b], c = aiWin[L - 1][2 * b + 1];
                boolean hasPlayer = (playerSlot >> L) == b;
                aiWin[L][b] = hasPlayer ? playerChar : (rnd.nextBoolean() ? a : c);
            }
        }
        fights = rounds;
        opponents = new int[rounds];
        for (int r = 0; r < rounds; r++) opponents[r] = aiWin[r][(playerSlot >> r) ^ 1];
    }

    static void buildMission(int[] avail) {
        fights = cfgMissionFights;
        opponents = new int[fights];
        int prev = -1;
        for (int i = 0; i < fights; i++) {
            int c = avail[rnd.nextInt(avail.length)];
            if (avail.length > 1) {
                int guard = 0;
                while (c == prev && guard++ < 20) c = avail[rnd.nextInt(avail.length)];
            }
            opponents[i] = c;
            prev = c;
        }
    }

    static void buildEvent(int[] avail) {
        Event e = currentEvent;
        if (e == null) {
            mode = NONE;
            return;
        }
        fights = e.cpu.length;
        opponents = new int[fights];
        for (int i = 0; i < fights; i++) {
            int c = e.cpu[i];
            opponents[i] = c < 0 || c >= touhouflowerstap.totalchars ? avail[rnd.nextInt(avail.length)] : c;
        }
        backs = e.back;
    }

    public static int getCpu(int stage) {
        if (opponents.length == 0) return -1;
        return opponents[Math.max(0, Math.min(stage, opponents.length - 1))];
    }

    public static int getBack(int stage) {
        if (backs == null || backs.length == 0) return -1;
        int b = backs[stage % backs.length];
        return b < 0 ? -1 : b;
    }

    public static int cpuLevel(int stage, int base) {
        if (mode == EVENT) return currentEvent != null && currentEvent.cpuLevel >= 0 ? currentEvent.cpuLevel : base;
        int[] lo = {1, 2, 4}, hi = {3, 5, 7};
        int span = Math.max(1, fights - 1);
        return lo[difficulty] + (hi[difficulty] - lo[difficulty]) * Math.min(stage, span) / span;
    }

    public static int cardLevel(int stage, int base) {
        return mode == MISSION100 ? base + stage / 10 : base;
    }

    // =====================================================================
    // RECORDES / FIM DE MODO
    // =====================================================================

    static int missionBest() {
        for (String l : readLines("Config/Mission100.sav")) {
            if (l.startsWith("Best:")) return toInt(l.substring(5), 0);
        }
        return 0;
    }

    public static void onFightStart(int stage) {
        if (mode == MISSION100 && stage + 1 > missionBest()) {
            writeText("Config/Mission100.sav", "Best:" + (stage + 1) + "\n");
        }
    }

    /** Chamado quando a última luta é vencida. */
    public static void onModeCleared() {
        if (mode == NONE || cleared) return;
        cleared = true;
        if (mode == MISSION100) {
            writeText("Config/Mission100.sav", "Best:" + fights + "\nCleared:true\n");
        } else if (mode == EVENT && currentEvent != null) {
            boolean first = !eventDone(currentEvent.id);
            markEventDone(currentEvent.id);
            if (first && currentEvent.rewardZeni > 0 && Utility.useZeni()) {
                Utility.loadZeni();
                TCBManajer.Zeni += currentEvent.rewardZeni;
                Utility.saveZeni(TCBManajer.Zeni);
                Utility.showToast("+" + currentEvent.rewardZeni + " Zeni");
            }
        }
    }

    // =====================================================================
    // CARTÃO PRÉ-LUTA (chave do torneio / progresso)
    // =====================================================================

    public static void showFightCard(final int stage) {
        pauseGame = true;
        cancelled = false;
        ui(new Runnable() {
            @Override
            public void run() {
                try {
                    closeDialog();
                    buildFightCard(stage);
                } catch (Exception e) {
                    e.printStackTrace();
                    done();
                }
            }
        });
    }

    static void buildFightCard(int stage) {
        final Context ctx = Utility.activ;
        backAction = null;
        FrameLayout root = newRoot(ctx, mode == TOURNAMENT ? "Config/Tournament/bg.png"
                : mode == MISSION100 ? "Config/Mission100/bg.png" : "Config/Events/bg.png");
        LinearLayout col = new LinearLayout(ctx);
        col.setOrientation(LinearLayout.VERTICAL);
        col.setGravity(Gravity.CENTER_HORIZONTAL);
        col.setPadding(dp(ctx, 12), dp(ctx, 8), dp(ctx, 12), dp(ctx, 8));

        String title;
        if (mode == TOURNAMENT) {
            title = "Tournament - " + (stage == fights - 1 ? tr("Final", "Final")
                    : tr("Rodada ", "Round ") + (stage + 1) + "/" + fights);
        } else if (mode == MISSION100) {
            title = "Mission 100 - " + tr("Luta ", "Fight ") + (stage + 1) + "/" + fights;
        } else {
            title = (currentEvent != null ? currentEvent.name : "Event") + " - "
                    + tr("Luta ", "Fight ") + (stage + 1) + "/" + fights;
        }
        col.addView(label(ctx, title, 20, 0xFFFFD34D, true), lp(ctx, 0, 0));

        if (mode == TOURNAMENT) {
            TournamentBracketView v = new TournamentBracketView(ctx, tRounds, slots, aiWin, playerSlot, stage);
            LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 0, 1f);
            p.topMargin = dp(ctx, 6);
            col.addView(v, p);
        } else {
            String info;
            if (mode == MISSION100) {
                info = tr("Recorde: luta ", "Best: fight ") + missionBest() + "\n"
                        + tr("Sobreviva a ", "Survive ") + fights + tr(" lutas seguidas.", " fights in a row.");
            } else {
                info = currentEvent != null ? currentEvent.desc : "";
                if (currentEvent != null && currentEvent.rewardZeni > 0)
                    info += "\n" + tr("Recompensa: ", "Reward: ") + currentEvent.rewardZeni + " Zeni";
            }
            LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, 0, 1f);
            TextView tv = label(ctx, info, 18, Color.WHITE, false);
            col.addView(tv, p);
        }

        LinearLayout row = new LinearLayout(ctx);
        row.setOrientation(LinearLayout.HORIZONTAL);
        row.setGravity(Gravity.CENTER);
        TextView fight = button(ctx, tr("Lutar!", "Fight!"), new Runnable() {
            public void run() {
                done();
            }
        });
        TextView quit = button(ctx, tr("Sair", "Quit"), new Runnable() {
            public void run() {
                cancel();
            }
        });
        LinearLayout.LayoutParams bp = new LinearLayout.LayoutParams(dp(ctx, 150), ViewGroup.LayoutParams.WRAP_CONTENT);
        bp.leftMargin = dp(ctx, 8);
        bp.rightMargin = dp(ctx, 8);
        row.addView(quit, bp);
        row.addView(fight, bp);
        col.addView(row, lp(ctx, 0, 6));

        root.addView(col, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT, ViewGroup.LayoutParams.MATCH_PARENT));
        setContent(ctx, root);
    }

    // =====================================================================
    // GAME INTRODUCTION  (Config/Intro.ini) - tour guiado com personagem
    // =====================================================================
    //  UseIntro=true
    //  Once=true                       (só na primeira vez; false = toda vez que o jogo abre)
    //  Music=Config/Intro/bgm.ogg
    //  Character=Config/Intro/guia.png (personagem padrão ao lado do texto)
    //  Name=Nome do guia
    //  Side=left|right                 (lado do personagem)
    //  [slide]
    //  image=Config/Intro/menu.png     (fundo, ex.: print do menu)   | video=Config/Intro/01.mp4 (tela cheia)
    //  text=Toque em Arcade para jogar!
    //  target=x,y,w,h                  (área destacada, em % da tela; o jogador precisa TOCAR nela)
    //  action=tap|next                 (tap = só avança tocando no alvo; next = toque em qualquer lugar)
    //  character= / side= / name=      (sobrescrevem o padrão neste slide)
    //  time=3000                       (ms; avança sozinho; 0 = espera toque)

    static class Slide {
        String image = "", video = "", text = "", character = "", name = "", side = "";
        int time = 0;
        float[] target = null;
        boolean tap = false;
    }

    static ArrayList<Slide> slides = new ArrayList<Slide>();
    static int slideIdx = 0;
    static Runnable slideTimer = null;
    static Handler uiHandler;
    static String introCharacter = "", introName = "", introSide = "left";

    public static boolean showIntro() {
        if (cfgIntroShown) return false;
        cfgIntroShown = true;
        boolean use = false, once = true;
        String music = "";
        slides = new ArrayList<Slide>();
        Slide cur = null;
        for (String raw : readLines("Config/Intro.ini")) {
            String l = raw.trim();
            if (isComment(l)) continue;
            if (l.equalsIgnoreCase("[slide]")) {
                cur = new Slide();
                slides.add(cur);
                continue;
            }
            if (l.indexOf('=') < 0) continue;
            String k = l.substring(0, l.indexOf('=')).trim().toLowerCase(Locale.ROOT);
            String v = l.substring(l.indexOf('=') + 1).trim();
            if (cur == null) {
                if (k.equals("useintro")) use = v.equalsIgnoreCase("true");
                else if (k.equals("once")) once = !v.equalsIgnoreCase("false");
                else if (k.equals("music")) music = v;
                else if (k.equals("character")) introCharacter = v;
                else if (k.equals("name")) introName = v;
                else if (k.equals("side")) introSide = v.toLowerCase(Locale.ROOT);
            } else {
                if (k.equals("image")) cur.image = v;
                else if (k.equals("video")) cur.video = v;
                else if (k.equals("text")) cur.text = v.replace("\\n", "\n");
                else if (k.equals("time")) cur.time = toInt(v, 0);
                else if (k.equals("character")) cur.character = v;
                else if (k.equals("name")) cur.name = v;
                else if (k.equals("side")) cur.side = v.toLowerCase(Locale.ROOT);
                else if (k.equals("target")) {
                    String[] p = v.split(",");
                    if (p.length == 4) {
                        try {
                            cur.target = new float[]{Float.parseFloat(p[0].trim()), Float.parseFloat(p[1].trim()),
                                    Float.parseFloat(p[2].trim()), Float.parseFloat(p[3].trim())};
                            cur.tap = true;
                        } catch (Exception ignored) {
                        }
                    }
                } else if (k.equals("action")) cur.tap = v.equalsIgnoreCase("tap");
            }
        }
        if (!use || slides.isEmpty()) return false;
        if (once && Utility.getFile("Config/Intro.sav").exists()) return false;
        if (once) writeText("Config/Intro.sav", "seen\n");

        pauseGame = true;
        slideIdx = 0;
        final String bgm = music;
        ui(new Runnable() {
            @Override
            public void run() {
                try {
                    closeDialog();
                    startIntroMusic(bgm);
                    showSlide();
                } catch (Exception e) {
                    e.printStackTrace();
                    endIntro();
                }
            }
        });
        return true;
    }

    static void startIntroMusic(String path) {
        try {
            if (path == null || path.length() == 0) return;
            File f = Utility.getFile(path);
            if (!f.exists()) return;
            introPlayer = new MediaPlayer();
            introPlayer.setDataSource(f.getAbsolutePath());
            introPlayer.setLooping(true);
            introPlayer.prepare();
            introPlayer.start();
        } catch (Exception e) {
            e.printStackTrace();
            introPlayer = null;
        }
    }

    static void endIntro() {
        try {
            if (uiHandler != null && slideTimer != null) uiHandler.removeCallbacks(slideTimer);
            if (introPlayer != null) {
                introPlayer.stop();
                introPlayer.release();
            }
        } catch (Exception ignored) {
        }
        introPlayer = null;
        slideTimer = null;
        backAction = null;
        done();
    }

    static void nextSlide() {
        if (uiHandler != null && slideTimer != null) uiHandler.removeCallbacks(slideTimer);
        slideTimer = null;
        slideIdx++;
        if (slideIdx >= slides.size()) endIntro();
        else showSlide();
    }

    /** Escurece a tela deixando um "buraco" pulsante sobre a área que o jogador deve tocar. */
    static class SpotlightView extends View {
        interface Listener {
            void onHit();
            void onMiss();
        }

        final RectF hole;          // null = sem destaque
        final boolean needHit;     // true = só avança tocando dentro do buraco
        final Listener listener;
        final Paint dim = new Paint(), clear = new Paint(Paint.ANTI_ALIAS_FLAG), border = new Paint(Paint.ANTI_ALIAS_FLAG);
        ValueAnimator pulse;
        float phase = 0f;

        SpotlightView(Context c, RectF hole, boolean needHit, Listener l) {
            super(c);
            this.hole = hole;
            this.needHit = needHit;
            this.listener = l;
            setLayerType(LAYER_TYPE_HARDWARE, null);
            dim.setColor(0xB3000000);
            clear.setXfermode(new PorterDuffXfermode(PorterDuff.Mode.CLEAR));
            border.setStyle(Paint.Style.STROKE);
            border.setColor(0xFFFFD34D);
            if (hole != null) {
                pulse = ValueAnimator.ofFloat(0f, 1f);
                pulse.setDuration(700);
                pulse.setRepeatCount(ValueAnimator.INFINITE);
                pulse.setRepeatMode(ValueAnimator.REVERSE);
                pulse.addUpdateListener(new ValueAnimator.AnimatorUpdateListener() {
                    @Override
                    public void onAnimationUpdate(ValueAnimator a) {
                        phase = (Float) a.getAnimatedValue();
                        invalidate();
                    }
                });
                pulse.start();
            }
        }

        @Override
        protected void onDetachedFromWindow() {
            super.onDetachedFromWindow();
            if (pulse != null) pulse.cancel();
        }

        @Override
        protected void onDraw(Canvas cv) {
            if (hole == null) return;
            int w = getWidth(), h = getHeight();
            cv.saveLayer(0, 0, w, h, null);
            cv.drawRect(0, 0, w, h, dim);
            float grow = phase * 6f;
            RectF r = new RectF(hole.left - grow, hole.top - grow, hole.right + grow, hole.bottom + grow);
            cv.drawRoundRect(r, 14, 14, clear);
            cv.restore();
            border.setStrokeWidth(3f + phase * 3f);
            border.setAlpha((int) (255 - phase * 90));
            cv.drawRoundRect(r, 14, 14, border);
        }

        @Override
        public boolean onTouchEvent(MotionEvent e) {
            if (e.getAction() == MotionEvent.ACTION_DOWN) return true;
            if (e.getAction() != MotionEvent.ACTION_UP) return true;
            if (!needHit || hole == null || hole.contains(e.getX(), e.getY())) listener.onHit();
            else listener.onMiss();
            return true;
        }
    }

    static void showSlide() {
        Context ctx = Utility.activ;
        if (uiHandler == null) uiHandler = new Handler(Looper.getMainLooper());
        final Slide s = slides.get(slideIdx);
        FrameLayout root = new FrameLayout(ctx);
        root.setBackgroundColor(0xFF020812);
        android.util.DisplayMetrics dm = ctx.getResources().getDisplayMetrics();
        int sw = dm.widthPixels, sh = dm.heightPixels;
        FrameLayout.LayoutParams full = new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.MATCH_PARENT);

        // ---- vídeo em tela cheia (sem guia)
        boolean hasVideo = false;
        if (s.video.length() > 0) {
            File vf = Utility.getFile(s.video);
            if (vf.exists()) {
                VideoView vv = new VideoView(ctx);
                vv.setVideoPath(vf.getAbsolutePath());
                vv.setOnCompletionListener(new MediaPlayer.OnCompletionListener() {
                    @Override
                    public void onCompletion(MediaPlayer mp) {
                        nextSlide();
                    }
                });
                vv.setOnErrorListener(new MediaPlayer.OnErrorListener() {
                    @Override
                    public boolean onError(MediaPlayer mp, int w, int e) {
                        nextSlide();
                        return true;
                    }
                });
                root.addView(vv, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.MATCH_PARENT,
                        ViewGroup.LayoutParams.MATCH_PARENT, Gravity.CENTER));
                vv.start();
                hasVideo = true;
            }
        }

        // ---- fundo
        if (!hasVideo && s.image.length() > 0) {
            File f = Utility.getFile(s.image);
            if (f.exists()) {
                Bitmap bmp = BitmapFactory.decodeFile(f.getAbsolutePath());
                if (bmp != null) {
                    ImageView iv = new ImageView(ctx);
                    iv.setScaleType(ImageView.ScaleType.FIT_XY);
                    iv.setImageBitmap(bmp);
                    root.addView(iv, full);
                }
            }
        }

        final View.OnClickListener advance = new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                nextSlide();
            }
        };

        if (!hasVideo) {
            // ---- destaque + toque
            RectF hole = null;
            if (s.target != null) {
                hole = new RectF(s.target[0] / 100f * sw, s.target[1] / 100f * sh,
                        (s.target[0] + s.target[2]) / 100f * sw, (s.target[1] + s.target[3]) / 100f * sh);
            }
            final TextView[] bubbleRef = new TextView[1];
            SpotlightView spot = new SpotlightView(ctx, hole, s.tap && hole != null, new SpotlightView.Listener() {
                @Override
                public void onHit() {
                    nextSlide();
                }

                @Override
                public void onMiss() {
                    final TextView b = bubbleRef[0];
                    if (b == null) return;
                    b.animate().translationX(14).setDuration(60).withEndAction(new Runnable() {
                        public void run() {
                            b.animate().translationX(-14).setDuration(80).withEndAction(new Runnable() {
                                public void run() {
                                    b.animate().translationX(0).setDuration(60);
                                }
                            });
                        }
                    });
                }
            });
            root.addView(spot, full);

            // ---- personagem + balão
            String side = s.side.length() > 0 ? s.side : introSide;
            boolean left = !side.equals("right");
            String chPath = s.character.length() > 0 ? s.character : introCharacter;
            int charW = (int) (sw * 0.28f);
            boolean hasChar = false;
            if (chPath.length() > 0) {
                File cf = Utility.getFile(chPath);
                if (cf.exists()) {
                    Bitmap cb = BitmapFactory.decodeFile(cf.getAbsolutePath());
                    if (cb != null) {
                        ImageView civ = new ImageView(ctx);
                        civ.setScaleType(ImageView.ScaleType.FIT_END);
                        civ.setAdjustViewBounds(true);
                        civ.setImageBitmap(cb);
                        FrameLayout.LayoutParams cp = new FrameLayout.LayoutParams(charW, (int) (sh * 0.75f),
                                Gravity.BOTTOM | (left ? Gravity.LEFT : Gravity.RIGHT));
                        root.addView(civ, cp);
                        hasChar = true;
                    }
                }
            }
            if (s.text.length() > 0) {
                String nm = s.name.length() > 0 ? s.name : introName;
                TextView bubble = label(ctx, (nm.length() > 0 ? nm + "\n" : "") + s.text, 17, 0xFF10203A, true);
                bubble.setGravity(Gravity.CENTER_VERTICAL | Gravity.LEFT);
                GradientDrawable g = new GradientDrawable();
                g.setColor(0xFFFFFFFF);
                g.setStroke(dp(ctx, 3), 0xFF39C6FF);
                g.setCornerRadius(dp(ctx, 14));
                bubble.setBackground(g);
                bubble.setPadding(dp(ctx, 14), dp(ctx, 10), dp(ctx, 14), dp(ctx, 10));
                int margin = hasChar ? charW + dp(ctx, 8) : dp(ctx, 12);
                boolean bottom = hole == null || hole.centerY() < sh * 0.5f;
                FrameLayout.LayoutParams bp = new FrameLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT,
                        ViewGroup.LayoutParams.WRAP_CONTENT,
                        (bottom ? Gravity.BOTTOM : Gravity.TOP) | (left ? Gravity.LEFT : Gravity.RIGHT));
                bp.leftMargin = left ? margin : dp(ctx, 12);
                bp.rightMargin = left ? dp(ctx, 12) : margin;
                bp.topMargin = dp(ctx, 16);
                bp.bottomMargin = dp(ctx, 16);
                bubble.setMaxWidth((int) (sw - margin - dp(ctx, 24)));
                root.addView(bubble, bp);
                bubbleRef[0] = bubble;
            }

            // ---- contador
            TextView cnt = label(ctx, (slideIdx + 1) + "/" + slides.size() + (s.tap && hole != null
                    ? "  " + tr("(toque na área destacada)", "(tap the highlighted area)") : ""), 12, Color.WHITE, false);
            cnt.setBackgroundColor(0x88000000);
            cnt.setPadding(dp(ctx, 10), dp(ctx, 4), dp(ctx, 10), dp(ctx, 4));
            root.addView(cnt, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT,
                    ViewGroup.LayoutParams.WRAP_CONTENT, Gravity.TOP | Gravity.LEFT));
        }

        TextView skip = label(ctx, tr("Pular", "Skip"), 14, Color.WHITE, true);
        skip.setBackgroundColor(0x88000000);
        skip.setPadding(dp(ctx, 12), dp(ctx, 6), dp(ctx, 12), dp(ctx, 6));
        skip.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                endIntro();
            }
        });
        root.addView(skip, new FrameLayout.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT,
                ViewGroup.LayoutParams.WRAP_CONTENT, Gravity.TOP | Gravity.RIGHT));
        if (hasVideo) root.setOnClickListener(advance);

        backAction = new Runnable() {
            public void run() {
                endIntro();
            }
        };
        setContent(ctx, root);
        if (s.time > 0 && !hasVideo) {
            slideTimer = new Runnable() {
                public void run() {
                    nextSlide();
                }
            };
            uiHandler.postDelayed(slideTimer, s.time);
        }
    }

    // Fica no fim da classe: os overrides do port C citam as classes anonimas pelo numero de ordem.
    static void addCameraButtons(Context ctx, ArrayList<TextView> b) {
        if (Stereo.cameraMode() >= 0) {
            b.add(button(ctx, cameraText(), new Runnable() {
                public void run() {
                    Stereo.nextCamera();
                    buildModeMenu();
                }
            }));
        }
        if (Stereo.vrMode() >= 0) {
            b.add(button(ctx, vrText(), new Runnable() {
                public void run() {
                    Stereo.nextVr();
                    buildModeMenu();
                }
            }));
        }
        if (Stereo.anchorMode() >= 0) {
            b.add(button(ctx, anchorText(), new Runnable() {
                public void run() {
                    Stereo.nextAnchor();
                    buildModeMenu();
                }
            }));
        }
    }
}
