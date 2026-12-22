package com.gdgohan.tapbattle.apk;

import java.io.BufferedReader;
import java.io.File;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.util.HashSet;

/**
 * CPU do Modo História com recursos próprios (StoryMode.ini):
 *
 *   cpu=12            ; id base (status, nível, cartas, textos, combos)
 *   cpuchar=broly     ; opcional: pac exclusivo em Config/Story/broly/ (não aparece na seleção)
 *   cpusub=ssj        ; opcional: CPU já começa na subforma (pasta ou zip dentro do pac)
 *
 * Config/Story/broly/char.pac é obrigatório; chardemo.pac (tela de VS) e charf.pac (nome no HUD)
 * são opcionais: se faltarem, usa os do id base.
 *
 * O id continua sendo um número normal; só o ARQUIVO carregado no lado da CPU muda.
 */
final class StoryChar {
    private StoryChar() {}

    static final String ROOT = "Config/Story/";

    private static volatile int side = -1; // 0/1 = lado da CPU; -1 = desligado
    private static volatile int ch = -1;
    private static volatile String folder;  // null = pac normal do char
    private static volatile String sub;     // null = forma normal

    static void clear() {
        side = -1;
        ch = -1;
        folder = null;
        sub = null;
    }

    static void set(int cpuSide, int baseChar, String charFolder, String subForm) {
        clear();
        if (cpuSide < 0 || cpuSide > 1 || baseChar < 0) return;
        String f = charFolder == null ? null : charFolder.trim().replace('\\', '/');
        if (f != null) {
            if (f.length() == 0 || f.contains("..") || f.startsWith("/")) f = null;
            else if (!exists(ROOT + f + "/char")) {
                LogUtil.log("StoryChar: não achei " + ROOT + f + "/char.pac (usando o char " + baseChar + ")");
                if (Utility.DebugMode2()) Utility.showToast("Story: falta " + ROOT + f + "/char.pac");
                f = null;
            }
        }
        folder = f;
        sub = CharT.normSub(subForm);
        ch = baseChar;
        side = (folder != null || sub != null) ? cpuSide : -1;
    }

    private static boolean exists(String res) {
        return Utility.getFile(res + ".pac").isFile();
    }

    /** slot do ChrGameData: 3/4 lutador, 6/7 chardemo (VS), 27/28 charf (nome no HUD). */
    private static boolean applies(int slot, int charId) {
        return side >= 0 && charId == ch && (slot == 3 + side || slot == 6 + side || slot == 27 + side);
    }

    /** Nome do recurso (sem .pac) a carregar; {@code normal} quando a CPU não tem override. */
    static String resName(int slot, int charId, String normal) {
        if (!applies(slot, charId) || folder == null) return normal;
        String file = slot == 3 + side ? "char" : slot == 6 + side ? "chardemo" : "charf";
        String res = ROOT + folder + "/" + file;
        return exists(res) ? res : normal;
    }

    /** Subforma inicial do slot (só o lutador), ou null. */
    static String subFor(int slot, int charId) {
        return applies(slot, charId) && slot == 3 + side ? sub : null;
    }

    /** true se o lado usa um pac exclusivo: as regras TCHAR (outro char) do id base não valem para ele. */
    static boolean isExclusive(int slot, int charId) {
        return applies(slot, charId) && folder != null;
    }

    /** Identifica o override do slot, para o SetLoad recarregar quando ele muda com o mesmo id. */
    static String tag(int slot, int charId) {
        return applies(slot, charId) ? folder + "|" + sub : "";
    }

    static boolean isStoryRes(String res) {
        return res != null && res.startsWith(ROOT);
    }

    // ---- nomes usados em cpusub= (para o pac normal não misturar os arquivos da subpasta) ----
    private static HashSet<String> subNames;

    static synchronized void invalidateSubNames() { subNames = null; }

    static synchronized boolean isStorySub(String name) {
        if (subNames == null) {
            subNames = new HashSet<String>();
            try {
                InputStream is = ModLoader.openStory(Utility.activ);
                BufferedReader br = new BufferedReader(new InputStreamReader(is));
                try {
                    String line;
                    while ((line = br.readLine()) != null) {
                        line = line.trim();
                        int eq = line.indexOf('=');
                        if (eq < 0 || !line.substring(0, eq).trim().equals("cpusub")) continue;
                        String s = CharT.normSub(line.substring(eq + 1));
                        if (s != null) subNames.add(s);
                    }
                } finally {
                    br.close();
                }
            } catch (Exception e) {
                // sem StoryMode.ini: nada a registrar
            }
        }
        return subNames.contains(name);
    }
}
