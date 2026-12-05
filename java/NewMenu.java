package com.gdgohan.tapbattle.apk;

import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.Paint;
import android.graphics.Typeface;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileWriter;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.IdentityHashMap;
import java.util.HashSet;
import java.util.List;
import javax.microedition.khronos.opengles.GL10;

/**
 * Novo menu de selecao de personagem (substitui o Icons.dac, que fica opcional).
 *
 * Config/NewMenu.dac            -> opcoes (UseMenu=true liga o menu)
 * Config/select/select.ini      -> posicao dos slots (gerado pelo editor_layout_selecao.html)
 * Config/select/base.png        -> fundo de base desenhado atras de cada icone
 * Config/select/selected.png    -> (opcional) overlay do personagem atual
 * Store/charNN.png              -> icone do personagem (NN = id com 2 digitos), o mesmo da loja
 *
 * Config/select/elements.ini   -> (opcional) demais elementos da tela: fundo, titulo, contador, nome,
 *                                  retrato grande, sprite de pe, botoes (setas/sair/confirmar), molduras.
 *                                  Formato e exemplos em elements.example.ini.
 *                                  type=panel NAO carrega textura: reposiciona/escala/esconde um panel ORIGINAL
 *                                  do jogo (contador, nome, setas, retrato...), identificado por ref= ou group/actor/act.
 *                                  link=N / lano=N (ou ref=bg.bar.lN): em vez do panel inteiro, mexe so no FILHO (LNK) N do
 *                                  panel (indice LINK_N do .dac) ou nos filhos cujo $ANO e N. So dx/dy, z e visible valem para LNK.
 *                                  type=image tambem aceita: repeat=x|y|xy (repete o png em tamanho natural dentro de w x h),
 *                                  scrollx=/scrolly= (px por segundo; rola em loop, a emenda fica entre as pontas do png),
 *                                  parax=/paray= (px por personagem selecionado, suavizado) e startx=/starty= (fase inicial).
 *                                  z=N (tambem prio=/order=): ordem de camada do panel (e dos filhos). N soma na chave de ordenacao
 *                                  do jogo (prio - $PRIO); maior = mais na frente. Os grupos distam 10 (bg 24576, retrato 24586,
 *                                  pose 24596, jogador 24616, hud 24626): z=11 passa por cima do proximo grupo.
 *                                  prio=N em type=image/text/portrait/button: chave ABSOLUTA; o elemento e desenhado NO MEIO dos objetos
 *                                  do jogo (na frente dos de chave <= N, atras dos de chave maior). Sem prio=, vale layer=back|front.
 *                                  scangroups=true grava em groups.txt a chave (prio) de cada objeto visto.
 *                                  type=ano (pac=, ano=, x=, y=, prio=, group=): cria um objeto NOVO do jogo (PAC + $ANO do .dac) sem
 *                                  depender de nenhum panel/LNK existente; some ao sair da selecao.
 *                                  Setas: type=panel com ref=bg.arrow_left/right faz o TOQUE seguir a posicao/escala exata da seta
 *                                  (pad= aumenta a area; visible=false tira o toque). Sem panel de seta, vale a zona padrao.
 *                                  [options] fallback=light|dark: caixa de reserva dos slots sem base.png (padrao light = clareia).
 *
 * Coordenadas: o .ini usa pixels da area width x height; ela e posicionada na tela logica
 * 480x320 em (AREAX, AREAY). Cada pagina repete o layout; os personagens desbloqueados
 * entram na ordem do TCBManajer.newMenuOrder (1..N na pagina 1, N+1..2N na pagina 2...).
 */
public final class NewMenu {

    private static final String CONFIG = "Config/NewMenu.dac";
    private static final long REFRESH_MS = 1000L;
    private static final int MAX_LOADS_PER_FRAME = 4;
    private static final long RETRY_MS = 3000L;

    // ---------------- configuracao (relida no maximo 1x por segundo) ----------------
    private static boolean useMenu = false;
    private static boolean persistent = false;
    private static boolean dump = false;
    private static boolean smooth = false;
    private static String layoutName = "select.ini";
    private static String baseName = "base.png";
    private static String selectedName = "selected.png";
    private static String elementsName = "";
    private static int areaX = Integer.MIN_VALUE; // MIN_VALUE = centralizar
    private static int areaY = Integer.MIN_VALUE;
    private static int padding = 0;

    private static volatile int[][] slots = new int[0][];
    private static int layoutW = 470;
    private static int layoutH = 240;

    private static volatile boolean texturesDirty = false;
    private static long lastCheck = 0L;
    private static long cfgStamp = -1L;
    private static long iniStamp = -1L;
    private static String iniKey = "";
    private static boolean behindSel = false;

    // ---------------- elementos extras (elements.ini) ----------------
    public static final int BTN_NONE = 0, BTN_PREV = 1, BTN_NEXT = 2, BTN_BACK = 3, BTN_CONFIRM = 4, BTN_STORE = 5;
    private static final int Q = 2; // texto e renderizado com o dobro da resolucao e reduzido (fica mais nitido)

    private static volatile Elem[] elems = new Elem[0];
    private static volatile int[] hideGroups = new int[0];
    private static volatile Elem[] panels = new Elem[0];
    private static volatile Elem[] linkPanels = new Elem[0]; // panels com link=/lano= (mexem so num filho LNK)
    private static volatile boolean optDefaultPads = true;   // false = remove as zonas de toque padrao (setas/confirmar)
    private static volatile boolean optDefaultBack = true;   // false = remove a zona de toque "voltar" do canto
    private static volatile boolean optHideOnConfirm = true; // esconde os grupos tambem na animacao de confirmar
    private static volatile boolean optFallbackDark = false; // false = caixa de reserva dos slots CLAREIA (padrao); true = escurece
    private static volatile boolean optScanGroups = false;   // grava os grupos de objetos vistos em Config/select/groups.txt
    private static volatile boolean hideNow = false;
    private static long elemStamp = -1L;
    private static String elemKey = "";
    private static final HashSet<Integer> seenGroups = new HashSet<Integer>();

    private static int btnPrevStatus = 0;
    private static boolean confirmFlag = false;

    private static volatile TCB tcb;
    private static volatile TCBManajer mgr;
    public static void bind(TCB t) { tcb = t; }
    public static void bindManager(TCBManajer m) { mgr = m; }

    // ---------------- texturas ----------------
    private static final class Entry {
        AndroidGLTexture tex;
        byte[] data;
        long retryAt;
        boolean missing; // arquivo inexistente (usa o desenho de reserva)

        void dispose(GL10 gl) {
            try {
                if (tex != null) tex.Dispose(gl);
            } catch (Throwable ignored) {
            }
            tex = null;
            data = null;
            retryAt = 0L;
            missing = false;
        }
    }

    // texturas descartadas fora da thread GL; liberadas no proximo draw()
    private static final ArrayList<AndroidGLTexture> graveyard = new ArrayList<AndroidGLTexture>();

    private static final HashMap<Integer, Entry> icons = new HashMap<Integer, Entry>();
    private static final Entry base = new Entry();
    private static final Entry selected = new Entry();

    private NewMenu() {}

    // =====================================================================
    // API usada pelo TCBManajer
    // =====================================================================

    /** UseMenu=true no NewMenu.dac (e fora do modo Dump). */
    public static boolean enabled() {
        refresh();
        return useMenu /*&& !dump*/;
    }

    public static boolean persistent() {
        refresh();
        return persistent;
    }

    /** Char (id) sob o toque, na pagina atual, ou -1. x,y = coordenadas logicas 480x320. */
    public static int hit(int x, int y) {
        if (!enabled()) return -1;
        final int[][] sl = slots;
        if (sl.length == 0) return -1;
        int count = TCBManajer.cstatusCount;
        final int[] map = buildMap(count);
        if (map == null) return -1;
        int page = currentPage(count, sl.length);
        int ox = originX(), oy = originY();
        for (int s = 0; s < sl.length; s++) {
            int pos = page * sl.length + s;
            if (pos >= count) break;
            int id = map[pos];
            if (id < 0) break;
            int[] r = sl[s];
            int sx = ox + r[0], sy = oy + r[1];
            if (x >= sx && x < sx + r[2] && y >= sy && y < sy + r[3]) return id;
        }
        return -1;
    }

    /** Chamado uma vez por frame no Draw(), depois dos objetos e antes do fade. */
    public static void draw(GlobalWork gw) {
        if (gw == null || gw.gl == null) return;
        if (!enabled()) return;
        trackTouch();
        drawSlots(gw);
        drawElements(gw, false);
    }

    /** Camada "back" dos elementos: chamado pelo TCBManajer ANTES de desenhar os objetos do jogo. */
    public static void drawBack(GlobalWork gw) {
        if (gw == null || gw.gl == null) return;
        if (!enabled()) return;
        drawElements(gw, true);
    }

    private static volatile boolean optScanGroupsNow = false;

    private static void drawSlots(GlobalWork gw) {
        if (!visible()) return;
        final int[][] sl = slots;
        if (sl.length == 0) return;
        int count = TCBManajer.cstatusCount;
        final int[] map = buildMap(count);
        if (map == null) return;

        GL10 gl = gw.gl;
        if (texturesDirty) {
            texturesDirty = false;
            clearTextures();
        }
        drainGraveyard(gl);
        Graphics2D g = Graphics2D.getInstance();
        int cur = tcb._work[0];
        int page = currentPage(count, sl.length);
        int ox = originX() + gw.iScreenDrawOffsetX;
        int oy = originY() + gw.iScreenDrawOffsetY;

        g.clearMatrix(gl);
        g.drawMode(gl, 0);
        g.setColorGl(gl, 255, 255, 255, 255);

        int[] loads = new int[]{0};
        long now = System.currentTimeMillis();
        for (int s = 0; s < sl.length; s++) {
            int pos = page * sl.length + s;
            if (pos >= count) break;
            int id = map[pos];
            if (id < 0) break;
            int[] r = sl[s];
            int x = ox + r[0], y = oy + r[1], w = r[2], h = r[3];

            // 1) fundo de base (Config/select/base.png)
            int baseId = textureOf(gl, base, selectDir() + baseName, loads, now);
            if (baseId != 0) {
                g.drawTexture(gl, baseId, x, y, w + 1, h + 1, 0f, 0f, 1f, 1f);
            } else if (base.missing) {
                // sem base.png: caixa translucida. Padrao = CLARA (clareia o fundo); fallback=dark no [options] volta a escurecer
                if (optFallbackDark) g.setColor(gl, 0, 0, 0, 120);
                else g.setColor(gl, 255, 255, 255, 90);
                g.drawFillRect(gl, x, y, w, h);
                g.setColorGl(gl, 255, 255, 255, 255);
            }
            
            if (behindSel) drawSel(id, cur, gl, loads, now, x, y, w + 1, h + 1);

            // 2) icone do Store (Store/charNN.png)
            Entry e = icons.get(id);
            if (e == null) {
                e = new Entry();
                icons.put(id, e);
            }
            int iconId = textureOf(gl, e, "Store/char" + Utility.InttoString(2, id) + ".png", loads, now);
            if (iconId != 0) {
                g.drawTexture(gl, iconId, x + padding, y + padding,
                        Math.max(1, w - padding * 2), Math.max(1, h - padding * 2), 0f, 0f, 1f, 1f);
            }

            // 3) destaque do personagem atual
            if (!behindSel) drawSel(id, cur, gl, loads, now, x, y, w + 1, h + 1);
        }

        g.clearMatrix(gl);
        g.drawMode(gl, 0);
    }
    
    public static void drawSel(int id, int cur, GL10 gl, int[] loads, long now, int x, int y, int w, int h) {
        Graphics2D g = Graphics2D.getInstance();
        if (id == cur) {
            int selId = textureOf(gl, selected, selectDir() + selectedName, loads, now);
            if (selId != 0) {
                g.drawTexture(gl, selId, x, y, w, h, 0f, 0f, 1f, 1f);
            } else if (selected.missing) {
                g.setColor(gl, 255, 220, 40, 255);
                g.drawFillRect(gl, x, y, w, 2);
                g.drawFillRect(gl, x, y + h - 2, w, 2);
                g.drawFillRect(gl, x, y, 2, h);
                g.drawFillRect(gl, x + w - 2, y, 2, h);
                g.setColorGl(gl, 255, 255, 255, 255);
            }
        }
    }

    /** Libera tudo (ex.: ao sair do jogo). As texturas sao recriadas sob demanda. */
    public static void release(GL10 gl) {
        for (Entry e : icons.values()) e.dispose(gl);
        icons.clear();
        base.dispose(gl);
        selected.dispose(gl);
        for (Elem e : elems) e.dispose(gl);
    }

    // =====================================================================
    // Elementos extras da tela de selecao (Config/select/elements.ini)
    // =====================================================================

    private static final int NONE = Integer.MIN_VALUE;

    private static final class Elem {
        String name = "";
        String type = "image";     // image | text | portrait | button
        String file = "";          // image/button: arquivo em Config/select/
        String dir = "";           // portrait: pasta em Config/select/ (charNN.png); vazio/ausente = Store/charNN.png
        String text = "";          // text: aceita {index} {total} {name} {level} {exp} {id} {page} {pages}
        String action = "";        // button: prev | next | back | confirm
        String layer = "front";    // back = atras dos objetos do jogo, front = na frente
        String align = "";         // left | center | right (vazio: texto = left, imagem = center)
        String valign = "";        // top | middle | bottom (vazio: texto = top, imagem = middle)
        String fit = "stretch";    // stretch | contain | cover
        String font = "";          // text: arquivo .ttf/.otf em Config/select/
        int x, y, w, h;
        int size = 16;
        int color = 0xFFFFFFFF;
        int outline = 0xFF000000;
        int outlineW = 0;
        int alpha = 255;
        int pad = 0;               // button: aumenta a area de toque em todos os lados
        boolean bold = true;

        // ---- estado de execucao (so a thread GL mexe) ----
        final Entry img = new Entry();
        Entry cur, prev;
        int curId = -1;
        AndroidGLTexture txt;
        String txtKey = "";
        int txtW, txtH, txtPad;
        int action_code = BTN_NONE;

        // ---- type=panel: reposiciona/escala um panel ORIGINAL do jogo (sem textura nova) ----
        String ref = "";            // nome do catalogo (ex.: hud.counter, bg.arrow_left, portrait)
        int group = -1;             // grupo do objeto (24576 fundo, 24586 retrato, 24596 pose, 24616 jogador, 24626 hud)
        int actor = -1;             // -1 = qualquer
        int act = -1;               // -1 = qualquer
        int atx = NONE;             // so casa objetos cuja ancora original tem esse x (numeros do hud)
        int aty = NONE;
        int link = -1;              // >= 0: casa so o filho LINK_n do panel (indice no .dac); -1 = o panel inteiro
        int lano = -1;              // >= 0: casa so os filhos cujo $ANO e esse numero
        int z = 0;                  // somado a chave de ordenacao (prio - $PRIO): maior = desenhado depois (na frente)
        // ---- prio= (imagem/texto/retrato/botao): ordem entre os objetos do jogo; type=ano: prioridade de desenho do objeto ----
        String prioRaw = "";
        boolean hasPrio;            // prio= informado
        int prioKey;                // chave absoluta (mesma escala de obj.prio - iActPrio do jogo)
        // ---- type=ano: objeto NOVO do jogo (pac + ano), criado sem depender de nenhum panel existente ----
        TCB anoTcb;
        int anoGroup, anoPac, anoAno;
        // ---- type=image: repeticao (tile) / rolagem / parallax ----
        String repeat = "";         // "", "x", "y" ou "xy": repete a imagem (tamanho natural) dentro da janela w x h
        float scrollx, scrolly;     // rolagem automatica em px/segundo (+ = direita/baixo); implica repetir naquele eixo
        float parax, paray;         // parallax: px de deslocamento por posicao de personagem selecionado (suavizado)
        float startx, starty;       // fase inicial em px (onde a emenda entre as pontas do png comeca)
        float parCur;               // posicao suavizada do parallax
        boolean parInit;
        int pdx, pdy;               // deslocamento somado
        int sx = 100, sy = 100;     // escala em %, a partir do ponto de ancoragem
        boolean hasX, hasY;         // x/y = posicao ABSOLUTA da ancora
        boolean pvisible = true;    // false = esconde so esse panel
        boolean noFallback;         // portrait com dir=: sem imagem propria, NAO cai no icone da loja (usado pelo fundo por personagem)

        void collect(List<AndroidGLTexture> out) {
            if (img.tex != null) out.add(img.tex);
            if (cur != null && cur.tex != null) out.add(cur.tex);
            if (prev != null && prev.tex != null) out.add(prev.tex);
            if (txt != null) out.add(txt);
            img.tex = null;
            img.data = null;
            img.retryAt = 0L;
            img.missing = false;
            cur = null;
            prev = null;
            curId = -1;
            txt = null;
            txtKey = "";
        }

        void dispose(GL10 gl) {
            ArrayList<AndroidGLTexture> l = new ArrayList<AndroidGLTexture>();
            collect(l);
            for (AndroidGLTexture t : l) {
                try {
                    t.Dispose(gl);
                } catch (Throwable ignored) {
                }
            }
        }
    }

    // ---------------- leitura do elements.ini ----------------

    private static void retire(Elem[] old) {
        synchronized (graveyard) {
            for (Elem e : old) e.collect(graveyard);
        }
        synchronized (staleAnos) {
            for (Elem e : old) if (e.anoTcb != null) staleAnos.add(e);
        }
    }

    private static int parseColor(String v, int def) {
        try {
            v = v.trim();
            if (v.startsWith("#")) return Color.parseColor(v);
            String[] p = v.split(",");
            if (p.length >= 3) {
                int r = Integer.parseInt(p[0].trim()), g = Integer.parseInt(p[1].trim()), b = Integer.parseInt(p[2].trim());
                int a = p.length >= 4 ? Integer.parseInt(p[3].trim()) : 255;
                return Color.argb(a & 255, r & 255, g & 255, b & 255);
            }
        } catch (Exception ignored) {
        }
        return def;
    }

    private static int[] parseGroups(String v) {
        ArrayList<Integer> out = new ArrayList<Integer>();
        for (String t : v.split(",")) {
            t = t.trim().toLowerCase();
            if (t.length() == 0) continue;
            if (t.equals("bg") || t.equals("fundo") || t.equals("background")) out.add(24576);
            else if (t.equals("portrait") || t.equals("retrato")) { out.add(24586); out.add(24606); }
            else if (t.equals("stand") || t.equals("pose")) out.add(24596);
            else if (t.equals("hud") || t.equals("info")) out.add(24626);
            else if (t.equals("player") || t.equals("p1")) out.add(24616);
            else if (t.equals("all") || t.equals("tudo")) { for (int g = 24576; g <= 24626; g += 10) out.add(g); }
            else {
                try {
                    out.add(Integer.parseInt(t));
                } catch (NumberFormatException ignored) {
                }
            }
        }
        int[] r = new int[out.size()];
        for (int i = 0; i < r.length; i++) r[i] = out.get(i);
        return r;
    }

    private static void applyKey(Elem e, String k, String v) {
        try {
            if (k.equals("type")) e.type = v.toLowerCase();
            else if (k.equals("file") || k.equals("image")) e.file = v;
            else if (k.equals("dir") || k.equals("folder")) e.dir = v.replace("\\", "/");
            else if (k.equals("text")) e.text = v;
            else if (k.equals("action")) e.action = v.toLowerCase();
            else if (k.equals("layer")) e.layer = v.toLowerCase();
            else if (k.equals("align")) e.align = v.toLowerCase();
            else if (k.equals("valign")) e.valign = v.toLowerCase();
            else if (k.equals("fit")) e.fit = v.toLowerCase();
            else if (k.equals("font")) e.font = v;
            else if (k.equals("x")) { e.x = Integer.parseInt(v); e.hasX = true; }
            else if (k.equals("y")) { e.y = Integer.parseInt(v); e.hasY = true; }
            else if (k.equals("ref")) e.ref = v.toLowerCase();
            else if (k.equals("group")) e.group = Integer.parseInt(v);
            else if (k.equals("actor")) e.actor = Integer.parseInt(v);
            else if (k.equals("act")) e.act = Integer.parseInt(v);
            else if (k.equals("atx")) e.atx = Integer.parseInt(v);
            else if (k.equals("aty")) e.aty = Integer.parseInt(v);
            else if (k.equals("link") || k.equals("lnk")) e.link = Integer.parseInt(v);
            else if (k.equals("lano") || k.equals("linkano")) e.lano = Integer.parseInt(v);
            else if (k.equals("prio")) {
                e.prioRaw = v.trim();
                e.hasPrio = true;
                try { e.z = Integer.parseInt(e.prioRaw); } catch (NumberFormatException ignored) { } // panel: prio= == z= (relativo)
            }
            else if (k.equals("z") || k.equals("order")) e.z = Integer.parseInt(v);
            else if (k.equals("pac") || k.equals("anopac")) e.actor = Integer.parseInt(v);
            else if (k.equals("ano")) e.act = Integer.parseInt(v);
            else if (k.equals("repeat") || k.equals("tile")) {
                String t = v.toLowerCase();
                e.repeat = (t.equals("true") || t.equals("xy") || t.equals("both")) ? "xy" : t.equals("x") ? "x" : t.equals("y") ? "y" : "";
            }
            else if (k.equals("scrollx")) e.scrollx = Float.parseFloat(v);
            else if (k.equals("scrolly")) e.scrolly = Float.parseFloat(v);
            else if (k.equals("parax") || k.equals("parallaxx")) e.parax = Float.parseFloat(v);
            else if (k.equals("paray") || k.equals("parallaxy")) e.paray = Float.parseFloat(v);
            else if (k.equals("startx")) e.startx = Float.parseFloat(v);
            else if (k.equals("starty")) e.starty = Float.parseFloat(v);
            else if (k.equals("dx")) e.pdx = Integer.parseInt(v);
            else if (k.equals("dy")) e.pdy = Integer.parseInt(v);
            else if (k.equals("sx")) e.sx = Math.max(1, Math.min(1000, Integer.parseInt(v)));
            else if (k.equals("sy")) e.sy = Math.max(1, Math.min(1000, Integer.parseInt(v)));
            else if (k.equals("scale")) e.sx = e.sy = Math.max(1, Math.min(1000, Integer.parseInt(v)));
            else if (k.equals("visible")) e.pvisible = !v.equalsIgnoreCase("false");
            else if (k.equals("w") || k.equals("width")) e.w = Integer.parseInt(v);
            else if (k.equals("h") || k.equals("height")) e.h = Integer.parseInt(v);
            else if (k.equals("size")) e.size = Math.max(4, Math.min(120, Integer.parseInt(v)));
            else if (k.equals("color")) e.color = parseColor(v, 0xFFFFFFFF);
            else if (k.equals("outline")) e.outline = parseColor(v, 0xFF000000);
            else if (k.equals("outlinew") || k.equals("outlinewidth")) e.outlineW = Math.max(0, Math.min(12, Integer.parseInt(v)));
            else if (k.equals("alpha")) e.alpha = Math.max(0, Math.min(255, Integer.parseInt(v)));
            else if (k.equals("pad")) e.pad = Math.max(0, Integer.parseInt(v));
            else if (k.equals("bold")) e.bold = v.equalsIgnoreCase("true");
        } catch (NumberFormatException ignored) {
        }
    }

    private static void parseElements(String rel) {
        ArrayList<Elem> list = new ArrayList<Elem>();
        int[] hide = new int[0];
        boolean dp = true, db = true, hc = true, scan = false, fbDark = false, keepBase = false;
        String bgFile = "", bgDir = "";
        List<String> lines = Utility.cachedLines(rel);
        if (lines != null) {
            Elem cur = null;
            boolean inOpt = false;
            for (String raw : lines) {
                String line = clean(raw);
                if (line.length() == 0) continue;
                if (line.startsWith("[") && line.endsWith("]")) {
                    String n = line.substring(1, line.length() - 1).trim();
                    if (n.equalsIgnoreCase("options")) {
                        inOpt = true;
                        cur = null;
                    } else {
                        inOpt = false;
                        cur = new Elem();
                        cur.name = n;
                        list.add(cur);
                    }
                    continue;
                }
                int eq = line.indexOf('=');
                if (eq < 0) continue;
                String k = line.substring(0, eq).trim().toLowerCase();
                String v = line.substring(eq + 1).trim();
                if (inOpt) {
                    if (k.equals("hide")) hide = parseGroups(v);
                    else if (k.equals("defaultpads")) dp = !v.equalsIgnoreCase("false");
                    else if (k.equals("defaultback")) db = !v.equalsIgnoreCase("false");
                    else if (k.equals("confirmanim")) hc = !v.equalsIgnoreCase("show");
                    else if (k.equals("scangroups")) scan = v.equalsIgnoreCase("true");
                    else if (k.equals("fallback")) fbDark = v.equalsIgnoreCase("dark") || v.equalsIgnoreCase("escuro");
                    else if (k.equals("background") || k.equals("bg")) bgFile = v;          // imagem de fundo (Config/select/<arquivo>)
                    else if (k.equals("backgrounddir") || k.equals("bgdir")) bgDir = v;     // fundo por personagem: <pasta>/charNN.png
                    else if (k.equals("keepbase") || k.equals("keepbg")) keepBase = v.equalsIgnoreCase("true"); // true = nao esconde o fundo original
                } else if (cur != null) {
                    applyKey(cur, k, v);
                }
            }
        }
        // ---- fundo da selecao: background= (fixo) e/ou backgrounddir= (um por personagem, por cima do fixo) ----
        if (bgFile.length() > 0 || bgDir.length() > 0) {
            ArrayList<Elem> bg = new ArrayList<Elem>();
            if (!keepBase) {
                Elem hideBase = new Elem();
                hideBase.name = "__bg_hide";
                hideBase.type = "panel";
                hideBase.ref = "bg.base";
                hideBase.pvisible = false;
                bg.add(hideBase);
            }
            if (bgFile.length() > 0) {
                Elem img = new Elem();
                img.name = "__bg_image";
                img.type = "image";
                img.file = bgFile;
                img.x = 0;
                img.y = 0;
                img.w = 480;
                img.h = 320;
                img.fit = "stretch";
                img.layer = "back";
                bg.add(img);
            }
            if (bgDir.length() > 0) {
                Elem per = new Elem();
                per.name = "__bg_char";
                per.type = "portrait";
                per.dir = bgDir;
                per.x = 0;
                per.y = 0;
                per.w = 480;
                per.h = 320;
                per.fit = "cover";
                per.layer = "back";
                per.noFallback = true;
                bg.add(per);
            }
            list.addAll(0, bg);
        }
        for (Elem e : list) {
            if (e.type.equals("button")) {
                if (e.action.equals("prev") || e.action.equals("left")) e.action_code = BTN_PREV;
                else if (e.action.equals("next") || e.action.equals("right")) e.action_code = BTN_NEXT;
                else if (e.action.equals("back") || e.action.equals("exit")) e.action_code = BTN_BACK;
                else if (e.action.equals("confirm") || e.action.equals("ok")) e.action_code = BTN_CONFIRM;
            }
            if (e.type.equals("portrait") && e.fit.equals("stretch")) e.fit = "contain";
        }
        ArrayList<Elem> pl = new ArrayList<Elem>();
        ArrayList<Elem> ll = new ArrayList<Elem>();
        for (Elem e : list) {
            if (!e.type.equals("panel")) continue;
            if (e.ref.length() > 0) resolveRef(e);
            if (e.group < 0) continue;
            if (e.link >= 0 || e.lano >= 0) ll.add(e);
            else pl.add(e);
        }
        panels = pl.toArray(new Elem[pl.size()]);
        linkPanels = ll.toArray(new Elem[ll.size()]);
        Elem[] old = elems;
        elems = list.toArray(new Elem[list.size()]);
        hideGroups = hide;
        optDefaultPads = dp;
        optDefaultBack = db;
        optHideOnConfirm = hc;
        optScanGroups = scan;
        optFallbackDark = fbDark;
        buildInline(list);
        retire(old);
    }

    // ---------------- estado / API para o TCBManajer ----------------

    private static boolean elemVisible() {
        TCB t = tcb;
        if (t == null || t._work == null) return false;
        int md = t.md;
        return md == 1014 || md == 1016 || md == 1017 || md == 1018;
    }

    /** true enquanto os grupos de "hide" devem ficar escondidos (1012..1018). */
    private static boolean hideState() {
        TCB t = tcb;
        if (t == null || t._work == null) return false;
        int md = t.md;
        if (md == 1016) return optHideOnConfirm;
        return md == 1012 || md == 1013 || md == 1014 || md == 1017 || md == 1018;
    }

    // ---------------- catalogo dos panels originais da tela de selecao ----------------
    // {nome, grupo, actor, act, ancora x}  (lido do TCBManajer: CreatePanelSingle / CreateValueObjectB)
    private static final Object[][] CATALOG = {
        {"bg.base", 24576, 0, 12, NONE}, {"bg.arrow_left", 24576, 0, 27, NONE}, {"bg.arrow_right", 24576, 0, 29, NONE},
        {"bg.frame", 24576, 0, 10, NONE}, {"bg.bar", 24576, 0, 0, NONE}, {"bg.header", 24576, 1, 0, NONE},
        {"bg.store", 24576, 0, 302, NONE},
        {"portrait", 24586, 7, -1, NONE}, {"portrait.prev", 24586, 6, -1, NONE}, {"portrait.next", 24586, 8, -1, NONE},
        {"stand", 24596, 7, -1, NONE}, {"player", 24616, 0, 222, NONE},
        {"hud.counter", 24626, -1, -1, 374}, {"hud.slash", 24626, -1, -1, 412}, {"hud.total", 24626, -1, -1, 424},
        {"hud.name", 24626, -1, -1, 136}, {"hud.type", 24626, -1, -1, 16}, {"hud.level", 24626, -1, -1, 98},
        {"hud.exp", 24626, -1, -1, 390}, {"hud.explabel", 24626, -1, -1, 415}, {"hud.nextexp", 24626, -1, -1, 426},
        {"hud.attack", 24626, -1, -1, 105}, {"hud.defense", 24626, -1, -1, 338},
    };

    private static void resolveRef(Elem e) {
        // "<ref>.lN" = o filho LINK_N do panel <ref> (ex.: bg.bar.l3)
        int dot = e.ref.lastIndexOf(".l");
        if (dot > 0 && dot + 2 < e.ref.length()) {
            try {
                int n = Integer.parseInt(e.ref.substring(dot + 2));
                if (n >= 0) {
                    if (e.link < 0) e.link = n;
                    e.ref = e.ref.substring(0, dot);
                }
            } catch (NumberFormatException ignored) {
            }
        }
        for (Object[] c : CATALOG) {
            if (!((String) c[0]).equals(e.ref)) continue;
            if (e.group < 0) e.group = (Integer) c[1];
            if (e.actor < 0) e.actor = (Integer) c[2];
            if (e.act < 0) e.act = (Integer) c[3];
            if (e.atx == NONE) e.atx = (Integer) c[4];
            return;
        }
    }

    private static int groupOf(ObjReq o) {
        ObjReq r = o.parent != null ? o.parent : o;
        return r.iTaskPrio / 13; // iTaskPrio = grupo*13+12 (TCBManajer._SetAct); ObjReq.prio e a prioridade de DESENHO
    }

    private static Elem matchPanel(ObjReq root, int group) {
        final Elem[] pl = panels;
        for (int i = pl.length - 1; i >= 0; i--) {
            Elem e = pl[i];
            if (e.group != group) continue;
            if (e.actor >= 0 && e.actor != root.acttype) continue;
            if (e.act >= 0 && e.act != root.ano) continue;
            if (e.atx != NONE && e.atx != ((root.valueAnchorX != Integer.MIN_VALUE ? root.valueAnchorX : root.x) >> 16)) continue;
            if (e.aty != NONE && e.aty != (root.y >> 16)) continue;
            return e;
        }
        return null;
    }

    /** Acha o panel-LNK (link=/lano=) que casa com o filho o: o pai tem que casar group/actor/act/atx/aty. */
    private static Elem matchLink(ObjReq o) {
        final Elem[] lp = linkPanels;
        final ObjReq par = o.parent;
        if (par == null || lp.length == 0) return null;
        int group = groupOf(o);
        int idx = -1;
        for (int i = 0; i < par.iLinkNum && i < par.lnk.length; i++) {
            if (par.lnk[i] == o) {
                idx = i;
                break;
            }
        }
        for (int i = lp.length - 1; i >= 0; i--) {
            Elem e = lp[i];
            if (e.group != group) continue;
            if (e.actor >= 0 && e.actor != par.acttype) continue;
            if (e.act >= 0 && e.act != par.ano) continue;
            if (e.atx != NONE && e.atx != ((par.valueAnchorX != Integer.MIN_VALUE ? par.valueAnchorX : par.x) >> 16)) continue;
            if (e.aty != NONE && e.aty != (par.y >> 16)) continue;
            if (e.link >= 0 && e.link != idx) continue;
            if (e.lano >= 0 && e.lano != o.ano) continue;
            return e;
        }
        return null;
    }

    /** Panel-LNK do proprio objeto ou de um ancestral (ate 4 niveis): netos do LNK seguem o LNK. */
    private static Rec linkRecOf(ObjReq o) {
        if (lrecs.isEmpty()) return null;
        ObjReq q = o;
        for (int i = 0; i < 4 && q != null; i++, q = q.parent) {
            Rec r = lrecs.get(q);
            if (r != null) return r;
        }
        return null;
    }

    private static boolean linkHidden(ObjReq o) {
        if (hiddenLinks.isEmpty()) return false;
        ObjReq q = o;
        for (int i = 0; i < 4 && q != null; i++, q = q.parent) {
            if (hiddenLinks.containsKey(q)) return true;
        }
        return false;
    }

    private static final class Rec {
        Elem p;
        int ax, ay, zx, zy;
        int zeroOff;                // numeros: deslocamento dos zeros a esquerda ja pulados (root.x - ancora)
    }

    private static final IdentityHashMap<ObjReq, Rec> recs = new IdentityHashMap<ObjReq, Rec>();
    private static final IdentityHashMap<ObjReq, Boolean> hiddenRoots = new IdentityHashMap<ObjReq, Boolean>();
    private static final IdentityHashMap<ObjReq, Rec> lrecs = new IdentityHashMap<ObjReq, Rec>();           // filhos LNK com panel proprio
    private static final IdentityHashMap<ObjReq, Boolean> hiddenLinks = new IdentityHashMap<ObjReq, Boolean>(); // filhos LNK escondidos
    private static ObjReq[] savedObj = new ObjReq[256];
    private static int[] savedX = new int[256], savedY = new int[256];
    private static int savedN = 0;
    private static ObjReq[] savedRoot = new ObjReq[64];
    private static int[] savedZx = new int[64], savedZy = new int[64];
    private static int savedRn = 0;

    /**
     * Chamado pelo TCBManajer logo antes do loop de desenho dos objetos: calcula o "hide" e aplica
     * posicao/escala dos panels (type=panel) SO durante este desenho; endObjects() devolve tudo.
     */
    public static void beginObjects(ObjReq[] tab, int n) {
        beginObjectsCore(tab, n);
        scanArrows(tab, n);
        prepareInline(tab, n);
    }

    private static void beginObjectsCore(ObjReq[] tab, int n) {
        endObjects(); // seguranca: desfaz qualquer coisa que tenha sobrado
        arrowPrev = null;
        arrowNext = null;
        hiddenRoots.clear();
        hiddenLinks.clear();
        lrecs.clear();
        recs.clear();
        if (!enabled()) {
            hideNow = false;
            optScanGroupsNow = false;
            return;
        }
        boolean st = hideState();
        hideNow = hideGroups.length > 0 && st;
        optScanGroupsNow = optScanGroups && st;
        final Elem[] pl = panels;
        final Elem[] lpl = linkPanels;
        if ((pl.length == 0 && lpl.length == 0) || !panelState() || tab == null) return;
        // 0) panels de filhos LNK (link=/lano=): registra antes, para os netos seguirem o filho
        if (lpl.length > 0) {
            for (int i = 0; i < n; i++) {
                ObjReq o = tab[i];
                if (o == null || o.parent == null || lrecs.containsKey(o)) continue;
                Elem lp = matchLink(o);
                if (lp == null) continue;
                Rec lr = new Rec();
                lr.p = lp;
                lr.ax = o.x;
                lr.ay = o.y;
                lrecs.put(o, lr);
                if (!lp.pvisible) hiddenLinks.put(o, Boolean.TRUE);
            }
        }
        // 1) acha as raizes que casam e guarda a ancora ORIGINAL delas
        for (int i = 0; i < n; i++) {
            ObjReq o = tab[i];
            if (o == null) continue;
            ObjReq root = o.parent != null ? o.parent : o;
            if (recs.containsKey(root)) continue;
            Elem p = matchPanel(root, groupOf(o));
            if (p == null) continue;
            Rec r = new Rec();
            r.p = p;
            r.ax = root.x;
            r.ay = root.y;
            r.zx = root.iXZoomObj;
            r.zy = root.iYZoomObj;
            r.zeroOff = root.valueAnchorX != Integer.MIN_VALUE ? root.x - root.valueAnchorX : 0;
            recs.put(root, r);
            if (!p.pvisible) hiddenRoots.put(root, Boolean.TRUE);
        }
        if (recs.isEmpty() && lrecs.isEmpty()) return;
        applyZ(tab, n);
        // 2) aplica deslocamento e escala (a partir da ancora) em todos os objetos do panel
        for (int i = 0; i < n; i++) {
            ObjReq o = tab[i];
            if (o == null) continue;
            ObjReq root = o.parent != null ? o.parent : o;
            Rec r = recs.get(root);
            if (r != null && !r.p.pvisible) continue;
            Rec lr = linkRecOf(o);
            if (lr != null && !lr.p.pvisible) continue;
            if (r == null && lr == null) continue;
            if (savedN == savedObj.length) {
                savedObj = java.util.Arrays.copyOf(savedObj, savedN * 2);
                savedX = java.util.Arrays.copyOf(savedX, savedN * 2);
                savedY = java.util.Arrays.copyOf(savedY, savedN * 2);
            }
            savedObj[savedN] = o;
            savedX[savedN] = o.x;
            savedY[savedN] = o.y;
            savedN++;
            if (r != null) {
                Elem p = r.p;
                int nax = (p.hasX ? (p.x << 16) + r.zeroOff : r.ax) + (p.pdx << 16);
                int nay = (p.hasY ? p.y << 16 : r.ay) + (p.pdy << 16);
                o.x = nax + (int) ((long) (o.x - r.ax) * p.sx / 100L);
                o.y = nay + (int) ((long) (o.y - r.ay) * p.sy / 100L);
                if (o == root && (p.sx != 100 || p.sy != 100)) {
                    if (savedRn == savedRoot.length) {
                        savedRoot = java.util.Arrays.copyOf(savedRoot, savedRn * 2);
                        savedZx = java.util.Arrays.copyOf(savedZx, savedRn * 2);
                        savedZy = java.util.Arrays.copyOf(savedZy, savedRn * 2);
                    }
                    savedRoot[savedRn] = root;
                    savedZx[savedRn] = root.iXZoomObj;
                    savedZy[savedRn] = root.iYZoomObj;
                    savedRn++;
                    int zx = root.iXZoomObj > 0 ? root.iXZoomObj : 100, zy = root.iYZoomObj > 0 ? root.iYZoomObj : 100;
                    root.iXZoomObj = Math.max(1, zx * p.sx / 100);
                    root.iYZoomObj = Math.max(1, zy * p.sy / 100);
                }
            }
            if (lr != null) {
                // LNK: so deslocamento (o filho e desenhado em x/y do pai + BX/BY; mexer em x/y move so ele)
                o.x += lr.p.pdx << 16;
                o.y += lr.p.pdy << 16;
            }
        }
    }

    /**
     * Ordem de camada (z=): reordena a tabela de desenho (ja ordenada pelo jogo por prio - iActPrio, empate por iTaskPrio)
     * somando o z do panel do root e o z do panel-LNK. Ordenacao estavel: empates mantem a ordem original.
     */
    private static void applyZ(ObjReq[] tab, int n) {
        boolean any = false;
        for (Rec r : recs.values()) if (r.p.pvisible && r.p.z != 0) { any = true; break; }
        if (!any) for (Rec r : lrecs.values()) if (r.p.pvisible && r.p.z != 0) { any = true; break; }
        if (!any || n < 2 || n > tab.length) return;
        final int[] key = new int[n];
        for (int i = 0; i < n; i++) {
            ObjReq o = tab[i];
            if (o == null) return;
            ObjReq root = o.parent != null ? o.parent : o;
            Rec r = recs.get(root);
            Rec lr = linkRecOf(o);
            int z = 0;
            if (r != null && r.p.pvisible) z += r.p.z;
            if (lr != null && lr.p.pvisible) z += lr.p.z;
            key[i] = (o.prio - o.iActPrio) + z;
        }
        for (int i = 1; i < n; i++) { // insercao estavel
            ObjReq o = tab[i];
            int k = key[i], j = i - 1;
            while (j >= 0 && key[j] > k) {
                tab[j + 1] = tab[j];
                key[j + 1] = key[j];
                j--;
            }
            tab[j + 1] = o;
            key[j + 1] = k;
        }
    }

    /** Devolve x/y/zoom dos objetos alterados por beginObjects(). Chamado depois do loop de desenho. */
    public static void endObjects() {
        for (int i = 0; i < savedN; i++) {
            savedObj[i].x = savedX[i];
            savedObj[i].y = savedY[i];
            savedObj[i] = null;
        }
        savedN = 0;
        for (int i = 0; i < savedRn; i++) {
            savedRoot[i].iXZoomObj = savedZx[i];
            savedRoot[i].iYZoomObj = savedZy[i];
            savedRoot[i] = null;
        }
        savedRn = 0;
    }

    /** 1012..1018 (sem 1015): os panels reposicionados valem tambem na animacao de confirmar (1016). */
    private static boolean panelState() {
        TCB t = tcb;
        if (t == null || t._work == null) return false;
        int md = t.md;
        return md == 1012 || md == 1013 || md == 1014 || md == 1016 || md == 1017 || md == 1018;
    }

    /** Chamado no loop de desenho para cada objeto: true = nao desenhar. */
    public static boolean hides(ObjReq o) {
        if (!hideNow && !optScanGroupsNow && hiddenRoots.isEmpty() && hiddenLinks.isEmpty()) return false;
        if (!hiddenRoots.isEmpty() && hiddenRoots.containsKey(o.parent != null ? o.parent : o)) return true;
        if (linkHidden(o)) return true;
        if (!hideNow && !optScanGroupsNow) return false;
        int p = groupOf(o);
        if (optScanGroupsNow) {
            noteGroup(p);
            noteObj(o, p);
        }
        if (!hideNow) return false;
        final int[] hg = hideGroups;
        for (int i = 0; i < hg.length; i++) if (hg[i] == p) return true;
        return false;
    }

    private static final HashSet<String> seenObjs = new HashSet<String>();

    /** scangroups=true: grava em groups.txt a chave de ordem (prio) de cada objeto visto, para usar em prio= / z=. */
    private static void noteObj(ObjReq o, int group) {
        ObjReq r = o.parent != null ? o.parent : o;
        String key = group + "/" + r.acttype + "/" + r.ano + "/" + (o.prio - o.iActPrio);
        synchronized (seenObjs) {
            if (!seenObjs.add(key)) return;
        }
        try {
            FileWriter w = new FileWriter(new File(Utility.getFile("Config/select"), "groups.txt"), true);
            w.write("obj group=" + group + " pac=" + r.acttype + " ano=" + r.ano + " prio(chave)=" + (o.prio - o.iActPrio) + "\n");
            w.close();
        } catch (Throwable ignored) {
        }
    }

    private static void noteGroup(int p) {
        if (p < 0) return;
        synchronized (seenGroups) {
            if (!seenGroups.add(p)) return;
        }
        try {
            FileWriter w = new FileWriter(new File(Utility.getFile("Config/select"), "groups.txt"), true);
            w.write("group " + p + " visto na tela de selecao\n");
            w.close();
        } catch (Throwable ignored) {
        }
    }

    // ---------------- toque das setas = posicao exata do panel ----------------
    private static volatile int[] arrowPrev = null; // {x, y, w, h} em coords logicas; null = sem panel/oculta
    private static volatile int[] arrowNext = null;
    private static volatile int[] storeRect = null; // botao da loja (bg.store, ANO 302)

    /** Com o NewMenu ligado, o toque original das setas (faixas laterais fixas) sai de cena: vale so a posicao real da seta. */
    public static boolean arrowFollows(boolean next) {
        return enabled();
    }

    /**
     * Depois de mover/escalar os panels: acha os objetos das setas (grupo 24576, pac 0, ano 27 = anterior / 29 = proxima),
     * tenham ou nao um type=panel, e guarda a area exata onde eles aparecem. "pad=" do panel da seta aumenta a area.
     */
    private static void scanArrows(ObjReq[] tab, int n) {
        arrowPrev = null;
        arrowNext = null;
        storeRect = null;
        if (tab == null || !enabled() || !elemVisible()) return;
        for (int i = 0; i < n; i++) {
            ObjReq o = tab[i];
            if (o == null || o.parent != null || o.acttype != 0 || (o.ano != 27 && o.ano != 29 && o.ano != 302)) continue;
            if (groupOf(o) != 24576) continue;
            if (hiddenRoots.containsKey(o)) continue; // panel visible=false: seta sem toque
            int kind = o.ano == 302 ? 2 : (o.ano == 29 ? 1 : 0);
            if (hideNow) { // grupo escondido por [options] hide=
                boolean hid = false;
                for (int g : hideGroups) if (g == 24576) hid = true;
                if (hid) continue;
            }
            Elem p = matchPanel(o, 24576);
            noteArrow(o, p != null ? p.pad : 0, kind);
        }
    }

    /** Guarda onde a seta realmente aparece (apos mover/escalar a raiz). */
    private static void noteArrow(ObjReq root, int pad, int kind) {
        TCBManajer m = mgr;
        if (m == null) return;
        int zx = root.iXZoomObj > 0 ? root.iXZoomObj : 100, zy = root.iYZoomObj > 0 ? root.iYZoomObj : 100;
        int[] sz;
        try {
            sz = m.getPanelSizeExact(root, root.iXZoom * zx / 100, root.iYZoom * zy / 100);
        } catch (Throwable t) {
            return;
        }
        if (sz == null || sz[0] <= 0 || sz[1] <= 0) return;
        int x = (root.x >> 16) + root.ox * zx / 100, y = (root.y >> 16) + root.oy * zy / 100;
        int[] r = new int[]{x - pad, y - pad, sz[0] + pad * 2, sz[1] + pad * 2};
        if (kind == 2) storeRect = r;
        else if (kind == 1) arrowNext = r;
        else arrowPrev = r;
    }

    /** Zonas de toque padrao (setas laterais / confirmar) ligadas? Falso quando o elements.ini pede defaultpads=false. */
    public static boolean customPads() {
        return enabled() && !optDefaultPads;
    }

    /** Zona de toque "voltar" do canto superior esquerdo desligada (defaultback=false)? */
    public static boolean noBackZone() {
        return enabled() && !optDefaultBack;
    }

    /** ConfirmCharacterSelection chama isto: true uma unica vez quando o botao "confirm" foi tocado neste frame. */
    public static boolean consumeConfirm() {
        boolean c = confirmFlag;
        confirmFlag = false;
        return c;
    }

    /** Guarda o estado do toque nos frames em que o jogo nao esta em 1014 (evita toque "preso" disparar botao). */
    private static void trackTouch() {
        TCB t = tcb;
        if (t == null || t.md != 1014) btnPrevStatus = TCBManajer.TouchesStatus[0];
    }

    private static boolean inRect(Elem e, int x, int y) {
        int w = e.w, h = e.h;
        if (w <= 0 || h <= 0) {
            AndroidGLTexture t = e.img.tex;
            if (t != null) {
                if (w <= 0) w = t.GetWidth();
                if (h <= 0) h = t.GetHeight();
            }
        }
        if (w <= 0 || h <= 0) return false;
        return x >= e.x - e.pad && x < e.x + w + e.pad && y >= e.y - e.pad && y < e.y + h + e.pad;
    }

    /**
     * Chamado uma vez por frame em MyMenus(1014). Devolve BTN_* quando um botao do elements.ini
     * acabou de ser tocado (borda de subida do toque), senao BTN_NONE.
     */
    public static int button(int x, int y, int status, boolean blocked) {
        confirmFlag = false;
        int prev = btnPrevStatus;
        btnPrevStatus = status;
        if (!enabled() || blocked || status == 0 || prev != 0) return BTN_NONE;
        // setas originais (bg.arrow_left/right) movidas/escaladas por type=panel: o toque segue a posicao exata delas
        final int[] ap = arrowPrev, an = arrowNext;
        if (ap != null && x >= ap[0] && x < ap[0] + ap[2] && y >= ap[1] && y < ap[1] + ap[3]) return BTN_PREV;
        if (an != null && x >= an[0] && x < an[0] + an[2] && y >= an[1] && y < an[1] + an[3]) return BTN_NEXT;
        // botao da loja (ANO 302): toque na posicao real dele; sem objeto (ou panel visible=false) = sem toque
        final int[] sr = storeRect;
        if (sr != null && x >= sr[0] && x < sr[0] + sr[2] && y >= sr[1] && y < sr[1] + sr[3]) return BTN_STORE;
        final Elem[] el = elems;
        for (int i = el.length - 1; i >= 0; i--) {
            Elem e = el[i];
            if (e.action_code == BTN_NONE || !e.type.equals("button")) continue;
            if (inRect(e, x, y)) {
                if (e.action_code == BTN_CONFIRM) confirmFlag = true;
                return e.action_code;
            }
        }
        return BTN_NONE;
    }

    // ---------------- desenho dos elementos ----------------

    private static void drawElements(GlobalWork gw, boolean back) {
        final Elem[] el = elems;
        if (el.length == 0 || !elemVisible()) return;
        GL10 gl = gw.gl;
        if (texturesDirty) {
            texturesDirty = false;
            clearTextures();
        }
        drainGraveyard(gl);
        Graphics2D g = Graphics2D.getInstance();
        int ox = gw.iScreenDrawOffsetX, oy = gw.iScreenDrawOffsetY;
        int[] loads = new int[]{0};
        long now = System.currentTimeMillis();
        boolean any = false;
        for (Elem e : el) {
            if (e.type.equals("panel") || e.type.equals("ano") || e.layer.equals("back") != back) continue;
            if (e.hasPrio && inlineHandled) continue; // desenhado no meio dos objetos (drawInline)
            if (!any) {
                g.clearMatrix(gl);
                g.drawMode(gl, 0);
                any = true;
            }
            drawOne(gw, gl, g, e, ox, oy, loads, now);
        }
        if (any) {
            g.setColorGl(gl, 255, 255, 255, 255);
            g.clearMatrix(gl);
            g.drawMode(gl, 0);
        }
        if (!back) inlineHandled = false; // fim do frame (draw() e a ultima chamada)
    }

    private static void drawOne(GlobalWork gw, GL10 gl, Graphics2D g, Elem e, int ox, int oy, int[] loads, long now) {
        try {
            g.setColorGl(gl, 255, 255, 255, e.alpha);
            if (e.type.equals("text")) drawText(gl, g, e, ox, oy, loads, gw);
            else if (e.type.equals("portrait")) drawPortrait(gl, g, e, ox, oy, loads, now);
            else drawImage(gl, g, e, ox, oy, loads, now);
        } catch (Throwable t) {
            t.printStackTrace();
        }
    }

    // ---------------- prio=: imagens/textos/botoes ENTRE os objetos do jogo ----------------
    // Os objetos do jogo sao desenhados em ordem crescente da chave (obj.prio - iActPrio + z do panel). Um elemento com
    // prio=N e desenhado logo antes do primeiro objeto cuja chave seja MAIOR que N, ou seja, fica na frente de todos os
    // objetos de chave <= N e atras dos de chave > N. Use scangroups=true para listar as chaves em Config/select/groups.txt.

    private static volatile Elem[] inlineEls = new Elem[0]; // ordenados por prioKey (estavel)
    private static int[] inlineKeys = new int[0];
    private static int inlineNext = 0;
    private static boolean inlineOn = false;
    private static volatile boolean inlineHandled = false;

    private static void buildInline(List<Elem> list) {
        ArrayList<Elem> il = new ArrayList<Elem>();
        for (Elem e : list) {
            if (e.type.equals("panel") || !e.hasPrio) continue;
            try {
                e.prioKey = Integer.parseInt(e.prioRaw.trim());
            } catch (NumberFormatException ex) {
                e.hasPrio = false; // prio= invalido: volta a usar layer= (ano: prio padrao)
                continue;
            }
            if (!e.type.equals("ano")) il.add(e); // ano usa prio so como prioridade de desenho do objeto
        }
        for (int i = 1; i < il.size(); i++) { // insercao estavel
            Elem e = il.get(i);
            int j = i - 1;
            while (j >= 0 && il.get(j).prioKey > e.prioKey) {
                il.set(j + 1, il.get(j));
                j--;
            }
            il.set(j + 1, e);
        }
        inlineEls = il.toArray(new Elem[il.size()]);
    }

    /** Calcula a chave final (ja com o z dos panels) de cada objeto da tabela ja ordenada. */
    private static void prepareInline(ObjReq[] tab, int n) {
        inlineOn = false;
        inlineNext = 0;
        inlineHandled = false;
        final Elem[] il = inlineEls;
        if (il.length == 0 || tab == null || n <= 0 || n > tab.length || !enabled() || !elemVisible()) return;
        if (inlineKeys.length < n) inlineKeys = new int[n + 64];
        int last = Integer.MIN_VALUE;
        for (int i = 0; i < n; i++) {
            ObjReq o = tab[i];
            if (o != null) {
                ObjReq root = o.parent != null ? o.parent : o;
                Rec r = recs.get(root);
                Rec lr = linkRecOf(o);
                int z = 0;
                if (r != null && r.p.pvisible) z += r.p.z;
                if (lr != null && lr.p.pvisible) z += lr.p.z;
                last = (o.prio - o.iActPrio) + z;
            }
            inlineKeys[i] = last;
        }
        inlineOn = true;
        inlineHandled = true;
    }

    /** TCBManajer: no topo de cada volta do loop de desenho (antes de qualquer "continue"). */
    public static void drawInline(GlobalWork gw, int idx) {
        if (!inlineOn) return;
        final Elem[] il = inlineEls;
        if (inlineNext >= il.length || il[inlineNext].prioKey >= inlineKeys[idx]) return;
        drawInlineRun(gw, inlineKeys[idx]);
    }

    /** TCBManajer: depois do loop de desenho: o que sobrou (prio maior que todos os objetos). */
    public static void drawInlineRest(GlobalWork gw) {
        if (!inlineOn) return;
        drawInlineRun(gw, Integer.MAX_VALUE);
        inlineOn = false;
    }

    private static void drawInlineRun(GlobalWork gw, int key) {
        final Elem[] il = inlineEls;
        if (gw == null || gw.gl == null) return;
        GL10 gl = gw.gl;
        Graphics2D g = Graphics2D.getInstance();
        int ox = gw.iScreenDrawOffsetX, oy = gw.iScreenDrawOffsetY;
        int[] loads = new int[]{0};
        long now = System.currentTimeMillis();
        boolean started = false;
        while (inlineNext < il.length && il[inlineNext].prioKey < key) {
            Elem e = il[inlineNext++];
            if (!started) {
                g.clearMatrix(gl);
                g.drawMode(gl, 0);
                started = true;
            }
            drawOne(gw, gl, g, e, ox, oy, loads, now);
        }
        if (started) {
            g.setColorGl(gl, 255, 255, 255, 255);
            g.clearMatrix(gl);
            g.drawMode(gl, 0);
        }
    }

    // ---------------- type=ano: objeto NOVO (pac + ano) sem depender de panel existente ----------------
    // Config/select/elements.ini:  [meu_ano]  type=ano  pac=0  ano=123  x=40  y=60  prio=12338  group=24630
    //   pac   = indice do PAC carregado na tela de selecao (0 = o dos fundos/botoes)
    //   ano   = numero do $ANO dentro do .dac desse pac
    //   x,y   = ancora absoluta (px, tela logica 480x320 + widescreen)
    //   prio  = ordem de desenho (padrao 12338, igual ao hud); group = grupo da tarefa (padrao 24630: fora do hide e do
    //           _TKilx(24586..24626) da troca de pagina, entao a animacao nao reinicia). Um type=panel com o mesmo
    //           group/actor/act ainda reposiciona/escala/esconde o objeto criado.
    private static final int ANO_GROUP = 24630, ANO_PRIO = 12338;
    private static final ArrayList<Elem> staleAnos = new ArrayList<Elem>();

    /** null = ok; senao o motivo. Mesma leitura do .dac (TYPE_DAC) que o jogo faz em _SetAct. */
    private static String anoProblem(TCBManajer m, int pac, int ano) {
        if (m.ChrGameData == null || pac < 0 || pac >= m.ChrGameData.length) return "pac fora de 0.." + ((m.ChrGameData == null ? 0 : m.ChrGameData.length) - 1);
        GameData gd = m.ChrGameData[pac];
        if (gd == null) return "pac nao carregado agora";
        byte[] d = gd.getData(3);
        if (d == null || d.length < 8) return "pac sem .dac";
        int cnt = (short) ((d[3] & 255) << 8 | d[2] & 255);
        if (ano < 0 || ano >= cnt) return "ano fora de 0.." + (cnt - 1);
        int off = (short) ((d[5] & 255) << 8 | d[4] & 255);
        int idx = ano * 2 + off;
        if (idx < 0 || idx + 1 >= d.length) return "ano fora do arquivo";
        if ((short) ((d[idx + 1] & 255) << 8 | d[idx] & 255) == -1) return "ano vazio neste pac";
        return null;
    }

    private static boolean anoValid(TCBManajer m, int pac, int ano) {
        return anoProblem(m, pac, ano) == null;
    }

    private static boolean pacsDumped = false;

    /** scangroups=true: grava pacs.txt com cada PAC carregado na selecao e a lista de ANOs validos (para o type=ano). */
    private static void dumpPacs(GlobalWork gw, TCBManajer m) {
        try {
            StringBuilder sb = new StringBuilder("// PACs carregados na tela de selecao e ANOs validos (use em type=ano: pac= ano=)\n");
            for (int pac = 0; pac < m.ChrGameData.length; pac++) {
                GameData gd = m.ChrGameData[pac];
                if (gd == null || gd.getData(3) == null) continue;
                String nm = "";
                try {
                    nm = m.GetResName2(gw, pac, TCBManajer.LoadData[pac]);
                } catch (Throwable ignored) {
                }
                byte[] d = gd.getData(3);
                int cnt = (short) ((d[3] & 255) << 8 | d[2] & 255);
                sb.append("pac ");
                sb.append(pac);
                sb.append(' ');
                sb.append(nm == null ? "?" : nm);
                sb.append(" : ");
                int start = -1;
                for (int a = 0; a <= cnt; a++) {
                    boolean ok = a < cnt && anoValid(m, pac, a);
                    if (ok && start < 0) start = a;
                    if (!ok && start >= 0) {
                        sb.append(start);
                        if (start != a - 1) {
                            sb.append('-');
                            sb.append(a - 1);
                        }
                        sb.append(' ');
                        start = -1;
                    }
                }
                sb.append('\n');
            }
            FileWriter w = new FileWriter(new File(selectDirFile(), "pacs.txt"), false);
            w.write(sb.toString());
            w.close();
        } catch (Throwable ignored) {
        }
    }

    // log de diagnostico (so com scangroups=true): Config/<select>/debug.txt, cada mensagem uma vez
    private static final HashSet<String> seenDbg = new HashSet<String>();

    private static void dbg(String msg) {
        if (!optScanGroups) return;
        synchronized (seenDbg) {
            if (!seenDbg.add(msg)) return;
        }
        try {
            FileWriter w = new FileWriter(new File(selectDirFile(), "debug.txt"), true);
            w.write(msg + "\n");
            w.close();
        } catch (Throwable ignored) {
        }
    }

    private static boolean anoAlive(Elem e) {
        TCB t = e.anoTcb;
        if (t == null || !t.act || t.prio != e.anoGroup) return false;
        return t.obj == null || (t.obj.acttype == e.anoPac && t.obj.ano == e.anoAno);
    }

    private static void anoKill(GlobalWork gw, Elem e) {
        TCB t = e.anoTcb;
        e.anoTcb = null;
        TCBManajer m = mgr;
        if (t == null || m == null) return;
        if (t.act && t.prio == e.anoGroup) {
            t.act = false;
            if (t.obj != null) {
                m._KillObj(gw, t.obj);
                t.obj = null;
            }
        }
    }

    /** O TCB (tarefa principal) que mostra a selecao, para o TCBManajer saber quando chamar logic(). */
    public static boolean isBound(TCB t) {
        return t != null && t == tcb;
    }

    public static boolean hasAnos() {
        for (Elem e : elems) if (e.anoTcb != null && e.type.equals("ano")) return true;
        synchronized (staleAnos) {
            return !staleAnos.isEmpty();
        }
    }

    /**
     * Thread de logica (TCBManajer.Game, tarefa da selecao): cria os type=ano enquanto a tela esta visivel
     * (md 1014/1016/1017/1018) e remove quando ela sai.
     */
    public static void logic(GlobalWork gw, int md) {
        TCBManajer m = mgr;
        if (gw == null || m == null) return;
        synchronized (staleAnos) {
            for (Elem e : staleAnos) anoKill(gw, e);
            staleAnos.clear();
        }
        boolean on = enabled() && (md == 1014 || md == 1016 || md == 1017 || md == 1018);
        if (!on) pacsDumped = false;
        else if (optScanGroups && !pacsDumped && md == 1014) {
            pacsDumped = true;
            dumpPacs(gw, m);
        }
        for (Elem e : elems) {
            if (!e.type.equals("ano")) continue;
            if (!on || !e.pvisible) {
                if (e.anoTcb != null) anoKill(gw, e);
                continue;
            }
            if (anoAlive(e)) {
                // prio= vale como CHAVE final (obj.prio - iActPrio), a mesma escala de groups.txt e das imagens com prio=
                int want = e.hasPrio ? e.prioKey : ANO_PRIO;
                ObjReq ao = e.anoTcb.obj;
                if (ao != null) {
                    if (ao.prio - ao.iActPrio != want) {
                        dbg("[" + e.name + "] prio da raiz divergiu: chave=" + (ao.prio - ao.iActPrio) + " esperado=" + want + " (reaplicado)");
                        m.SetObj(gw, want + ao.iActPrio, ao);
                    }
                    // filhos (LNK) tem de acompanhar a raiz; SetObj so propaga quando a raiz muda
                    for (int li = 0; li < ao.iLinkNum && li < ao.lnk.length; li++) {
                        ObjReq ch = ao.lnk[li];
                        if (ch != null && ch.prio != ao.prio) {
                            dbg("[" + e.name + "] filho " + li + " estava com prio " + ch.prio + " (raiz " + ao.prio + "), corrigido");
                            ch.prio = ao.prio;
                        }
                    }
                }
                continue;
            }
            int group = e.group >= 0 ? e.group : ANO_GROUP;
            int pac = e.actor >= 0 ? e.actor : 0;
            int ano = e.act >= 0 ? e.act : 0;
            try {
                String why = anoProblem(m, pac, ano);
                if (why != null) { // nao cria: ano invalido derruba o desenho (e leva as imagens junto)
                    dbg("[" + e.name + "] type=ano pac=" + pac + " ano=" + ano + " nao criado: " + why);
                    continue;
                }
                e.anoGroup = group;
                e.anoPac = pac;
                e.anoAno = ano;
                e.anoTcb = m.CreatePanelSingle(gw, group, pac, ano, e.hasPrio ? e.prioKey : ANO_PRIO, 0, e.x, e.y);
            } catch (Throwable t) {
                e.anoTcb = null;
                t.printStackTrace();
            }
        }
    }

    private static void drawImage(GL10 gl, Graphics2D g, Elem e, int ox, int oy, int[] loads, long now) {
        if (e.file.length() == 0) return;
        int id = textureOf(gl, e.img, selectDir() + e.file, loads, now);
        if (id == 0) {
            dbg("[" + e.name + "] imagem sem textura (arquivo ausente/ainda carregando?): " + selectDir() + e.file);
            return;
        }
        if (e.type.equals("button") && e.action_code != BTN_NONE && TCBManajer.TouchesStatus[0] != 0
                && inRect(e, TCBManajer.TouchesXPos[0], TCBManajer.TouchesYPos[0])) {
            g.setColorGl(gl, 190, 190, 190, e.alpha); // botao pressionado: escurece um pouco
        }
        // BitmapFactory/GLUtils carregam bitmaps Android com alfa pre-multiplicado.
        // Para type=image, use ONE / ONE_MINUS_SRC_ALPHA; SRC_ALPHA multiplicaria
        // o RGB pelo alfa uma segunda vez e deixaria as bordas semitransparentes escuras.
        boolean premultipliedImage = e.type.equals("image");
        if (premultipliedImage) g.drawMode(gl, Graphics2D.DRAW_MODE_NORMAL_ADD);
        try {
            if (e.type.equals("image") && isTiled(e)) drawTiled(gl, g, e.img.tex, id, e, ox, oy, now);
            else drawFit(gl, g, e.img.tex, id, e, ox, oy);
        } finally {
            if (premultipliedImage) g.drawMode(gl, Graphics2D.DRAW_MODE_NORMAL);
        }
    }

    private static final long T0 = System.currentTimeMillis();

    private static boolean isTiled(Elem e) {
        return e.repeat.length() > 0 || e.scrollx != 0f || e.scrolly != 0f || e.parax != 0f || e.paray != 0f
                || e.startx != 0f || e.starty != 0f;
    }

    /** Posicao do personagem atual na ordem do menu (usada pelo parallax). */
    private static float selPos() {
        TCB t = tcb;
        if (t == null || t._work == null) return 0f;
        int cur = t._work[0];
        if (cur < 0) return 0f;
        int[] order = TCBManajer.newMenuOrder;
        return order != null && cur < order.length && order[cur] >= 0 ? order[cur] : cur;
    }

    /**
     * Imagem repetida/rolando: a janela e w x h (ou o tamanho do png); o png e repetido em tamanho natural nos eixos
     * com repeat/scroll/parallax/start, e esticado no eixo sem repeticao. Como a textura e CLAMP, a emenda e feita
     * em ate 4 pedacos (UV sempre dentro de 0..1), sem frestas entre as pontas do png.
     */
    private static void drawTiled(GL10 gl, Graphics2D g, AndroidGLTexture t, int id, Elem e, int ox, int oy, long now) {
        int tw = t != null ? t.GetWidth() : 0, th = t != null ? t.GetHeight() : 0;
        if (tw < 4 || th < 4) {
            drawFit(gl, g, t, id, e, ox, oy);
            return;
        }
        int bw = e.w > 0 ? e.w : tw, bh = e.h > 0 ? e.h : th;
        boolean ax = e.repeat.indexOf('x') >= 0 || e.scrollx != 0f || e.parax != 0f || e.startx != 0f;
        boolean ay = e.repeat.indexOf('y') >= 0 || e.scrolly != 0f || e.paray != 0f || e.starty != 0f;
        double sec = ((now - T0) % 86400000L) / 1000.0;
        double px = e.startx + e.scrollx * sec, py = e.starty + e.scrolly * sec;
        if (e.parax != 0f || e.paray != 0f) {
            float tgt = selPos();
            if (!e.parInit) {
                e.parCur = tgt;
                e.parInit = true;
            } else {
                e.parCur += (tgt - e.parCur) * 0.18f;
            }
            px += e.parCur * e.parax;
            py += e.parCur * e.paray;
        }
        int cx = Math.min(64, bw / tw + 3), cy = Math.min(64, bh / th + 3);
        int[] xa = new int[cx], xb = new int[cx], ya = new int[cy], yb = new int[cy];
        float[] xu = new float[cx], xw = new float[cx], yv = new float[cy], yh = new float[cy];
        int nx = segs(ax, bw, tw, px, xa, xb, xu, xw);
        int ny = segs(ay, bh, th, py, ya, yb, yv, yh);
        int x0 = ox + e.x, y0 = oy + e.y;
        for (int j = 0; j < ny; j++) {
            for (int i = 0; i < nx; i++) {
                g.drawTexture(gl, id, x0 + xa[i], y0 + ya[j], xb[i] - xa[i], yb[j] - ya[j], xu[i], yv[j], xw[i], yh[j]);
            }
        }
    }

    /** Divide o eixo (janela len, tile tl, fase ph) em pedacos [a,b) com UV u..u+w; sem repeticao = 1 pedaco esticado. */
    private static int segs(boolean rep, int len, int tl, double ph, int[] a, int[] b, float[] u, float[] w) {
        if (!rep) {
            a[0] = 0;
            b[0] = len;
            u[0] = 0f;
            w[0] = 1f;
            return 1;
        }
        double sh = ((ph % tl) + tl) % tl;
        int n = 0;
        for (double tx = sh - tl; tx < len && n < a.length; tx += tl) {
            int sa = (int) Math.round(Math.max(tx, 0)), sb = (int) Math.round(Math.min(tx + tl, len));
            if (sb <= sa) continue;
            a[n] = sa;
            b[n] = sb;
            u[n] = (float) ((sa - tx) / tl);
            w[n] = (float) ((sb - sa) / (double) tl);
            n++;
        }
        return n;
    }

    private static void drawPortrait(GL10 gl, Graphics2D g, Elem e, int ox, int oy, int[] loads, long now) {
        TCB t = tcb;
        if (t == null || t._work == null) return;
        int cur = t._work[0];
        if (cur < 0) return;
        if (e.cur == null || e.curId != cur) {
            if (e.prev != null && e.prev.tex != null) {
                synchronized (graveyard) {
                    graveyard.add(e.prev.tex);
                }
            }
            e.prev = e.cur; // mantem o anterior na tela ate o novo carregar (sem piscar)
            e.cur = new Entry();
            e.curId = cur;
        }
        String nn = Utility.InttoString(2, cur);
        String rel = "Store/char" + nn + ".png";
        if (e.dir.length() > 0) {
            String own = selectDir() + e.dir + "/char" + nn + ".png";
            if (Utility.getFile(own).isFile()) rel = own;
            else if (e.noFallback) return;
        }
        int id = textureOf(gl, e.cur, rel, loads, now);
        AndroidGLTexture draw = e.cur.tex;
        if (id == 0 && e.prev != null && e.prev.tex != null && e.prev.tex.GetImage() != 0) {
            draw = e.prev.tex;
            id = draw.GetImage();
        } else if (id != 0 && e.prev != null) {
            if (e.prev.tex != null) {
                synchronized (graveyard) {
                    graveyard.add(e.prev.tex);
                }
            }
            e.prev = null;
        }
        if (id == 0 || draw == null) return;
        drawFit(gl, g, draw, id, e, ox, oy);
    }

    private static void drawFit(GL10 gl, Graphics2D g, AndroidGLTexture t, int id, Elem e, int ox, int oy) {
        int tw = t != null ? t.GetWidth() : 0, th = t != null ? t.GetHeight() : 0;
        int bw = e.w > 0 ? e.w : tw, bh = e.h > 0 ? e.h : th;
        if (bw <= 0 || bh <= 0) return;
        int x = ox + e.x, y = oy + e.y;
        if (tw <= 0 || th <= 0 || e.fit.equals("stretch")) {
            g.drawTexture(gl, id, x, y, bw, bh, 0f, 0f, 1f, 1f);
            return;
        }
        if (e.fit.equals("cover")) {
            float s = Math.max(bw / (float) tw, bh / (float) th);
            float uw = bw / (tw * s), uh = bh / (th * s);
            g.drawTexture(gl, id, x, y, bw, bh, (1f - uw) / 2f, (1f - uh) / 2f, uw, uh);
            return;
        }
        float s = Math.min(bw / (float) tw, bh / (float) th); // contain
        int dw = Math.max(1, Math.round(tw * s)), dh = Math.max(1, Math.round(th * s));
        String al = e.align.length() == 0 ? "center" : e.align;
        String va = e.valign.length() == 0 ? "middle" : e.valign;
        int dx = al.equals("center") ? (bw - dw) / 2 : al.equals("right") ? bw - dw : 0;
        int dy = va.equals("middle") ? (bh - dh) / 2 : va.equals("bottom") ? bh - dh : 0;
        g.drawTexture(gl, id, x + dx, y + dy, dw, dh, 0f, 0f, 1f, 1f);
    }

    // ---------------- texto ----------------

    private static final HashMap<String, Typeface> FACES = new HashMap<String, Typeface>();

    private static Typeface faceOf(Elem e) {
        String key = e.font + "|" + e.bold;
        Typeface f = FACES.get(key);
        if (f != null) return f;
        try {
            if (e.font.length() > 0) {
                File ff = Utility.getFile(selectDir() + e.font);
                if (ff.isFile()) f = Typeface.createFromFile(ff);
            }
        } catch (Throwable ignored) {
        }
        if (f == null) f = e.bold ? Typeface.DEFAULT_BOLD : Typeface.DEFAULT;
        FACES.put(key, f);
        return f;
    }

    private static String nameOf(int id) {
        List<String> lines = Utility.cachedLines(selectDir() + "names.txt");
        if (lines != null && id >= 0 && id < lines.size()) {
            String n = lines.get(id).split("\\|")[0].trim();
            if (n.length() > 0) return n;
        }
        lines = Utility.cachedLines("Store/CharDescription.txt");
        if (lines != null && id >= 0 && id < lines.size()) {
            String n = lines.get(id).split("\\|")[0].trim();
            if (n.length() > 0) return n;
        }
        return "Char " + id;
    }

    private static String expand(String s, GlobalWork gw) {
        if (s.indexOf('{') < 0) return s;
        TCB t = tcb;
        if (t == null || t._work == null) return s;
        int cur = t._work[0];
        int count = TCBManajer.cstatusCount;
        int[] order = TCBManajer.newMenuOrder;
        int pos = order != null && cur >= 0 && cur < order.length && order[cur] >= 0 ? order[cur] : cur;
        int per = Math.max(1, slots.length);
        if (s.contains("{index}")) s = s.replace("{index}", String.valueOf(Math.min(pos + 1, Math.max(count, 1))));
        if (s.contains("{total}")) s = s.replace("{total}", String.valueOf(count));
        if (s.contains("{id}")) s = s.replace("{id}", String.valueOf(cur));
        if (s.contains("{page}")) s = s.replace("{page}", String.valueOf(pos / per + 1));
        if (s.contains("{pages}")) s = s.replace("{pages}", String.valueOf(Math.max(1, (count + per - 1) / per)));
        if (s.contains("{name}")) s = s.replace("{name}", nameOf(cur));
        TCBManajer m = mgr;
        if (m != null && cur >= 0 && cur < TCBManajer.bCharIndex.length) {
            try {
                if (s.contains("{level}")) s = s.replace("{level}", String.valueOf(m.GetLevel(gw, TCBManajer.bCharIndex[cur]) + 1));
                if (s.contains("{exp}")) s = s.replace("{exp}", String.valueOf(m.GetExp(gw, TCBManajer.bCharIndex[cur])));
            } catch (Throwable ignored) {
            }
        }
        return s;
    }

    private static void drawText(GL10 gl, Graphics2D g, Elem e, int ox, int oy, int[] loads, GlobalWork gw) {
        String s = expand(e.text, gw);
        if (s.length() == 0) return;
        String key = s + "|" + e.size + "|" + e.color + "|" + e.outline + "|" + e.outlineW + "|" + e.font + "|" + e.bold;
        if (e.txt == null || !key.equals(e.txtKey)) {
            if (loads[0] >= MAX_LOADS_PER_FRAME && e.txt != null) {
                // sem orcamento neste frame: continua mostrando o texto anterior
            } else {
                loads[0]++;
                buildText(gl, e, s, key);
            }
        }
        if (e.txt == null || e.txt.GetImage() == 0) return;
        int dw = e.txtW / Q, dh = e.txtH / Q, pd = e.txtPad / Q;
        int dx = e.x - pd, dy = e.y - pd;
        if (e.align.equals("center")) dx = e.w > 0 ? e.x + (e.w - dw) / 2 : e.x - dw / 2;
        else if (e.align.equals("right")) dx = e.w > 0 ? e.x + e.w - dw + pd : e.x - dw + pd;
        if (e.valign.equals("middle")) dy = e.h > 0 ? e.y + (e.h - dh) / 2 : e.y - dh / 2;
        else if (e.valign.equals("bottom")) dy = e.h > 0 ? e.y + e.h - dh + pd : e.y - dh + pd;
        g.drawTexture(gl, e.txt.GetImage(), ox + dx, oy + dy, dw, dh, 0f, 0f, 1f, 1f);
    }

    private static void buildText(GL10 gl, Elem e, String s, String key) {
        Bitmap bmp = null;
        try {
            Paint p = new Paint(Paint.ANTI_ALIAS_FLAG);
            p.setTypeface(faceOf(e));
            p.setTextSize(e.size * Q);
            int pad = e.outlineW * Q + 2;
            Paint.FontMetrics fm = p.getFontMetrics();
            int tw = (int) Math.ceil(p.measureText(s)) + pad * 2;
            int th = (int) Math.ceil(fm.descent - fm.ascent) + pad * 2;
            tw = Math.max(2, Math.min(2048, tw));
            th = Math.max(2, Math.min(1024, th));
            bmp = Bitmap.createBitmap(tw, th, Bitmap.Config.ARGB_8888);
            Canvas c = new Canvas(bmp);
            float baseY = pad - fm.ascent;
            if (e.outlineW > 0) {
                p.setStyle(Paint.Style.STROKE);
                p.setStrokeWidth(e.outlineW * 2f * Q);
                p.setStrokeJoin(Paint.Join.ROUND);
                p.setColor(e.outline);
                c.drawText(s, pad, baseY, p);
            }
            p.setStyle(Paint.Style.FILL);
            p.setColor(e.color);
            c.drawText(s, pad, baseY, p);
            AndroidGLTexture nt = new AndroidGLTexture();
            if (nt.loadTexture(gl, bmp, true) && nt.GetImage() != 0) {
                if (e.txt != null) {
                    synchronized (graveyard) {
                        graveyard.add(e.txt);
                    }
                }
                e.txt = nt;
                e.txtKey = key;
                e.txtW = tw;
                e.txtH = th;
                e.txtPad = pad;
            }
        } catch (Throwable t) {
            t.printStackTrace();
            e.txtKey = key; // nao fica tentando todo frame
        } finally {
            if (bmp != null) bmp.recycle();
        }
    }

    // =====================================================================
    // Visibilidade / paginacao
    // =====================================================================

    private static boolean visible() {
        TCB t = tcb;
        if (t == null || t._work == null) return false;
        int md = t.md;
        return md == 1014 || (persistent && (md == 1017 || md == 1018));
    }

    private static int currentPage(int count, int per) {
        per = Math.max(1, per);
        int cur = tcb._work[0];
        int[] order = TCBManajer.newMenuOrder;
        int pos = -1;
        if (order != null && cur >= 0 && cur < order.length) pos = order[cur];
        if (pos < 0) {
            // mesmo calculo do menu antigo (personagem 0 sempre conta como desbloqueado)
            int before = 0;
            for (int i = 1; i <= cur && i < TCBManajer.bCharIndex.length; i++) {
                if (TCBManajer.bCharIndex[i] == i) before++;
            }
            pos = before;
        }
        int last = Math.max(0, (count - 1) / per);
        return Math.min(pos / per, last);
    }

    /** map[posicao no menu] = id do personagem (-1 = vazio). null se a ordem ainda nao foi montada. */
    private static int[] buildMap(int count) {
        int[] order = TCBManajer.newMenuOrder;
        if (order == null || count <= 0) return null;
        int[] map = new int[count];
        for (int i = 0; i < count; i++) map[i] = -1;
        for (int id = 0; id < order.length; id++) {
            int p = order[id];
            if (p >= 0 && p < count) map[p] = id;
        }
        return map;
    }

    private static int originX() {
        return areaX != Integer.MIN_VALUE ? areaX : (480 - layoutW) / 2;
    }

    private static int originY() {
        return areaY != Integer.MIN_VALUE ? areaY : (320 - layoutH) / 2;
    }

    // =====================================================================
    // Texturas
    // =====================================================================

    private static int textureOf(GL10 gl, Entry e, String rel, int[] loads, long now) {
        if (e.tex != null && e.tex.GetImage() != 0) return e.tex.GetImage();
        if (loads[0] >= MAX_LOADS_PER_FRAME || now < e.retryAt) return 0;
        if (e.data == null) {
            e.data = readFile(rel);
            if (e.data == null) {
                e.missing = true;
                e.retryAt = now + RETRY_MS;
                return 0;
            }
            e.missing = false;
        }
        loads[0]++;
        if (e.tex == null) e.tex = new AndroidGLTexture();
        boolean ok = false;
        try {
            ok = e.tex.loadTexture(gl, e.data, 0, e.data.length, smooth);
        } catch (Throwable t) {
            t.printStackTrace();
        }
        if (!ok || e.tex.GetImage() == 0) {
            e.data = null;
            e.retryAt = now + RETRY_MS;
            return 0;
        }
        return e.tex.GetImage();
    }

    // =====================================================================
    // Leitura de configuracao
    // =====================================================================

    private static File selectDirFile() {
        File d = Utility.getFile("Config/select");
        if (d.isDirectory()) return d;
        File d2 = Utility.getFile("Config/Select"); // README usa "Select"; Android e case-sensitive
        return d2.isDirectory() ? d2 : d;
    }

    private static String selectDir() {
        return "Config/" + selectDirFile().getName() + "/";
    }

    private static synchronized void refresh() {
        long now = System.currentTimeMillis();
        if (now - lastCheck < REFRESH_MS && cfgStamp != -1L) return;
        lastCheck = now;

        try {
            dump = Utility.Dump();
        } catch (Throwable t) {
            dump = false;
        }

        File cfg = Utility.getFile(CONFIG);
        long stamp = cfg.exists() ? cfg.lastModified() * 31 + cfg.length() : 0L;
        if (stamp != cfgStamp) {
            cfgStamp = stamp;
            parseConfig(cfg);
            iniStamp = -2L; // forca releitura do layout
        }

        String key = selectDir() + layoutName;
        File ini = Utility.getFile(key);
        long s2 = ini.exists() ? ini.lastModified() * 31 + ini.length() : 0L;
        if (s2 != iniStamp || !key.equals(iniKey)) {
            iniStamp = s2;
            iniKey = key;
            parseLayout(ini);
        }

        String ek = selectDir() + elementsName;
        File ef = Utility.getFile(ek);
        long s3 = ef.exists() ? ef.lastModified() * 31 + ef.length() : 0L;
        if (s3 != elemStamp || !ek.equals(elemKey)) {
            elemStamp = s3;
            elemKey = ek;
            parseElements(ek);
        }
    }

    private static String clean(String line) {
        int c = line.indexOf("//");
        if (c >= 0) line = line.substring(0, c);
        c = line.indexOf(';');
        if (c >= 0) line = line.substring(0, c);
        return line.trim();
    }

    private static void parseConfig(File f) {
        boolean u = false, p = false, sm = false, bh = false;
        String lay = "select.ini", bs = "base.png", sel = "selected.png", el = "";
        int ax = Integer.MIN_VALUE, ay = Integer.MIN_VALUE, pad = 0;
        List<String> lines = Utility.cachedLines(CONFIG);
        if (lines != null) {
            for (String raw : lines) {
                String line = clean(raw);
                if (line.length() == 0) continue;
                int sep = line.indexOf('=');
                int sep2 = line.indexOf(':');
                if (sep < 0 || (sep2 >= 0 && sep2 < sep)) sep = sep2;
                if (sep < 0) continue;
                String k = line.substring(0, sep).trim().toLowerCase();
                String v = line.substring(sep + 1).trim().split(";")[0];
                try {
                    if (k.equals("usemenu")) u = v.equalsIgnoreCase("true");
                    else if (k.equals("persistentmenu")) p = v.equalsIgnoreCase("true");
                    else if (k.equals("smooth")) sm = v.equalsIgnoreCase("true");
                    else if (k.equals("layout") && v.length() > 0) lay = v;
                    else if (k.equals("base") && v.length() > 0) bs = v;
                    else if (k.equals("selected") && v.length() > 0) {
                        sel = v.split("\\|")[0].trim();
                        bh = v.toLowerCase().contains("|behind");
                    }
                    else if (k.equals("elements") && v.length() > 0) el = v;
                    else if (k.equals("areax")) ax = Integer.parseInt(v);
                    else if (k.equals("areay")) ay = Integer.parseInt(v);
                    else if (k.equals("padding")) pad = Math.max(0, Integer.parseInt(v));
                } catch (NumberFormatException ignored) {
                }
            }
        }
        boolean changedImages = !bs.equals(baseName) || !sel.equals(selectedName) || sm != smooth;
        useMenu = u;
        persistent = p;
        smooth = sm;
        behindSel = bh;
        elementsName = el;
        layoutName = lay;
        baseName = bs;
        selectedName = sel;
        areaX = ax;
        areaY = ay;
        padding = pad;
        if (changedImages) texturesDirty = true; // draw() (thread GL) descarta as texturas
    }

    private static void parseLayout(File f) {
        int w = 470, h = 240;
        ArrayList<int[]> list = new ArrayList<int[]>();
        if (f.exists()) {
            List<String> lines = Utility.cachedLines(selectDir() + layoutName);
            if (lines != null) {
                for (String raw : lines) {
                    String line = clean(raw);
                    if (line.length() == 0 || line.startsWith("[")) continue;
                    int eq = line.indexOf('=');
                    if (eq < 0) continue;
                    String k = line.substring(0, eq).trim().toLowerCase();
                    String v = line.substring(eq + 1).trim();
                    try {
                        if (k.equals("width")) w = Integer.parseInt(v);
                        else if (k.equals("height")) h = Integer.parseInt(v);
                        else if (k.equals("slot")) {
                            String[] p = v.split(",");
                            if (p.length >= 4) {
                                int[] r = new int[4];
                                for (int i = 0; i < 4; i++) r[i] = Integer.parseInt(p[i].trim());
                                if (r[2] > 0 && r[3] > 0) list.add(r);
                            }
                        }
                    } catch (NumberFormatException ignored) {
                    }
                }
            }
        }
        if (list.isEmpty()) {
            // sem select.ini valido: grade 5x2 padrao (igual ao menu antigo)
            w = 470;
            h = 240;
            int cols = 5, rows = 2, cw = w / cols, ch = h / rows, size = 50;
            for (int r = 0; r < rows; r++)
                for (int c = 0; c < cols; c++)
                    list.add(new int[]{c * cw + (cw - size) / 2, r * ch + (ch - size) / 2, size, size});
        }
        layoutW = w;
        layoutH = h;
        slots = list.toArray(new int[list.size()][]);
    }

    private static void clearTextures() {
        // pode rodar fora da thread GL: so enfileira; o draw() libera os ids GL
        synchronized (graveyard) {
            for (Entry e : icons.values()) if (e.tex != null) graveyard.add(e.tex);
            if (base.tex != null) graveyard.add(base.tex);
            if (selected.tex != null) graveyard.add(selected.tex);
            for (Elem e : elems) e.collect(graveyard);
        }
        icons.clear();
        base.tex = null;
        base.data = null;
        base.retryAt = 0L;
        base.missing = false;
        selected.tex = null;
        selected.data = null;
        selected.retryAt = 0L;
        selected.missing = false;
    }

    private static void drainGraveyard(GL10 gl) {
        synchronized (graveyard) {
            for (AndroidGLTexture t : graveyard) {
                try {
                    t.Dispose(gl);
                } catch (Throwable ignored) {
                }
            }
            graveyard.clear();
        }
    }

    private static byte[] readFile(String rel) {
        File f = Utility.getFile(rel);
        if (!f.isFile()) return null;
        InputStream in = null;
        try {
            in = new FileInputStream(f);
            ByteArrayOutputStream out = new ByteArrayOutputStream((int) Math.max(1024, f.length()));
            byte[] buf = new byte[8192];
            int n;
            while ((n = in.read(buf)) > 0) out.write(buf, 0, n);
            return out.size() > 0 ? out.toByteArray() : null;
        } catch (Exception e) {
            return null;
        } finally {
            try {
                if (in != null) in.close();
            } catch (Exception ignored) {
            }
        }
    }
}
