package com.gdgohan.tapbattle.apk;

/**
 * Profundidade por camada (estereo: 3D do 3DS, VR lado a lado, OpenXR). O laco de desenho do jogo informa a camada (prio)
 * de cada objeto antes de desenha-lo; no Android Java nao ha estereo e estas chamadas nao fazem nada. No port C os
 * overrides (Tools/overrides/Stereo.c) ligam isto ao gles_stereo.c, que repete o quadro por olho com o deslocamento de
 * cada camada.
 */
public final class Stereo {
    private Stereo() {}

    /** Proximos desenhos pertencem a um objeto com esta prioridade (fundo 12..14, lutadores ~126..150, HUD 299+). */
    public static void layer(int prio) {}

    /** Proximos desenhos ficam no plano da tela (menus, HUD externo, fim do quadro). */
    public static void screen() {}

    /** true = este objeto e do cenario da luta e a camera do aparelho aparece no lugar dele (nao desenhar). */
    public static boolean coversBack(int prio, int acttype, int flags) { return false; }

    /** Camera no cenario: -1 = este port nao tem camera; 0 = desligada, 1 = traseira, 2 = frontal. */
    public static int cameraMode() { return -1; }

    public static void nextCamera() {}

    /** VR: -1 = este port nao tem; 0 = desligado, 1 = oculos de celular, 2 = lado a lado (TV 3D), 3 = OpenXR. */
    public static int vrMode() { return -1; }

    public static void nextVr() {}

    /** Arena no mundo (giroscopio/visor): -1 = nao tem; 0 = desligada, 1 = distante (lutadores longe), 2 = media, 3 = grande. */
    public static int anchorMode() { return -1; }

    public static void nextAnchor() {}
}
