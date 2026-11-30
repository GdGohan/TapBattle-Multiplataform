package com.gdgohan.tapbattle.apk;

import android.content.Context;

import java.io.File;
import java.util.ArrayList;
import java.util.List;

/**
 * Menus que aparecem DEPOIS da seleção de cartas e ANTES da tela de loading:
 * cenário -> paleta do cenário -> música de batalha.
 *
 * Chamado por TCBManajer no estado 712 (bloqueia a thread do jogo, que dorme em Gate.await()).
 * Resultados: {@link #stage} (-1 = cenário padrão do personagem), {@link #backPaletteDone}
 * e a música, retirada por {@link #takeBgm()} quando a música de batalha começa (estado 716).
 *
 * Config/PreBattle.dac (opcional): linha "ArcadeMusic=true" liga o menu de música no arcade.
 */
final class PreBattle {
    private PreBattle() {}

    static volatile int stage = -1;
    static volatile boolean backPaletteDone;
    private static volatile String bgm;

    /** Etapas mostradas na barra de progresso dos menus (null fora do fluxo). */
    static volatile String[] steps;
    static volatile int stepIndex;

    static boolean wantsStageMenu() {
        int m = TCBManajer.iPlayMode;
        return m == 2 || m == 8 || m == 9;
    }

    private static boolean wantsMusicMenu() {
        if (wantsStageMenu()) return true;
        if (TCBManajer.iPlayMode != 0 || Utility.useStory()) return false;
        List<String> lines = Utility.cachedLines("Config/PreBattle.dac");
        if (lines == null) return false;
        for (String l : lines) {
            if (l.trim().equalsIgnoreCase("ArcadeMusic=true")) return true;
        }
        return false;
    }

    static void reset() {
        stage = -1;
        backPaletteDone = false;
    }

    static String takeBgm() {
        String b = bgm;
        bgm = null;
        return b;
    }

    private static boolean fileHasPrefix(File f, String prefix) {
        List<String> lines = Utility.cachedLines("Config/" + f.getName());
        if (lines == null) return false;
        for (String l : lines) if (l.trim().startsWith(prefix)) return true;
        return false;
    }

    private static final int K_STAGE = 0, K_PALETTE = 1, K_MUSIC = 2;

    /** Mostra, em ordem, cenário -> paleta do cenário -> música. Não há "voltar": cada etapa só avança. */
    static void run(GlobalWork gw) {
        ComboEngine.reload(); // relê Config/combos a cada batalha
        reset();
        bgm = null;
        steps = null;
        try {
            Context ctx = gw.context;
            boolean doStage = wantsStageMenu()
                    && !MenuKit.readEntries(AndroidData.getFile(ctx, "Config/BackNo.dac"), "$BACK_").isEmpty();
            boolean doPalette = doStage && Utility.loadPalette()
                    && fileHasPrefix(new File("AltPalette.dac"), "BACK");
            boolean doMusic = wantsMusicMenu()
                    && !MenuKit.readEntries(AndroidData.getFile(ctx, "Config/AudioSND.dac"), "$SND_").isEmpty();

            List<String> names = new ArrayList<String>();
            List<Integer> kinds = new ArrayList<Integer>();
            if (doStage) { names.add(MenuKit.tr("Stage", "Cenário")); kinds.add(K_STAGE); }
            if (doPalette) { names.add(MenuKit.tr("Palette", "Paleta")); kinds.add(K_PALETTE); }
            if (doMusic) { names.add(MenuKit.tr("Music", "Música")); kinds.add(K_MUSIC); }
            if (kinds.isEmpty()) return;
            steps = names.toArray(new String[0]);

            for (int i = 0; i < kinds.size(); i++) {
                stepIndex = i;
                int kind = kinds.get(i);
                if (kind == K_STAGE) {
                    MenuStage.MBackno(ctx);
                    MenuStage.await();
                    stage = MenuStage.iBackNoS;
                } else if (kind == K_PALETTE) {
                    if (stage != -1) { // cenário padrão: a paleta é perguntada depois, no estado 714
                        Palette.load(ctx, "Back", new int[]{1, 2}, stage);
                        Palette.await();
                        backPaletteDone = true;
                    }
                } else {
                    pickMusic(ctx);
                }
            }
        } catch (Throwable t) {
            android.util.Log.e("PreBattle", "falha nos menus pré-batalha", t);
        } finally {
            steps = null; // menus abertos depois (ex.: paleta no estado 714) não mostram a barra
        }
    }

    private static void pickMusic(final Context ctx) {
        final SoundEffect se = SoundEffect.getInstance();
        final boolean resume = se.pauseCurrentBgm();
        final float vol = (float) ((double) ((float) (TCBManajer.ConfigData[2] & 255) / 100.0F) * 0.7D);
        final MenuKit.Gate gate = new MenuKit.Gate();
        gate.begin();
        MenuKit.runOnUi(new Runnable() {
            @Override public void run() {
                MusicMenu.show(ctx, "", vol, new MusicMenu.Listener() {
                    @Override public void onChosen(String f) { bgm = f; }
                    @Override public void onCancel() { bgm = null; }
                    @Override public void onClosed() { gate.end(); }
                });
            }
        });
        gate.await();
        if (bgm == null && resume) se.resumeCurrentBgm();
    }
}
