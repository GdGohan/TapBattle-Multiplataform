package com.gdgohan.tapbattle.apk;

import java.util.ArrayDeque;
import java.util.HashMap;
import java.util.LinkedHashSet;

/**
 * Cache das formas (transformações) dos lutadores.
 *
 * Todo o trabalho pesado (ler o arquivo, decodificar e SUBIR TEXTURAS no GL) acontece UMA vez, na
 * tela de loading, na thread GL (rebuild). Durante a luta a troca de personagem é só trocar o
 * ponteiro de ChrGameData[slot] na thread do jogo: sem arquivo, sem GL, sem executor/Handler e sem
 * nenhuma outra thread tocando nos dados — por isso não há concorrência com o código antigo.
 *
 * Regra de ouro: só a thread do jogo (GL) chama rebuild()/get()/remember().
 */
final class FormCache {
    private FormCache() {}

    private static final HashMap<String, GameData> map = new HashMap<String, GameData>();
    /** Subforma (pasta dentro do pac) em uso por slot (3 = P1, 4 = P2); null = forma normal. */
    private static final String[] curSub = new String[5];
    /** Personagem cuja forma está em uso por slot; guardado com +1 (0 = o próprio LoadData, que não muda na transformação). */
    private static final int[] curCh = new int[5];
    private static boolean ready;

    /** Chave: slot|char|subforma. subforma null = char externo / forma base. */
    private static String key(int slot, int ch, String sub) { return slot + "|" + ch + "|" + (sub == null ? "" : sub); }

    static synchronized boolean isReady() { return ready; }

    static synchronized boolean has(int slot, int ch) { return has(slot, ch, null); }
    static synchronized boolean has(int slot, int ch, String sub) { return map.containsKey(key(slot, ch, sub)); }

    static synchronized GameData get(int slot, int ch) { return get(slot, ch, null); }
    static synchronized GameData get(int slot, int ch, String sub) { return map.get(key(slot, ch, sub)); }

    static synchronized String curSub(int slot) { return slot >= 0 && slot < curSub.length ? curSub[slot] : null; }
    static synchronized void setCurSub(int slot, String sub) { if (slot >= 0 && slot < curSub.length) curSub[slot] = sub; }
    /** Personagem em uso: depois de 0 virar 9, devolve 9. É com ele que as regras e os combos comparam. */
    static synchronized int curChar(int slot) { return curCh[slot] > 0 ? curCh[slot] - 1 : TCBManajer.LoadData[slot]; }
    static synchronized void setCurChar(int slot, int ch) { curCh[slot] = ch + 1; }
    /** Troca de lado (Swap): a forma acompanha o GameData. */
    static synchronized void swapCurSub() {
        String t = curSub[3]; curSub[3] = curSub[4]; curSub[4] = t;
        int c = curCh[3]; curCh[3] = curCh[4]; curCh[4] = c;
    }

    /** Guarda a forma que está saindo de cena, para voltar a ela sem recarregar nada. */
    static synchronized void remember(int slot, int ch, GameData gd) { remember(slot, ch, curSub(slot), gd); }
    static synchronized void remember(int slot, int ch, String sub, GameData gd) {
        if (gd == null || ch < 0) return;
        String k = key(slot, ch, sub);
        if (!map.containsKey(k)) map.put(k, gd);
    }

    /** Libera tudo (dispose é idempotente, então objetos já liberados pelo fluxo normal não dão problema). */
    static synchronized void clear(GlobalWork gw) {
        for (GameData gd : map.values()) {
            try {
                if (gd != null) gd.Dispose(gw);
            } catch (RuntimeException e) {
                LogUtil.log("FormCache.clear: " + e);
            }
        }
        map.clear();
        curSub[3] = curSub[4] = null;
        curCh[3] = curCh[4] = 0;
        ready = false;
    }

    /**
     * Pré-carrega, para o lutador do slot 3 (P1) e do slot 4 (P2), todas as formas alcançáveis
     * pelas regras de Config/CharTransformation.dac (cadeias e SUBCHAR incluídos).
     * Chamar DEPOIS da escolha de slot/skin (slot.await()), pois o caminho do recurso depende dela.
     */
    static synchronized void rebuild(GlobalWork gw, TCBManajer t, int p1, int p2) {
        clear(gw);
        try {
            load(gw, t, 3, p1);
            load(gw, t, 4, p2);
        } catch (RuntimeException e) {
            Utility.showToast("FormCache: " + e);
            LogUtil.log("FormCache.rebuild: " + e);
        }
        ready = true;
    }

    // ---- rebuild INCREMENTAL: uma forma por chamada, para a tela de loading seguir desenhando entre elas ----
    private static final java.util.ArrayList<Object[]> pend = new java.util.ArrayList<Object[]>();
    private static int pendPos;

    /** Comeca um rebuild em etapas (substitui rebuild() na tela de loading). Nao carrega nada ainda. */
    static synchronized void beginRebuild(GlobalWork gw, TCBManajer t, int p1, int p2) {
        clear(gw);
        pend.clear();
        pendPos = 0;
        try {
            addPending(3, p1);
            addPending(4, p2);
        } catch (RuntimeException e) {
            Utility.showToast("FormCache: " + e);
            LogUtil.log("FormCache.beginRebuild: " + e);
        }
    }

    private static void addPending(int slot, int base) {
        if (base < 0) return;
        boolean exclusive = StoryChar.isExclusive(slot, base);
        for (CharT.Form form : CharT.formNodesFor(base, StoryChar.subFor(slot, base))) {
            if (exclusive && form.ch != base) continue; // pac exclusivo do Story: só subformas dele
            pend.add(new Object[]{Integer.valueOf(slot), form});
        }
        // modo equipe: os outros integrantes do time e as transformações deles
        for (Integer c : TeamMode.membersExcept(slot - 3, base)) {
            pend.add(new Object[]{Integer.valueOf(slot), new CharT.Form(c.intValue(), null)});
            for (CharT.Form form : CharT.formNodesFor(c.intValue())) pend.add(new Object[]{Integer.valueOf(slot), form});
        }
    }

    /** Carrega UMA forma. true = terminou (ready ligado). Chamar uma vez por frame ate retornar true. */
    static synchronized boolean stepRebuild(GlobalWork gw, TCBManajer t) {
        if (pendPos < pend.size()) {
            Object[] it = pend.get(pendPos++);
            try {
                loadOne(gw, t, ((Integer) it[0]).intValue(), (CharT.Form) it[1]);
            } catch (RuntimeException e) {
                Utility.showToast("FormCache: " + e);
                LogUtil.log("FormCache.stepRebuild: " + e);
            }
        }
        if (pendPos >= pend.size()) {
            pend.clear();
            pendPos = 0;
            ready = true;
            return true;
        }
        return false;
    }

    private static void loadOne(GlobalWork gw, TCBManajer t, int slot, CharT.Form form) {
        String k = key(slot, form.ch, form.sub);
        if (map.containsKey(k)) return;
        GameData gd = t.initGameData(gw, form.ch, form.sub, slot);
        if (gd != null && gd.getData(0) != null) map.put(k, gd);
        else LogUtil.log("FormCache: falhou ao carregar forma " + form + " (slot " + slot + ")");
    }

    private static void load(GlobalWork gw, TCBManajer t, int slot, int base) {
        if (base < 0) return;
        for (CharT.Form form : CharT.formNodesFor(base)) {
            String k = key(slot, form.ch, form.sub);
            if (map.containsKey(k)) continue;
            // subforma = pasta dentro do pac do char; senão, o pac do char externo
            GameData gd = t.initGameData(gw, form.ch, form.sub, slot);
            if (gd != null && gd.getData(0) != null) map.put(k, gd);
            else LogUtil.log("FormCache: falhou ao carregar forma " + form + " (slot " + slot + ")");
        }
    }

    /** Fecho transitivo das formas de {@code base} (A->B, B->C ...), útil para testes. */
    static LinkedHashSet<Integer> closure(int base, java.util.List<int[]> edges) {
        LinkedHashSet<Integer> out = new LinkedHashSet<Integer>();
        ArrayDeque<Integer> q = new ArrayDeque<Integer>();
        LinkedHashSet<Integer> seen = new LinkedHashSet<Integer>();
        seen.add(base);
        q.add(base);
        while (!q.isEmpty()) {
            int a = q.poll();
            for (int[] e : edges) {
                if (e[0] == a && seen.add(e[1])) {
                    out.add(e[1]);
                    q.add(e[1]);
                }
            }
        }
        return out;
    }
    
    static synchronized void resetSubChars() {
        curSub[3] = null;
        curSub[4] = null;
        curCh[3] = 0;
        curCh[4] = 0;
    }
}
