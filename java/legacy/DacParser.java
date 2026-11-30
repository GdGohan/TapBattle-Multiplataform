package com.zue.gd.util.legacy;

import com.gdgohan.tapbattle.apk.Utility;

import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.util.regex.Matcher;
import java.util.regex.Pattern;

/**
 * Parser do dump textual gerado pelo DacDumper.
 * Estilo "state machine", igual ao parser do seu amigo:
 *
 * - Apenas UM loop lendo linha por linha.
 * - Mantém contexto: currentAno / currentMpt / inOpt / inRaz.
 * - NÃO depende de "}" ou "}," para fechar blocos.
 *   Um bloco acaba quando outro começa ($ANO_, $MPT_, etc.).
 *
 * Só preenche AnoInstance / MptInstance; quem monta o binário é o writer.
 */
public final class DacParser {

    private final BufferedReader br;
    private final DacRebuilder rebuilder;
    private String line;

    // estado atual
    private AnoInstance currentAno;
    private MptInstance currentMpt;

    // estados de subblocos (apenas para OPT / RAZ multi-linha)
    private boolean inOpt;
    private boolean inRaz;

    public DacParser(InputStream is, int anoCount) {
        this.br = new BufferedReader(new InputStreamReader(is));
        this.rebuilder = new DacRebuilder(anoCount);
    }

    /** Retorna o DacRebuilder com todas as instâncias prontas para o writer */
    public DacRebuilder parse() throws IOException {
        currentAno = null;
        currentMpt = null;
        inOpt = false;
        inRaz = false;

        while (readLine()) {
            String t = line.trim();
            if (t.length() == 0) continue;

            // ignora linhas só com chaves/virgulas
            if (t.equals("}") || t.equals("},") || t.equals("{") || t.equals("{,")) {
                continue;
            }

            /* ===================== ANO ===================== */

            if (t.startsWith("$ANO_")) {
                handleAnoHeader(t);
                // novo ANO encerra qualquer contexto anterior
                currentMpt = null;
                inOpt = false;
                inRaz = false;
                continue;
            }

            if (currentAno == null) {
                // tudo antes de um $ANO_ é irrelevante
                continue;
            }

            if (t.contains("$PRIO:")) {
                handlePrio(t);
                continue;
            }

            if (t.startsWith("$LNKS:{")) {
                // apenas marcador; os dados reais vêm em $LINK_
                continue;
            }

            if (t.startsWith("$LINK_")) {
                handleLink(t);
                continue;
            }

            /* ===================== MPT ===================== */

            if (t.startsWith("$MPTS:{")) {
                // só organiza; o que importa são as linhas $MPT_
                continue;
            }

            if (t.startsWith("$MPT_")) {
                handleMptHeader(t);
                // novo MPT encerra OPT/RAZ anteriores
                inOpt = false;
                inRaz = false;
                continue;
            }

            if (currentMpt == null) {
                // estamos dentro de um ANO, mas ainda não começou nenhum MPT
                continue;
            }

            /* ===================== CAMPOS DO MPT ===================== */

            // TIME
            if (t.contains("$TIME:")) {
                int v = extractAfter(t, "$TIME:");
                currentMpt.setTime(v);
            }

            // IMG
            if (t.contains("$IMG:")) {
                int v = extractAfter(t, "$IMG:");
                currentMpt.setImg(v);
            }

            // MID
            if (t.contains("$MID:[")) {
                handleMid(t);
            }

            // WACTFLAG
            if (t.contains("$WACTFLAG:")) {
                int v = extractAfter(t, "$WACTFLAG:");
                currentMpt.setWactFlag(v);
            }

            // SE
            if (t.contains("$SE:")) {
                int v = extractAfter(t, "$SE:");
                currentMpt.setSe(v);
            }

            /* ===================== MOVE ===================== */
            // $MOVE:{ é só um marcador, não precisamos de estado;
            // basta reagir a XSPEED/YSPEED/XACCEL/YACCEL em qualquer linha.

            if (t.contains("$XSPEED:")) {
                int v = extractAfter(t, "$XSPEED:");
                currentMpt.setMoveXSpeed(v);
            }

            if (t.contains("$YSPEED:")) {
                int v = extractAfter(t, "$YSPEED:");
                currentMpt.setMoveYSpeed(v);
            }

            if (t.contains("$XACCEL:")) {
                int v = extractAfter(t, "$XACCEL:");
                currentMpt.setMoveXAccel(v);
            }

            if (t.contains("$YACCEL:")) {
                int v = extractAfter(t, "$YACCEL:");
                currentMpt.setMoveYAccel(v);
            }

            /* ===================== HITS ===================== */
            // $HITS:{ é só um marcador; os dados vêm em $HT_x

            if (t.startsWith("$HT_")) {
                handleHit(t);
            }

            /* ===================== OPT ===================== */

            if (t.contains("$OPT:{")) {
                inOpt = true;
                handleOptLine(t);
            } else if (inOpt && (t.contains("$FLAG:") || t.contains("B["))) {
                // linhas subsequentes ainda pertencem ao mesmo OPT
                handleOptLine(t);
            }

            /* ===================== RAZ ===================== */

            if (t.contains("$RAZ:{")) {
                inRaz = true;
                handleRazLine(t);
            } else if (inRaz &&
                    (t.contains("$ROT:") || t.contains("$ALPHA:")
                            || t.contains("$XZOOM:") || t.contains("$YZOOM:"))) {
                handleRazLine(t);
            }

            // qualquer outra coisa é ignorada
        }

        return rebuilder;
    }

    /* ======================================================
       Helpers básicos
    ====================================================== */

    private boolean readLine() throws IOException {
        line = br.readLine();
        return (line != null);
    }

    /** Extrai o PRIMEIRO inteiro encontrado na string (ex: "$PRIO: 3," → 3) */
    private int extractInt(String s) {
        if (s == null) return 0;
        int n = s.length();
        int i = 0;

        // achar início do número (primeiro dígito ou '-')
        while (i < n) {
            char c = s.charAt(i);
            if ((c >= '0' && c <= '9') || c == '-') break;
            i++;
        }
        if (i >= n) return 0;

        int start = i;
        i++; // já passou pelo primeiro caractere (dígito ou '-')

        while (i < n) {
            char c = s.charAt(i);
            if (c < '0' || c > '9') break;
            i++;
        }

        String num = s.substring(start, i);
        try {
            return Integer.parseInt(num);
        } catch (Exception e) {
            return 0;
        }
    }

    /**
     * Extrai um inteiro logo após uma tag, ex:
     *   extractAfter("$PRIO: 3, $OUTRO", "$PRIO:") -> 3
     */
    private int extractAfter(String s, String tag) {
        int p = s.indexOf(tag);
        if (p < 0) return 0;

        p += tag.length();
        int n = s.length();

        // pular espaços
        while (p < n && Character.isWhitespace(s.charAt(p))) p++;

        // ler possível sinal
        StringBuilder sb = new StringBuilder();
        if (p < n && (s.charAt(p) == '-' || s.charAt(p) == '+')) {
            sb.append(s.charAt(p));
            p++;
        }

        // ler dígitos
        while (p < n) {
            char c = s.charAt(p);
            if (c >= '0' && c <= '9') {
                sb.append(c);
                p++;
            } else {
                break;
            }
        }

        if (sb.length() == 0) return 0;

        try {
            return Integer.parseInt(sb.toString());
        } catch (Exception e) {
            return 0;
        }
    }

    /* ======================================================
       Handlers de linha (estilo parser do amigo)
    ====================================================== */

    private void handleAnoHeader(String t) {
        Matcher mAno = Pattern.compile("\\$ANO_\\s*([0-9]+)").matcher(t);
        if (!mAno.find()) return;

        int anoIndex = Integer.parseInt(mAno.group(1));
        currentAno = rebuilder.getAno(anoIndex);
        currentAno.used = true;

    }

    private void handlePrio(String t) {
        int v = extractAfter(t, "$PRIO:");
        try {
            currentAno.setPriority(v);
        } catch (Exception e) {
        }
    }

    private void handleLink(String t) {
        if (currentAno == null) return;

        int bx   = extractAfter(t, "$BX:");
        int by   = extractAfter(t, "$BY:");
        int flag = extractAfter(t, "$FLAG:");
        int ano12 = extractAfter(t, "$ANO:");

        try {
            currentAno.addLink(bx, by, flag, ano12);
        } catch (Exception e) {
        }
    }

    private void handleMptHeader(String t) {
        if (currentAno == null) return;

        Matcher m = Pattern.compile("\\$MPT_\\s*([0-9]+)").matcher(t);
        if (!m.find()) return;

        int idx = Integer.parseInt(m.group(1));
        currentMpt = currentAno.getOrCreateMpt(idx);
    }

    private void handleMid(String t) {
        if (currentMpt == null) return;

        int start = t.indexOf("$MID:[");
        if (start < 0) return;
        start += "$MID:[".length();

        int end = t.indexOf(']', start);
        if (end <= start) return;

        String inside = t.substring(start, end).replace(" ", "");
        String[] parts = inside.split(",");
        if (parts.length < 2) return;

        try {
            int x = Integer.parseInt(parts[0]);
            int y = Integer.parseInt(parts[1]);
            currentMpt.setMid(x, y);
        } catch (Exception ignored) {
        }
    }

    private void handleHit(String t) {
        if (currentMpt == null) return;

        int flagBase = extractAfter(t, "$FLAG:");

        int posCoords = t.indexOf("$COORDS:");
        if (posCoords < 0) return;

        int b1 = t.indexOf('[', posCoords);
        int b2 = t.indexOf(']', b1 + 1);
        if (b1 < 0 || b2 < 0) return;

        String inside = t.substring(b1 + 1, b2).replace(" ", "");
        String[] parts = inside.split(",");
        if (parts.length < 4) return;

        int x, y, w, h;
        try {
            x = Integer.parseInt(parts[0]);
            y = Integer.parseInt(parts[1]);
            w = Integer.parseInt(parts[2]);
            h = Integer.parseInt(parts[3]);
        } catch (Exception e) {
            return;
        }

        boolean longMode = false;
        if (x < -128 || x > 127) longMode = true;
        if (y < -128 || y > 127) longMode = true;
        if (w < 0   || w > 255) longMode = true;
        if (h < 0   || h > 255) longMode = true;

        currentMpt.addHit(flagBase, x, y, w, h, longMode);
    }

    private void handleOptLine(String t) {
        if (currentMpt == null) return;

        int flag = currentMpt.opt.used ? currentMpt.opt.flag : 0;
        int[] data = new int[4];
        if (currentMpt.opt.used) {
            data[0] = currentMpt.opt.data[0];
            data[1] = currentMpt.opt.data[1];
            data[2] = currentMpt.opt.data[2];
            data[3] = currentMpt.opt.data[3];
        }

        if (t.contains("$FLAG")) {
            flag = extractAfter(t, "$FLAG:");
        }

        int b1 = t.indexOf("B[");
        if (b1 >= 0) {
            int b2 = t.indexOf(']', b1 + 2);
            if (b2 > b1) {
                String inside = t.substring(b1 + 2, b2).replace(" ", "");
                String[] parts = inside.split(",");
                for (int i = 0; i < 4 && i < parts.length; i++) {
                    try {
                        data[i] = Integer.parseInt(parts[i]);
                    } catch (Exception ignored) {
                    }
                }
            }
        }

        currentMpt.setOpt(flag, data[0], data[1], data[2], data[3]);
    }

    private void handleRazLine(String t) {
        if (currentMpt == null) return;

        // valores atuais ou defaults como no parser original
        int rot   = currentMpt.raz.used ? currentMpt.raz.rot   : 0;
        int alpha = currentMpt.raz.used ? currentMpt.raz.alpha : 256;
        int xz    = currentMpt.raz.used ? currentMpt.raz.xzoom : 100;
        int yz    = currentMpt.raz.used ? currentMpt.raz.yzoom : 100;

        if (t.contains("$ROT:")) {
            rot = extractAfter(t, "$ROT:");
        }
        if (t.contains("$ALPHA:")) {
            alpha = extractAfter(t, "$ALPHA:");
        }
        if (t.contains("$XZOOM:")) {
            xz = extractAfter(t, "$XZOOM:");
        }
        if (t.contains("$YZOOM:")) {
            yz = extractAfter(t, "$YZOOM:");
        }

        currentMpt.setRaz(rot, alpha, xz, yz);
    }
}