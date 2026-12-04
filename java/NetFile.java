package com.gdgohan.tapbattle.apk;

/**
 * Um download por vez, sem travar o jogo. No Android Java a loja online é a OnlineStoreActivity e isto não é usado;
 * nos ports em C os overrides (Tools/overrides/NetFile.c) ligam ao tcb_http.c.
 */
public final class NetFile {
    private NetFile() {}

    /** false = este port não baixa arquivos. */
    public static boolean netAvailable() { return false; }

    /** Começa a baixar (url http/https ou caminho local) para path; abandona o download anterior. */
    public static void netBegin(String url, String path) {}

    /** 0 = baixando, 1 = salvo em path, -1 = falhou, 2 = nenhum download. Os resultados 1 e -1 aparecem uma vez. */
    public static int netState() { return 2; }

    public static void netCancel() {}

    /** Recorta o quadrado (x, y, size) da imagem src e grava em dst como PNG: o ícone do personagem na loja. */
    public static void saveIcon(String src, String dst, int x, int y, int size) {}
}
