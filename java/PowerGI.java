package com.gdgohan.tapbattle.apk;

import android.util.Log;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.util.ArrayList;
import java.util.Locale;

/**
 * Gradual Increase (GI): o personagem fica mais forte/resistente conforme apanha, estilo Saitama.
 *
 * Config/Power.dac (um bloco por personagem; o bloco comeca em "Gradual increase" e vai ate o proximo; "//" comenta):
 *
 *   Gradual increase=char13
 *   Type=EnemyPower
 *   Change=Life,Strength,Synchro
 *   Vulnerability (GI)=true
 *
 *   Gradual increase  personagem que ganha o efeito (char13, 13 ou "char 13"). Compara com o char em uso (FormCache.curChar).
 *   Type              EnemyPower = cresce com o poder do inimigo (o dano que ele causa, em % da barra de vida do personagem).
 *   Change            o que cresce, separado por virgula: Life (resistencia: divide o dano recebido), Strength (ataque),
 *                     Synchro (ganho da barra de synchro). Omitido ou "All" = os tres.
 *   Vulnerability (GI) true/false ou um numero (true = 0.5). Golpe MAIOR que o maior que ele ja se adaptou causa dano extra
 *                     (ate +valor*100% quando o golpe e >= 2x o anterior), antes de ele se adaptar e ficar mais forte.
 *
 *   Opcionais (valores padrao entre parenteses):
 *   Rate   (2.0)  velocidade do crescimento. A cada golpe: multiplicador *= 1 + Rate * (golpe em % da vida / 100)  (exponencial)
 *   Max    (5.0)  multiplicador maximo
 *   Adapt  (0.5)  0..1: quanto da diferenca ate o golpe novo ele "aprende" por golpe (1 = adapta na hora, 0 = nunca)
 *
 * O crescimento vale durante a partida inteira (todos os rounds) e zera quando uma nova partida comeca.
 */
public final class PowerGI {

    private PowerGI() {
    }

    private static final class Rule {
        int ch = -1;
        boolean life = true, str = true, syn = true;
        float vuln = 0f;
        float rate = 2f, max = 5f, adapt = 0.5f;
        boolean valid = true;
    }

    public static volatile boolean armed = false;
    /** true enquanto o dano e auto-infligido (SelfDamage): nao conta como golpe do inimigo. */
    public static volatile boolean selfDmg = false;

    private static final ArrayList<Rule> rules = new ArrayList<Rule>();
    private static long stamp = Long.MIN_VALUE;

    private static final float[] mult = {1f, 1f};
    private static final float[] peak = {0f, 0f};

    private static String norm(String s) {
        StringBuilder b = new StringBuilder();
        s = s.toLowerCase(Locale.ROOT);
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c >= 'a' && c <= 'z') b.append(c);
        }
        return b.toString();
    }

    private static int digits(String s) {
        StringBuilder b = new StringBuilder();
        for (int i = 0; i < s.length(); i++) {
            char c = s.charAt(i);
            if (c >= '0' && c <= '9') b.append(c);
        }
        if (b.length() == 0) throw new NumberFormatException(s);
        return Integer.parseInt(b.toString());
    }

    private static void load() {
        File f = AndroidData.getFile(Utility.activ, "Config/Power.dac");
        long m = f.isFile() ? f.lastModified() : -1L;
        if (m == stamp) return;
        stamp = m;
        rules.clear();
        if (m == -1L) return;
        BufferedReader br = null;
        try {
            br = new BufferedReader(new FileReader(f));
            String line;
            Rule cur = null;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.length() == 0 || line.startsWith("//") || line.startsWith(";") || line.startsWith("#")) continue;
                int eq = line.indexOf('=');
                if (eq <= 0) continue;
                String k = norm(line.substring(0, eq));
                String v = line.substring(eq + 1).trim();
                try {
                    if (k.equals("gradualincrease")) {
                        cur = new Rule();
                        cur.ch = digits(v);
                        rules.add(cur);
                    } else if (cur == null) {
                        continue;
                    } else if (k.equals("type")) {
                        if (!norm(v).equals("enemypower")) {
                            Log.w("PowerGI", "Type desconhecido (use EnemyPower): " + line);
                            cur.valid = false;
                        }
                    } else if (k.equals("change")) {
                        cur.life = cur.str = cur.syn = false;
                        String[] parts = v.split(",");
                        for (int i = 0; i < parts.length; i++) {
                            String t = norm(parts[i]);
                            if (t.equals("all")) cur.life = cur.str = cur.syn = true;
                            else if (t.equals("life")) cur.life = true;
                            else if (t.equals("strength")) cur.str = true;
                            else if (t.equals("synchro")) cur.syn = true;
                            else Log.w("PowerGI", "Change desconhecido: " + parts[i].trim());
                        }
                    } else if (k.equals("vulnerabilitygi") || k.equals("vulnerability")) {
                        String t = v.toLowerCase(Locale.ROOT);
                        if (t.equals("true") || t.equals("on") || t.equals("yes")) cur.vuln = 0.5f;
                        else if (t.equals("false") || t.equals("off") || t.equals("no")) cur.vuln = 0f;
                        else cur.vuln = Math.max(0f, Float.parseFloat(v));
                    } else if (k.equals("rate")) {
                        cur.rate = Math.max(0f, Float.parseFloat(v));
                    } else if (k.equals("max")) {
                        cur.max = Math.max(1f, Float.parseFloat(v));
                    } else if (k.equals("adapt")) {
                        cur.adapt = Math.min(1f, Math.max(0f, Float.parseFloat(v)));
                    }
                } catch (RuntimeException e) {
                    Log.w("PowerGI", "linha invalida ignorada: " + line);
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        } finally {
            if (br != null) try { br.close(); } catch (Exception ignored) {}
        }
    }

    /** Inicio de cada round. round == 0 e o primeiro round da partida: zera o crescimento. */
    public static void roundStart(int round) {
        load();
        if (round == 0) reset();
        armed = !rules.isEmpty();
    }

    public static void disarm() {
        armed = false;
        selfDmg = false;
        reset();
    }

    private static void reset() {
        mult[0] = mult[1] = 1f;
        peak[0] = peak[1] = 0f;
    }

    private static Rule ruleFor(int p) {
        if (!armed || p < 0 || p > 1) return null;
        int ch = FormCache.curChar(p + 3);
        for (int i = 0; i < rules.size(); i++) {
            Rule r = rules.get(i);
            if (r.valid && r.ch == ch) return r;
        }
        return null;
    }

    /** Ataque do jogador p (usado no calculo do dano que ele causa). */
    public static int attack(int p, int atk) {
        Rule r = ruleFor(p);
        if (r == null || !r.str) return atk;
        return (int) (atk * mult[p]);
    }

    /** Ganho de synchro do jogador p. */
    public static int synchro(int p, int amount) {
        Rule r = ruleFor(p);
        if (r == null || !r.syn) return amount;
        return (int) (amount * mult[p]);
    }

    /**
     * Golpe do inimigo no jogador "victim" com dano dmg (maxLife = vida maxima dele). Devolve o dano que realmente entra.
     * Ordem: vulnerabilidade (golpe maior que o ja visto) -> resistencia atual -> so entao cresce (vale a partir do proximo golpe).
     */
    public static int onDamage(int victim, int dmg, int maxLife) {
        if (selfDmg || dmg <= 0 || maxLife <= 0) return dmg;
        Rule r = ruleFor(victim);
        if (r == null) return dmg;
        float hit = dmg * 100f / maxLife; // poder do inimigo, em % da barra de vida
        float d = dmg;
        if (r.vuln > 0f && peak[victim] > 0f && hit > peak[victim]) {
            float over = (hit - peak[victim]) / peak[victim];
            if (over > 1f) over = 1f;
            d = d * (1f + r.vuln * over);
        }
        if (r.life) d = d / mult[victim];
        float nm = mult[victim] * (1f + r.rate * hit / 100f);
        mult[victim] = nm > r.max ? r.max : nm;
        if (peak[victim] <= 0f) peak[victim] = hit;
        else if (hit > peak[victim]) peak[victim] += (hit - peak[victim]) * r.adapt;
        int out = (int) d;
        return out < 1 ? 1 : out;
    }
}
