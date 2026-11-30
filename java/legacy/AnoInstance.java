package com.zue.gd.util.legacy;

import com.gdgohan.tapbattle.apk.Utility;

import java.util.ArrayList;
import java.util.List;

/**
 * Representa um ANO (Act Node) completo.
 * Cada ANO contém:
 *  - prioridade (opcional)
 *  - lista de links (opcional)
 *  - lista de MPTs
 *
 * Esta classe NÃO faz cálculos de flags nem offsets.
 * Ela apenas armazena os dados de forma organizada.
 */
public final class AnoInstance {

    public final int index;

    /** Indica se este ANO realmente existe (entryPtr != -1 no DAC). */
    public boolean used;

    /* ======================================================
       PRIORITY
    ====================================================== */
    public boolean hasPriority;
    public int priority;

    /* ======================================================
       LINKS
    ====================================================== */

    /**
     * Um link de ANO:
     *  BX
     *  BY
     *  FLAG  (4 bits)
     *  ANO   (12 bits)
     */
    public static final class Link {
        public int bx;
        public int by;
        public int flag4;
        public int ano12;
    }

    /** Lista de todos os links deste ANO */
    public final List<Link> links = new ArrayList<Link>();

    /* ======================================================
       MPTS
    ====================================================== */

    /** Todos os MPTs deste ANO (podem existir buracos) */
    public final List<MptInstance> mpts = new ArrayList<MptInstance>();

    public AnoInstance(int index) {
        this.index = index;
    }

    /**
     * Garante que existe um MPT no índice desejado.
     * Se ainda não existe, cria.
     */
    public MptInstance getOrCreateMpt(int mptIndex) {
        while (mpts.size() <= mptIndex) {
            mpts.add(new MptInstance(this, mpts.size()));
        }
        used = true;
        MptInstance m = mpts.get(mptIndex);
        m.used = true;
        return m;
    }

    /* ======================================================
       HELPERS DO ANO
    ====================================================== */

    public void setPriority(int prio) {
        if (prio < -128 || prio > 127)
            throw new IllegalArgumentException("Priority fora do range de byte: " + prio);

        this.hasPriority = true;
        this.priority = prio;
        this.used = true;
    }

    public void addLink(int bx, int by, int flag4, int ano12) {
        if (flag4 < 0 || flag4 > 15)
            throw new IllegalArgumentException("flag4 deve estar no range 0..15 (4 bits)");

        if (ano12 < 0 || ano12 > 4095)
            throw new IllegalArgumentException("ano12 deve estar no range 0..4095 (12 bits)");

        Link l = new Link();
        l.bx = bx;
        l.by = by;
        l.flag4 = flag4;
        l.ano12 = ano12;

        links.add(l);
        used = true;
    }

    /**
     * Quantos MPTs realmente existem (mpt.used == true).
     * O DAC ignora MPTs “vazios”.
     */
    public int getMptCountUsed() {
        int max = 0;
        for (int i = 0; i < mpts.size(); i++) {
            if (mpts.get(i).used) {
                max = i + 1;
            }
        }
        return max;
    }
}