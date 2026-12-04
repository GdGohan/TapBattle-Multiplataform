package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.widget.TextView;

import java.util.ArrayList;

/**
 * Modo equipe (1vs1 até 5vs5) para Versus e Treino - variante "um por vez".
 *
 * Fluxo:
 *  1) loadMenu (Versus/Treino) mostra o menu de tamanho do time (showSizeMenu).
 *  2) A tela de seleção roda uma vez por integrante: primeiro os N do jogador, depois os N da CPU, em ordem.
 *  3) Na luta só UM integrante por lado fica em campo. Quando ele cai (KO) entra o próximo vivo da ordem
 *     (vale para a CPU também). O jogador também troca tocando no ícone do canto superior esquerdo,
 *     desde que o angry não esteja ativo nem com a energia cheia.
 *  4) O lado só perde o round quando todos os integrantes caem.
 *
 * Config/Team.ini (criado sozinho): área de toque do ícone em coordenadas do jogo (480x320).
 */
public final class TeamMode {
    private TeamMode() {}

    public static final int MAX = 5;
    static final long KO_DELAY_MS = 1200;
    static final long TAP_COOLDOWN_MS = 350;

    /** Tamanho escolhido no menu (1 = 1vs1 normal, sem equipe). */
    public static volatile int size = 1;

    static final int[][] roster = new int[2][MAX];   // personagens na ordem de escolha
    static final int[] count = new int[2];           // escolhas feitas por lado
    static final int[][] hp = new int[2][MAX];       // -1 = cheio (ainda não usado), 0 = caiu, >0 = vida guardada
    static final int[][] syn = new int[2][MAX];      // -1 = padrão, >=0 = energia guardada
    static final int[] cur = new int[2];             // integrante em campo
    static final boolean[] koWait = new boolean[2];
    static final long[] koAt = new long[2];
    static long lastTap = 0;
<<<<<<< HEAD
=======
    static boolean swapKeyPrev;                       // L (L1) do controle: mesmo efeito do toque no icone (PSP, controle no Android/PC)
>>>>>>> deec5fe (commit)

    // área do ícone (canto superior esquerdo) - Config/Team.ini
    static boolean cfgLoaded = false;
    static int iconX = 0, iconY = 0, iconW = 100, iconH = 80;

    public static boolean active() {
        return size > 1 && (TCBManajer.iPlayMode == 2 || TCBManajer.iPlayMode == 9);
    }

    public static void reset() {
        size = 1;
        resetPicks();
    }

    public static void resetPicks() {
        for (int s = 0; s < 2; s++) {
            count[s] = 0;
            cur[s] = 0;
            koWait[s] = false;
            for (int i = 0; i < MAX; i++) {
                roster[s][i] = -1;
                hp[s][i] = -1;
                syn[s][i] = -1;
            }
        }
    }

    static void loadConfig() {
        if (cfgLoaded) return;
        cfgLoaded = true;
        try {
            if (!Utility.getFile("Config/Team.ini").exists()) {
                ExtraModes.writeText("Config/Team.ini",
                        "// Modo equipe: area de toque do icone de troca (coordenadas do jogo, tela 480x320)\n"
                                + "IconX=0\nIconY=0\nIconW=100\nIconH=80\n");
            }
            for (String raw : ExtraModes.readLines("Config/Team.ini")) {
                String l = raw.trim();
                if (ExtraModes.isComment(l) || l.indexOf('=') < 0) continue;
                String k = l.substring(0, l.indexOf('=')).trim();
                String v = l.substring(l.indexOf('=') + 1).trim();
                if (k.equalsIgnoreCase("IconX")) iconX = ExtraModes.toInt(v, iconX);
                else if (k.equalsIgnoreCase("IconY")) iconY = ExtraModes.toInt(v, iconY);
                else if (k.equalsIgnoreCase("IconW")) iconW = ExtraModes.toInt(v, iconW);
                else if (k.equalsIgnoreCase("IconH")) iconH = ExtraModes.toInt(v, iconH);
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    // ------------------------------------------------------------------
    // MENU DE TAMANHO (mesmo estilo do menu de modos do arcade)
    // ------------------------------------------------------------------

    /** Mostra o menu e deixa ExtraModes.pauseGame ligado até a escolha (a thread do jogo espera). */
    public static void showSizeMenu() {
        ExtraModes.loadConfig();
        ExtraModes.pauseGame = true;
        ExtraModes.cancelled = false;
        ExtraModes.ui(new Runnable() {
            @Override
            public void run() {
                try {
                    ExtraModes.closeDialog();
                    buildSizeMenu();
                } catch (Exception e) {
                    e.printStackTrace();
                    size = 1;
                    ExtraModes.done();
                }
            }
        });
    }

    static void buildSizeMenu() {
        final Context ctx = Utility.activ;
        ExtraModes.backAction = null;
        ArrayList<TextView> b = new ArrayList<TextView>();
        for (int n = 1; n <= MAX; n++) {
            final int nn = n;
            b.add(ExtraModes.button(ctx, n + " vs " + n, new Runnable() {
                public void run() {
                    size = nn;
                    ExtraModes.done();
                }
            }));
        }
        b.add(ExtraModes.button(ctx, ExtraModes.tr("Voltar", "Back"), new Runnable() {
            public void run() {
                size = 1;
                ExtraModes.cancel();
            }
        }));
        ExtraModes.setContent(ctx, ExtraModes.menuLayout(ctx, ExtraModes.tr("Modo de Equipe", "Team Mode"), b));
    }

    // ------------------------------------------------------------------
    // SELEÇÃO EM ORDEM
    // ------------------------------------------------------------------

    /** Começa a seleção: zera as escolhas e avisa quem escolhe primeiro. */
    public static void beginSelection() {
        resetPicks();
        if (size > 1) toastPick(0);
    }

    /**
     * Registra a escolha {@code ch} do lado {@code side} (0 = jogador, 1 = CPU).
     * Retorna true se esse lado ainda precisa escolher mais integrantes.
     */
    public static boolean pick(int side, int ch) {
        if (size <= 1) return false;
        if (count[side] < size) roster[side][count[side]++] = ch;
        boolean more = count[side] < size;
        if (more) toastPick(side);
        else if (side == 0) toastPick(1);
        return more;
    }

    /** O primeiro escolhido de cada lado é quem começa em campo. */
    public static int leader(int side) {
        return roster[side][0];
    }

    static void toastPick(int side) {
        try {
            int n = Math.min(count[side] + 1, size);
            Utility.showToast((side == 0 ? ExtraModes.tr("Sua equipe", "Your team") : "CPU")
                    + ": " + n + "/" + size);
        } catch (Exception ignored) {
        }
    }

    /** Integrantes de {@code side} diferentes de {@code base} (para o FormCache pré-carregar). */
    static java.util.List<Integer> membersExcept(int side, int base) {
        ArrayList<Integer> out = new ArrayList<Integer>();
        if (!active() || side < 0 || side > 1) return out;
        for (int i = 0; i < count[side]; i++) {
            int c = roster[side][i];
            if (c >= 0 && c != base && !out.contains(Integer.valueOf(c))) out.add(Integer.valueOf(c));
        }
        return out;
    }

    // ------------------------------------------------------------------
    // LUTA
    // ------------------------------------------------------------------

    /** Chamar no começo de cada carregamento de round (antes de ler PlayerType). */
    public static void beforeLoad() {
        if (!active()) return;
        for (int s = 0; s < 2; s++) {
            cur[s] = 0;
            koWait[s] = false;
            for (int i = 0; i < MAX; i++) {
                hp[s][i] = -1;
                syn[s][i] = -1;
            }
            if (roster[s][0] >= 0) TCBManajer.PlayerType[s] = roster[s][0];
        }
    }

    /** false enquanto uma troca por KO está pendente: o round não pode acabar ainda. */
    public static boolean allowRoundEnd() {
        return !active() || (!koWait[0] && !koWait[1]);
    }

    static int nextAlive(int s) {
        int n = count[s];
        for (int k = 1; k < n; k++) {
            int i = (cur[s] + k) % n;
            if (hp[s][i] != 0) return i;
        }
        return -1;
    }

    static boolean switchTo(TCBManajer tm, GlobalWork gw, int s, int idx) {
        if (idx < 0 || idx == cur[s] || idx >= count[s]) return false;
        int old = cur[s];
        int oldHp = hp[s][old];
        int oldSyn = syn[s][old];
        hp[s][old] = TCBManajer.Life[s] <= 0 ? 0 : TCBManajer.Life[s];
        syn[s][old] = TCBManajer.Synchro[s];
        if (!tm.teamSwitch(gw, s, roster[s][idx])) {
            hp[s][old] = oldHp;
            syn[s][old] = oldSyn;
            return false;
        }
        cur[s] = idx;
        tm.teamEnter(gw, s, hp[s][idx], syn[s][idx]);
        return true;
    }

    /** Chamar todo frame de luta (estado 729). */
    public static void tick(TCBManajer tm, GlobalWork gw) {
        if (!active() || !TCBManajer.bGameStart) return;
        long now = System.currentTimeMillis();
        for (int s = 0; s < 2; s++) {
            if (count[s] < 2) continue;
            // KO: entra o próximo vivo; sem reserva, deixa o round acabar normalmente
            if (TCBManajer.Life[s] <= 0) {
                hp[s][cur[s]] = 0;
                if (nextAlive(s) < 0) {
                    koWait[s] = false;
                } else if (!koWait[s]) {
                    koWait[s] = true;
                    koAt[s] = now;
                } else if (now - koAt[s] >= KO_DELAY_MS) {
                    koWait[s] = false;
                    switchTo(tm, gw, s, nextAlive(s));
                }
            } else {
                koWait[s] = false;
                hp[s][cur[s]] = TCBManajer.Life[s];
                syn[s][cur[s]] = TCBManajer.Synchro[s];
            }
        }
        pollIconTap(tm, gw, now);
    }

    /** Toque no ícone (canto superior esquerdo): troca o jogador para o próximo vivo da ordem. */
    static void pollIconTap(TCBManajer tm, GlobalWork gw, long now) {
<<<<<<< HEAD
=======
        boolean l1 = Utility.gamepad != null && Utility.gamepad.held(android.view.KeyEvent.KEYCODE_BUTTON_L1);
        boolean padTap = l1 && !swapKeyPrev;
        swapKeyPrev = l1;
>>>>>>> deec5fe (commit)
        int s = TCBManajer.iPlayerNo;
        if (s < 0 || s > 1 || count[s] < 2 || koWait[s]) return;
        if (now - lastTap < TAP_COOLDOWN_MS) return;
        loadConfig();
<<<<<<< HEAD
        boolean hit = false;
=======
        boolean hit = padTap;
>>>>>>> deec5fe (commit)
        for (int t = 0; t < TCBManajer.TouchesStatus.length; t++) {
            if (TCBManajer.TouchesStatus[t] != 1) continue;
            int x = TCBManajer.TouchesXPos[t], y = TCBManajer.TouchesYPos[t];
            if (x >= iconX && x < iconX + iconW && y >= iconY && y < iconY + iconH) {
                hit = true;
                break;
            }
        }
        if (!hit) return;
        lastTap = now;
        // não troca com angry ativo ou com a energia de angry cheia
        if (TCBManajer.AngryOn[s] || TCBManajer.Synchro[s] >= TCBManajer.SynchroMax[s]) return;
        int next = nextAlive(s);
        if (next >= 0) switchTo(tm, gw, s, next);
    }
}
