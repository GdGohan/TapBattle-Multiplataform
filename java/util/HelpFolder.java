package com.zue.gd.util;

import java.io.File;

/**
 * Pasta "#HELP" (documentação dos HDATs) ao lado dos packs extraídos.
 * Aqui só marca a pasta: ela NUNCA é tratada como pack.
 */
public final class HelpFolder {
    public static final String NAME = "#HELP";

    private HelpFolder() {}

    public static boolean isHelp(File dir) {
        return dir != null && NAME.equalsIgnoreCase(dir.getName());
    }

    /** Garante que a pasta #HELP exista dentro de root (falha silenciosa). */
    public static void garantir(File root) {
        try {
            if (root == null) return;
            File h = new File(root, NAME);
            if (!h.exists()) h.mkdirs();
        } catch (Throwable ignored) {
        }
    }
}
