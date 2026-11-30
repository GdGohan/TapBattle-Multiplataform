package com.gdgohan.tapbattle.apk;

import java.util.ArrayList;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Diálogos do Story durante a luta, disparados por gatilhos definidos no StoryMode.ini.
 *
 * Em qualquer frame do episódio (ex.: o frame da luta, com player=/cpu=/back=) use uma ou mais linhas:
 *
 *   trigger=<condição> | <frame>[-<frame>]
 *
 * Condições (sem espaços obrigatórios; cada gatilho dispara 1 vez por luta):
 *   time>=20            segundos decorridos no relógio da luta (60 - relógio atual)
 *   life:cpu<=50        vida do adversário (CPU) em % da barra no início do round   (cpu | player)
 *   life:player<=30     vida do jogador em %
 *   hit:player>=10      golpes acertados pelo jogador na luta
 *   hit:cpu>=5          golpes acertados pelo CPU
 *   (operadores: >= <= > <; padrão: time >=, life <=, hit >=; quem: life=cpu, hit=player)
 *
 * <frame>: número do frame no StoryMode.ini (1 = primeiro [N] do personagem). "6" mostra o frame 6;
 * "6-8" mostra os frames 6, 7 e 8 em sequência. Os frames usam frame=, charframe=, dialog=, charaudio=, music= normalmente.
 * Dica: deixe esses frames FORA do intervalo do episódio (story_start..story_end) para não aparecerem como diálogo normal.
 *
 * Exemplo:
 *   [3]                         ; frame da luta
 *   player=0
 *   cpu=1
 *   trigger=time>=15 | 10
 *   trigger=life:cpu<=50 | 11-12
 *   trigger=hit:player>=8 | 13
 */
public final class StoryBattle {

    private StoryBattle() {
    }

    public static volatile boolean armed = false;

    private static final int TIME = 0, LIFE = 1, HIT = 2;
    private static final int GE = 0, LE = 1, GT = 2, LT = 3;

    private static final class Trig {
        int type, op, value, start, count;
        boolean cpu;
        boolean fired;
    }

    private static final ArrayList<Trig> trigs = new ArrayList<Trig>();
    private static final Pattern COND = Pattern.compile("^(time|life|hit)(?::(player|cpu))?(<=|>=|<|>)?:?(\\d+)$");
    private static final int[] startLife = {1, 1};
    private static final int[] hits = {0, 0};
    private static final int[] lastCombo = {0, 0};
    private static int timerStart = 60;

    private static Trig parse(String raw) {
        try {
            String[] p = raw.split("\\|", 2);
            if (p.length < 2) return null;
            Matcher m = COND.matcher(p[0].trim().toLowerCase().replaceAll("\\s+", ""));
            if (!m.matches()) return null;
            Trig t = new Trig();
            String kind = m.group(1);
            t.type = kind.equals("time") ? TIME : (kind.equals("life") ? LIFE : HIT);
            String who = m.group(2);
            t.cpu = who != null ? who.equals("cpu") : t.type == LIFE;
            String op = m.group(3);
            if (op == null) t.op = t.type == LIFE ? LE : GE;
            else t.op = op.equals(">=") ? GE : (op.equals("<=") ? LE : (op.equals(">") ? GT : LT));
            t.value = Integer.parseInt(m.group(4));
            String fr = p[1].trim().replaceAll("\\s+", "");
            int dash = fr.indexOf('-');
            if (dash > 0) {
                t.start = Integer.parseInt(fr.substring(0, dash));
                t.count = Math.max(1, Integer.parseInt(fr.substring(dash + 1)) - t.start + 1);
            } else {
                t.start = Integer.parseInt(fr);
                t.count = 1;
            }
            return t;
        } catch (RuntimeException e) {
            return null;
        }
    }

    private static boolean cmp(int a, int op, int b) {
        switch (op) {
            case GE:
                return a >= b;
            case LE:
                return a <= b;
            case GT:
                return a > b;
            default:
                return a < b;
        }
    }

    /** Chamar depois do StoryMode.loadScript(): lê os trigger= do episódio escolhido. */
    public static void arm() {
        trigs.clear();
        for (String raw : StoryMode.collectTriggers()) {
            Trig t = parse(raw);
            if (t != null) trigs.add(t);
        }
        hits[0] = hits[1] = 0;
        armed = !trigs.isEmpty();
    }

    public static void disarm() {
        armed = false;
        trigs.clear();
    }

    /** Início de cada round (estado 728): fixa a vida inicial, o relógio e o contador de combo. */
    public static void roundStart(int[] life, int[] combo, int timer) {
        for (int i = 0; i < 2; i++) {
            startLife[i] = Math.max(1, life[i]);
            lastCombo[i] = combo[i];
        }
        timerStart = timer;
    }

    /** Chamar todo frame de luta. Retorna true se um diálogo foi aberto (o jogo deve esperar StoryMode.pauseGame). */
    public static boolean tick(int[] life, int[] combo, int timer, int playerNo) {
        if (!armed || life[0] <= 0 || life[1] <= 0 || timer <= 0) return false;
        for (int i = 0; i < 2; i++) {
            if (combo[i] > lastCombo[i]) hits[i] += combo[i] - lastCombo[i];
            lastCombo[i] = combo[i];
        }
        int pl = playerNo & 1, cp = 1 - pl;
        for (Trig t : trigs) {
            if (t.fired) continue;
            int who = t.cpu ? cp : pl;
            boolean ok;
            if (t.type == TIME) ok = cmp(timerStart - timer, t.op, t.value);
            else if (t.type == LIFE) ok = cmp(life[who] * 100 / startLife[who], t.op, t.value);
            else ok = cmp(hits[who], t.op, t.value);
            if (ok) {
                t.fired = true;
                if (StoryMode.showBattleDialog(t.start, t.count)) return true;
            }
        }
        return false;
    }
}
