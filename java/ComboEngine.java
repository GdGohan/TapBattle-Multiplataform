package com.gdgohan.tapbattle.apk;

import android.content.Context;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collections;
import java.util.Comparator;
import java.util.HashMap;
import java.util.List;
import java.util.Locale;

/**
 * Combos configuráveis (estilo MUGEN / KOF).
 *
 *   Config/combos/combo.ini         combos globais (todos os personagens)
 *   Config/combos/charNN/*.ini      combos só do personagem NN (char00, char09 ...); também vale charNN.ini
 *   Config/combos/buttons.ini       (opcional) nomes dos botões -> máscara de tecla do jogo
 *
 * Formato (veja os exemplos que acompanham o patch):
 *   [Config]            window=12  lead=3  debug=0
 *   [NomeDoCombo]
 *   input = D, DF, F, A         sequência (tokens separados por vírgula; "+" = ao mesmo tempo)
 *   ano   = 120                 (opcional) número da ANIMAÇÃO no .dac do personagem
 *   type  = 2                   (opcional) linha da tabela de golpes (0-18 no jogo original) (HDAT 4, SpecialType): tipo, ANO padrão, projéteis.
 *                               Sem type: linha 0 no chão, 6 no ar em pulo, 3 no ar nos outros casos
 *   window= 10                  (opcional) quadros máximos entre um token e o próximo
 *   air   = any | ground | air  (opcional)
 *   when  = neutral | cancel | any   neutral = parado/andando; cancel = durante uma janela de cancelamento (golpe acertou)
 *   from  = 5, 6, 10-12         (opcional) só cancela a partir destas animações (ANO atual)
 *   near  = 130                 (opcional) só sai com o oponente a até tantos pixels
 *   flash = 0                   (opcional) cancela direto, sem a pausa com clarão dos especiais
 *   cost  = 100                 (opcional) gasto de synchro (nas linhas 9-12 o próprio jogo cobra; aqui é só o mínimo)
 *   priority = 0                (opcional) maior vence quando dois combos casam
 *
 * Tokens: direções relativas ao lado em que o personagem olha — U D F(frente) B(trás) UF UB DF DB N(neutro);
 * botões A (ataque; X chega junto, use A), B1 B2 B3 B4 (botões extras), R (fúria), S T Y G K Z (não confirmados)
 * ou #número = máscara crua. Só personagens controlados por humano.
 * Global x personagem: valem os dois; um combo do personagem com o MESMO NOME substitui o global.
 * Num .ini do personagem, [Config] globals=off ignora todos os globais daquele personagem.
 */
final class ComboEngine {
    private ComboEngine() {}

    // ------------------------------------------------------------------ configuração
    static final class Token {
        int dir;          // máscara F=1 B=2 U=4 D=8 (0 = qualquer / não exigida)
        int buttons;      // máscara de botões que devem ser APERTADOS neste quadro
        boolean neutral;  // exige direção neutra
    }

    static final class Combo {
        String name;
        Token[] seq;
        int ano = -1;
        int type = -1;
        int window = -1;
        int air;      // 0 qualquer, 1 chão, 2 ar
        int when;     // 0 neutral, 1 cancel, 2 any
        int[] from;   // pares [min,max]
        int cost;
        int maxDist;
        boolean noFlash;
        int priority;
        String source;
    }

    private static final int DIR_F = 1, DIR_B = 2, DIR_U = 4, DIR_D = 8;

    private static final HashMap<String, Integer> BUTTONS = new HashMap<String, Integer>();
    private static int allButtons;
    private static int defWindow = 12;
    private static int defLead = 3;
    private static boolean debugInput;
    private static final HashMap<Integer, List<Combo>> CACHE = new HashMap<Integer, List<Combo>>();
    private static boolean loadedButtons;
    private static boolean parseNoGlobals; // [Config] globals=off num .ini do personagem
    private static int overridden;

    /** Descarta o que foi lido (chamado no começo de cada batalha: editar os .ini entre lutas funciona). */
    static synchronized void reload() {
        CACHE.clear();
        loadedButtons = false;
        for (int p = 0; p < 2; p++) {
            count[p] = 0;
            pending[p] = -1;
            cooldown[p] = 0;
        }
    }

    private static void loadButtons(Context ctx) {
        if (loadedButtons) return;
        loadedButtons = true;
        BUTTONS.clear();
        // Lido do layout de controles em batalha (AddPad): o botão de ataque da tela envia 16640 = 16384 + 256,
        // os 4 botões extras (tipo de controle 1) enviam 1048576, 2097152, 4194304, 8388608 e o botão de
        // fúria (怒) envia 553648128. Os demais (S, T, G, K, Y, Z) vêm do CmdCheck e NÃO foram confirmados.
        BUTTONS.put("A", 16384);      // ataque (sempre chega junto com X)
        BUTTONS.put("X", 256);        // 2º bit do botão de ataque; use A nos combos
        BUTTONS.put("B1", 1048576);   // botões extras do tipo de controle 1, na ordem do layout
        BUTTONS.put("B2", 2097152);
        BUTTONS.put("B3", 4194304);
        BUTTONS.put("B4", 8388608);
        BUTTONS.put("R", 553648128);  // fúria (怒): dois bits de uma vez
        BUTTONS.put("S", 8192);
        BUTTONS.put("T", 65536);
        BUTTONS.put("Y", 524288);
        BUTTONS.put("G", 32768);
        BUTTONS.put("K", 2048);
        BUTTONS.put("Z", 1073741824);
        List<String> lines = readLines(AndroidData.getFile(ctx, "Config/combos/buttons.ini"));
        for (String raw : lines) {
            String l = stripComment(raw);
            int eq = l.indexOf('=');
            if (eq <= 0) continue;
            try {
                BUTTONS.put(l.substring(0, eq).trim().toUpperCase(Locale.ROOT), Integer.valueOf(Integer.parseInt(l.substring(eq + 1).trim())));
            } catch (NumberFormatException e) {
                LogUtil.log("combos/buttons.ini: valor inválido em '" + raw + "'");
            }
        }
        allButtons = 0;
        for (Integer v : BUTTONS.values()) allButtons |= v.intValue();
    }

    private static List<String> readLines(File f) {
        ArrayList<String> out = new ArrayList<String>();
        if (f == null || !f.isFile()) return out;
        BufferedReader r = null;
        try {
            r = new BufferedReader(new FileReader(f));
            String l;
            while ((l = r.readLine()) != null) out.add(l);
        } catch (IOException e) {
            LogUtil.log("combos: erro lendo " + f + ": " + e);
        } finally {
            if (r != null) try { r.close(); } catch (IOException ignored) {}
        }
        return out;
    }

    private static String stripComment(String s) {
        String t = s.trim();
        if (t.startsWith(";") || t.startsWith("//") || t.startsWith("#")) return "";
        int c = t.indexOf(';');
        if (c >= 0) t = t.substring(0, c).trim();
        return t;
    }

    /** Lê antes da luta (tela de loading) os combos dos dois lutadores e de todas as suas formas, sem I/O durante o jogo. */
    static void preload(Context ctx, int p1, int p2) {
        try {
            loadButtons(ctx);
            int[] base = {p1, p2};
            for (int b : base) {
                if (b < 0) continue;
                forChar(ctx, b);
                for (Integer f : CharT.formsFor(b)) forChar(ctx, f.intValue());
            }
        } catch (RuntimeException e) {
            LogUtil.log("ComboEngine.preload: " + e);
        }
    }

    /** Combos que valem para o personagem {@code charId}: globais + pasta charNN (os do personagem vêm primeiro). */
    static synchronized List<Combo> forChar(Context ctx, int charId) {
        List<Combo> hit = CACHE.get(Integer.valueOf(charId));
        if (hit != null) return hit;
        loadButtons(ctx);
        ArrayList<Combo> all = new ArrayList<Combo>();
        parseNoGlobals = false;
        overridden = 0;
        String two = String.format(Locale.ROOT, "%02d", charId);
        File dir = AndroidData.getFile(ctx, "Config/combos/char" + two);
        if (dir.isDirectory()) {
            File[] files = dir.listFiles();
            if (files != null) {
                Arrays.sort(files);
                for (File f : files) if (f.isFile() && f.getName().toLowerCase(Locale.ROOT).endsWith(".ini")) parse(f, all, true);
            }
        }
        parse(AndroidData.getFile(ctx, "Config/combos/char" + two + ".ini"), all, true);
        int ownCount = all.size();
        if (!parseNoGlobals) parse(AndroidData.getFile(ctx, "Config/combos/combo.ini"), all, false);
        LogUtil.log("combos[char " + charId + "]: " + ownCount + " do personagem + " + (all.size() - ownCount)
                + " globais" + (overridden > 0 ? " (" + overridden + " global(is) substituído(s) por ter o mesmo nome)" : "")
                + (parseNoGlobals ? " [globals=off]" : ""));
        Collections.sort(all, new Comparator<Combo>() { // maior prioridade, depois sequência mais longa
            @Override public int compare(Combo a, Combo b) {
                if (a.priority != b.priority) return b.priority - a.priority;
                return b.seq.length - a.seq.length;
            }
        });
        CACHE.put(Integer.valueOf(charId), all);
        return all;
    }

    private static void parse(File f, List<Combo> out, boolean charFile) {
        if (!f.isFile()) return;
        Combo cur = null;
        String curName = null;
        for (String raw : readLines(f)) {
            String l = stripComment(raw);
            if (l.isEmpty()) continue;
            if (l.startsWith("[") && l.endsWith("]")) {
                finish(cur, out);
                curName = l.substring(1, l.length() - 1).trim();
                if (curName.equalsIgnoreCase("Config")) {
                    cur = null;
                } else {
                    cur = new Combo();
                    cur.name = curName;
                    cur.source = f.getName();
                }
                continue;
            }
            int eq = l.indexOf('=');
            if (eq <= 0) continue;
            String k = l.substring(0, eq).trim().toLowerCase(Locale.ROOT);
            String v = l.substring(eq + 1).trim();
            try {
                if (cur == null) { // [Config]
                    if (k.equals("window")) defWindow = Integer.parseInt(v);
                    else if (k.equals("lead")) defLead = Integer.parseInt(v);
                    else if (k.equals("debug")) debugInput = v.equals("1") || v.equalsIgnoreCase("true") || v.equalsIgnoreCase("yes");
                    else if (k.equals("globals") && charFile) parseNoGlobals = v.equals("0") || v.equalsIgnoreCase("off") || v.equalsIgnoreCase("no");
                    continue;
                }
                if (k.equals("input")) cur.seq = parseSeq(v);
                else if (k.equals("ano")) cur.ano = Integer.parseInt(v);
                else if (k.equals("type")) cur.type = Integer.parseInt(v);
                else if (k.equals("window")) cur.window = Integer.parseInt(v);
                else if (k.equals("cost")) cur.cost = Integer.parseInt(v);
                else if (k.equals("near")) cur.maxDist = Integer.parseInt(v);
                else if (k.equals("flash")) cur.noFlash = v.equals("0") || v.equalsIgnoreCase("no") || v.equalsIgnoreCase("off");
                else if (k.equals("priority")) cur.priority = Integer.parseInt(v);
                else if (k.equals("air")) cur.air = v.equalsIgnoreCase("ground") ? 1 : v.equalsIgnoreCase("air") ? 2 : 0;
                else if (k.equals("when")) cur.when = v.equalsIgnoreCase("cancel") ? 1 : v.equalsIgnoreCase("any") ? 2 : 0;
                else if (k.equals("from")) cur.from = parseRanges(v);
                else if (k.equals("enabled") && (v.equals("0") || v.equalsIgnoreCase("no") || v.equalsIgnoreCase("false"))) cur.seq = null;
                else LogUtil.log("combos: chave desconhecida '" + k + "' em [" + curName + "] (" + f.getName() + ")");
            } catch (RuntimeException e) {
                LogUtil.log("combos: valor inválido '" + raw.trim() + "' em [" + curName + "] (" + f.getName() + "): " + e.getMessage());
                if (cur != null) cur.seq = null; // combo quebrado não entra
            }
        }
        finish(cur, out);
    }

    private static void finish(Combo c, List<Combo> out) {
        if (c == null || c.seq == null || c.seq.length == 0) return;
        if (c.ano < 0 && c.type < 0) {
            LogUtil.log("combos: [" + c.name + "] ignorado: informe 'ano' e/ou 'type' (" + c.source + ")");
            return;
        }
        for (Combo o : out) if (o.name.equals(c.name)) { overridden++; return; } // o do personagem (lido antes) vence o global de mesmo nome
        out.add(c);
    }

    private static int[] parseRanges(String v) {
        String[] parts = v.split(",");
        int[] r = new int[parts.length * 2];
        for (int i = 0; i < parts.length; i++) {
            String p = parts[i].trim();
            int dash = p.indexOf('-', 1);
            if (dash > 0) {
                r[i * 2] = Integer.parseInt(p.substring(0, dash).trim());
                r[i * 2 + 1] = Integer.parseInt(p.substring(dash + 1).trim());
            } else {
                r[i * 2] = r[i * 2 + 1] = Integer.parseInt(p);
            }
        }
        return r;
    }

    private static Token[] parseSeq(String v) {
        String[] parts = v.split(",");
        Token[] seq = new Token[parts.length];
        for (int i = 0; i < parts.length; i++) {
            Token t = new Token();
            for (String raw : parts[i].split("\\+")) {
                String p = raw.trim().toUpperCase(Locale.ROOT);
                if (p.isEmpty()) throw new IllegalArgumentException("token vazio");
                if (p.equals("N")) { t.neutral = true; continue; }
                if (p.startsWith("#")) { t.buttons |= Integer.parseInt(p.substring(1)); continue; }
                Integer b = BUTTONS.get(p);
                if (b != null) { t.buttons |= b.intValue(); continue; }
                int d = 0;
                String rest = p;
                if (rest.equals("UF") || rest.equals("UB") || rest.equals("DF") || rest.equals("DB")) {
                    d = (rest.charAt(0) == 'U' ? DIR_U : DIR_D) | (rest.charAt(1) == 'F' ? DIR_F : DIR_B);
                } else if (rest.equals("U")) d = DIR_U;
                else if (rest.equals("D")) d = DIR_D;
                else if (rest.equals("F")) d = DIR_F;
                else if (rest.equals("B")) d = DIR_B;
                else throw new IllegalArgumentException("token inválido '" + raw.trim() + "'");
                t.dir |= d;
            }
            seq[i] = t;
        }
        return seq;
    }

    // ------------------------------------------------------------------ gravação das entradas
    private static final int MAXEV = 32;
    private static final int[][] evFrame = new int[2][MAXEV];
    private static final int[][] evDir = new int[2][MAXEV];
    private static final int[][] evPressed = new int[2][MAXEV];
    private static final boolean[][] evChg = new boolean[2][MAXEV];
    private static final int[] count = new int[2];   // eventos válidos no anel
    private static final int[] head = new int[2];    // próxima posição de escrita
    private static final int[] frame = new int[2];
    private static final int[] prevDir = new int[2];
    private static final int[] prevBtn = new int[2];
    private static final int[] prevKey = new int[2];
    /** bits usados como direção (não são botões): 1 2 4 8 16 32 64 128 512 1024 4096 */
    private static final int DIRBITS = 1 | 2 | 4 | 8 | 16 | 32 | 64 | 128 | 512 | 1024 | 4096;
    private static final int[] pending = {-1, -1};
    private static final int[] cooldown = new int[2];
    /** Estado em que o golpe começa: 880 direto, 929 cancelando com clarão, 923 supremo. */
    static int startState = 880;

    private static int dirMask(int key, boolean facingLeft) {
        boolean up = (key & 1) != 0, down = (key & 2) != 0, left = (key & 4) != 0, right = (key & 8) != 0;
        boolean fwd = facingLeft ? left : right;
        boolean back = facingLeft ? right : left;
        return (fwd ? DIR_F : 0) | (back ? DIR_B : 0) | (up ? DIR_U : 0) | (down ? DIR_D : 0);
    }

    /** Chamado a cada quadro para cada jogador humano, com a máscara de teclas do jogo. */
    static void record(int p, int key, boolean facingLeft) {
        if (p < 0 || p > 1) return;
        if (!loadedButtons) loadButtons(Utility.activ);
        if (allButtons == 0) return;
        frame[p]++;
        if (cooldown[p] > 0) cooldown[p]--;
        int dir = dirMask(key, facingLeft);
        int btn = key & allButtons;
        int pressed = btn & ~prevBtn[p];
        boolean chg = dir != prevDir[p];
        if (chg || pressed != 0) {
            int i = head[p];
            evFrame[p][i] = frame[p];
            evDir[p][i] = dir;
            evPressed[p][i] = pressed;
            evChg[p][i] = chg;
            head[p] = (i + 1) % MAXEV;
            if (count[p] < MAXEV) count[p]++;
        }
        if (debugInput) {
            int fresh = key & ~prevKey[p] & ~DIRBITS;
            if (fresh != 0) {
                int unknown = fresh & ~allButtons;
                Utility.showToast("tecla: " + (fresh & allButtons) + " [" + buttonNames(fresh & allButtons) + "]"
                        + (unknown != 0 ? " desconhecido=" + unknown : ""));
            }
        }
        prevKey[p] = key;
        prevDir[p] = dir;
        prevBtn[p] = btn;
    }

    private static String buttonNames(int mask) {
        StringBuilder sb = new StringBuilder();
        for (java.util.Map.Entry<String, Integer> e : BUTTONS.entrySet()) {
            if ((mask & e.getValue().intValue()) != 0) {
                if (sb.length() > 0) sb.append('+');
                sb.append(e.getKey());
            }
        }
        return sb.length() > 0 ? sb.toString() : String.valueOf(mask);
    }

    private static int evIndex(int p, int back) { // back = 0 é o evento mais recente
        return ((head[p] - 1 - back) % MAXEV + MAXEV) % MAXEV;
    }

    private static boolean tokenMatches(Token t, int p, int i) {
        int dir = evDir[p][i];
        if (t.buttons != 0) {
            if ((evPressed[p][i] & t.buttons) != t.buttons) return false;
            if (t.neutral) return dir == 0;
            if (t.dir != 0) return (dir & t.dir) == t.dir;
            return true;
        }
        if (!evChg[p][i]) return false; // token só de direção = mudança de direção
        if (t.neutral) return dir == 0;
        return dir == t.dir;
    }

    private static boolean matchSeq(Combo c, int p) {
        int window = c.window > 0 ? c.window : defWindow;
        int n = c.seq.length;
        int back = 0;
        int nextFrame = -1;
        for (int k = n - 1; k >= 0; k--) {
            boolean found = false;
            while (back < count[p]) {
                int i = evIndex(p, back);
                int f = evFrame[p][i];
                if (k == n - 1) {
                    if (frame[p] - f > defLead) return false;
                } else if (nextFrame - f > window) {
                    return false;
                }
                back++;
                if (tokenMatches(c.seq[k], p, i)) {
                    nextFrame = f;
                    found = true;
                    break;
                }
            }
            if (!found) return false;
        }
        return true;
    }

    // ------------------------------------------------------------------ início do combo
    /**
     * Verifica se algum combo casa agora. Em caso positivo prepara o golpe (linha SpecialType, ANO e
     * custo) e devolve true: quem chamou entra em {@link #startState}.
     */
    static boolean tryStart(TCBManajer t, GlobalWork gw, int p, boolean cancelCtx) {
        if (p < 0 || p > 1 || cooldown[p] > 0 || count[p] == 0) return false;
        if (TCBManajer.AICtrl[p]) return false;
        try {
            List<Combo> list = forChar(Utility.activ, TCBManajer.LoadData[p + 3]);
            if (list.isEmpty()) return false;
            boolean air = TCBManajer.PlayerYPos[p] != 15728640;
            int curAno = t.objExec != null ? t.objExec.ano : -1;
            for (Combo c : list) {
                if (c.when == 0 && cancelCtx) continue;
                if (c.when == 1 && !cancelCtx) continue;
                if (c.air == 1 && air) continue;
                if (c.air == 2 && !air) continue;
                if (cancelCtx && c.from != null && !inRanges(c.from, curAno)) continue;
                if (c.cost > 0 && TCBManajer.Synchro[p] < c.cost) continue;
                if (c.maxDist > 0 && Math.abs((TCBManajer.PlayerXPos[0] >> 16) - (TCBManajer.PlayerXPos[1] >> 16)) > c.maxDist) continue;
                if (!matchSeq(c, p)) continue;
                int row = c.type >= 0 ? c.type : (air ? (TCBManajer.PlayerAir[p] ? 6 : 3) : 0); // mesma regra do jogo para a Arte 1
                TCBManajer.SpecialType[p] = row;
                pending[p] = c.ano;
                boolean superMove = row >= 9 && row <= 12;
                startState = superMove ? 923 : cancelCtx && !c.noFlash ? 929 : 880;
                if (c.cost > 0 && !superMove) t.SYNCHRO_DEC(gw, p, c.cost);
                count[p] = 0;
                cooldown[p] = 6; // evita reaproveitar as mesmas teclas no quadro seguinte
                if (Utility.DebugMode2()) Utility.showToast("combo: " + c.name + (c.ano >= 0 ? " ano=" + c.ano : "") + " type=" + row);
                return true;
            }
        } catch (RuntimeException e) {
            LogUtil.log("ComboEngine.tryStart: " + e);
        }
        return false;
    }

    private static boolean inRanges(int[] r, int v) {
        for (int i = 0; i + 1 < r.length; i += 2) if (v >= r[i] && v <= r[i + 1]) return true;
        return false;
    }

    /** ANO escolhido pelo combo para este golpe (consumido por StartPlayerAttack), ou -1. */
    static int takeAno(int p) {
        if (p < 0 || p > 1) return -1;
        int a = pending[p];
        pending[p] = -1;
        return a;
    }
}
