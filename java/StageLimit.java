package com.gdgohan.tapbattle.apk;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.FileWriter;
import java.util.ArrayList;
import java.util.Locale;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Stage limit: a parede na borda do cenário. Golpes sofridos com o lutador encostado na borda da tela
 * desgastam a parede; ao quebrar, o jogo avança os frames dos sprites de fundo (back spr) e toca um SE.
 *
 * Config/StageLimit.dac (uma parede por linha, "//" comenta):
 *   WALL BACK:-1 SIDE:both HP:30 DMG:100 EDGE:40 TILE:-1 STEP:1 MAX:1 SE:-1
 *
 *   BACK  cenário (iBackNo2; mesmo número do BackDestruction.dac). -1 = qualquer
 *   SIDE  left | right | both : borda que conta
 *   HP    vida da parede, em % da barra de vida do lutador atingido (30 = quebra após golpes que somem 30% de uma barra)
 *   DMG   % do dano que vira desgaste da parede (100 = todo)
 *   EDGE  px da borda da tela que contam como "encostado na parede"
 *   TILE  qual bloco de 512px do fundo avança (-1 = todos)
 *   STEP  quantos frames do sprite de fundo avançar a cada quebra
 *   MAX   quantas vezes a parede quebra por round (cada quebra avança STEP frames)
 *   SE    efeito sonoro ao quebrar (-1 = nenhum)
 */
public final class StageLimit {

    private StageLimit() {
    }

    public static final class Wall {
        public int back = -1, side = 2, hp = 30, dmg = 100, edge = 40, tile = -1, step = 1, max = 1, se = -1;
        int curHp;
        int breaks;
    }

    public static volatile boolean armed = false;

    private static final ArrayList<Wall> all = new ArrayList<Wall>();
    private static final ArrayList<Wall> active = new ArrayList<Wall>();
    private static long stamp = Long.MIN_VALUE;
    private static final int[] prev = {-1, -1};
    private static final int[] maxLife = {1, 1};
    private static final Pattern KV = Pattern.compile("([A-Za-z]+):\\s*(-?\\d+|left|right|both)", Pattern.CASE_INSENSITIVE);

    private static void load() {
        File f = Utility.getFile("Config/StageLimit.dac");
        if (!f.isFile()) {
            try {
                if (f.getParentFile() != null) f.getParentFile().mkdirs();
                FileWriter w = new FileWriter(f);
                w.write("// Stage limit: parede na borda do cenario. Tire o // da linha abaixo para ativar.\n"
                        + "// WALL BACK:-1 SIDE:both HP:30 DMG:100 EDGE:40 TILE:-1 STEP:1 MAX:1 SE:-1\n"
                        + "// BACK cenario (-1 = qualquer) | SIDE left/right/both | HP % da barra de vida | EDGE px da borda\n"
                        + "// TILE bloco de 512px (-1 = todos) | STEP frames de fundo a avancar | MAX quebras por round | SE efeito sonoro\n");
                w.close();
            } catch (Exception ignored) {
            }
        }
        long m = f.isFile() ? f.lastModified() : -1L;
        if (m == stamp) return;
        stamp = m;
        all.clear();
        if (m == -1L) return;
        try {
            BufferedReader br = new BufferedReader(new FileReader(f));
            try {
                String line;
                while ((line = br.readLine()) != null) {
                    line = line.trim();
                    if (line.length() == 0 || line.startsWith("//") || line.startsWith(";") || line.startsWith("#")) continue;
                    if (!line.toUpperCase(Locale.ROOT).startsWith("WALL")) continue;
                    Wall w = new Wall();
                    Matcher mt = KV.matcher(line);
                    while (mt.find()) {
                        String k = mt.group(1).toLowerCase(Locale.ROOT), v = mt.group(2).toLowerCase(Locale.ROOT);
                        try {
                            if (k.equals("side")) w.side = v.equals("left") ? 0 : (v.equals("right") ? 1 : 2);
                            else if (k.equals("back")) w.back = Integer.parseInt(v);
                            else if (k.equals("hp")) w.hp = Math.max(1, Integer.parseInt(v));
                            else if (k.equals("dmg")) w.dmg = Math.max(0, Integer.parseInt(v));
                            else if (k.equals("edge")) w.edge = Math.max(1, Integer.parseInt(v));
                            else if (k.equals("tile")) w.tile = Integer.parseInt(v);
                            else if (k.equals("step")) w.step = Math.max(1, Integer.parseInt(v));
                            else if (k.equals("max")) w.max = Math.max(1, Integer.parseInt(v));
                            else if (k.equals("se")) w.se = Integer.parseInt(v);
                        } catch (NumberFormatException ignored) {
                        }
                    }
                    all.add(w);
                }
            } finally {
                br.close();
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    /** Início de cada round: escolhe as paredes do cenário atual e zera o desgaste. */
    public static void roundStart(int backNo, int[] life) {
        load();
        active.clear();
        for (Wall w : all) {
            if (w.back == -1 || w.back == backNo) {
                w.curHp = w.hp;
                w.breaks = 0;
                active.add(w);
            }
        }
        for (int i = 0; i < 2; i++) {
            prev[i] = life[i];
            maxLife[i] = Math.max(1, life[i]);
        }
        armed = !active.isEmpty();
    }

    public static void disarm() {
        armed = false;
        active.clear();
    }

    /** Todo frame de luta. Retorna a parede que quebrou neste frame (ou null). */
    public static Wall tick(int[] life, int[] playerX, int backX) {
        if (!armed) return null;
        Wall broken = null;
        for (int p = 0; p < 2; p++) {
            int dmg = prev[p] - life[p];
            prev[p] = life[p];
            if (dmg <= 0) continue;
            int sx = (playerX[p] - backX) >> 16;     // x do lutador na tela (0..480)
            for (Wall w : active) {
                if (w.breaks >= w.max) continue;
                boolean left = sx <= w.edge, right = sx >= 480 - w.edge;
                if (!((w.side == 0 && left) || (w.side == 1 && right) || (w.side == 2 && (left || right)))) continue;
                w.curHp -= (dmg * 100 / maxLife[p]) * w.dmg / 100;
                if (w.curHp <= 0) {
                    w.breaks++;
                    w.curHp = w.hp;
                    if (broken == null) broken = w;
                }
            }
        }
        return broken;
    }
}
