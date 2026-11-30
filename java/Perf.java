package com.gdgohan.tapbattle.apk;

/**
 * Medidor de quadros lentos (opcional). Coloque Profile=true em Config/DebugMode.sav para ligar.
 * Quando um quadro demora mais de 50 ms, registra em logcrash.txt quanto tempo cada parte
 * suspeita gastou naquele quadro. Desligado, o custo é uma comparação por chamada.
 */
final class Perf {
    private Perf() {}

    static final int SETACT = 0, XML = 1, SOUNDLOAD = 2, PLAYSE = 3, ACTREQ = 4;
    private static final String[] NAMES = {"setAct", "xml", "soundLoad", "playSE", "actReq"};
    private static final long[] acc = new long[NAMES.length];
    private static final int[] cnt = new int[NAMES.length];
    private static boolean enabled;
    private static long lastRun;
    private static int frames;
    private static int logged;

    static boolean on() {
        return enabled;
    }

    /** "método:linha md=N" de quem chamou _SetAct (para localizar o criador de um objeto inválido). */
    static String where(int md) {
        StackTraceElement[] st = new Throwable().getStackTrace();
        for (int i = 0; i < st.length; i++) {
            String m = st[i].getMethodName();
            if (!m.startsWith("_SetAct") && !m.equals("where")) {
                return m + ":" + st[i].getLineNumber() + " md=" + md;
            }
        }
        return "?";
    }

    static long t() {
        return enabled ? System.nanoTime() : 0L;
    }

    static void add(int tag, long t0) {
        if (t0 == 0L) return;
        acc[tag] += System.nanoTime() - t0;
        cnt[tag]++;
    }

    /** Chamado no começo de cada quadro (TCBManajer.Run). */
    static void frame() {
        if ((frames++ % 120) == 0) enabled = Utility.DebugProfile();
        if (!enabled) return;
        if ((frames % 60) == 0 && logged < 150) {
            try {
                LogUtil.logDebug("Perf: objsVivos=" + Utility.GetGlobalWork().getTCBM().liveObjects()
                        + " char=" + TCBManajer.LoadData[3] + "/" + TCBManajer.LoadData[4], "logDebug");
                logged++;
            } catch (RuntimeException ignored) {
            }
        }
        long now = System.nanoTime();
        if (lastRun != 0L) {
            long ms = (now - lastRun) / 1000000L;
            if (ms > 50 && logged < 150) {
                StringBuilder sb = new StringBuilder("Perf: quadro=").append(ms).append("ms");
                for (int i = 0; i < NAMES.length; i++) {
                    sb.append(' ').append(NAMES[i]).append('=').append(acc[i] / 1000000L).append("ms/").append(cnt[i]);
                }
                sb.append(" char=").append(TCBManajer.LoadData[3]).append('/').append(TCBManajer.LoadData[4]);
                try {
                    sb.append(" objsVivos=").append(Utility.GetGlobalWork().getTCBM().liveObjects());
                } catch (RuntimeException ignored) {
                }
                LogUtil.logDebug(sb.toString(), "logDebug");
                logged++;
            }
        }
        for (int i = 0; i < acc.length; i++) {
            acc[i] = 0L;
            cnt[i] = 0;
        }
        lastRun = now;
    }
}
