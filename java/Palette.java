package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.Context;
import android.util.Log;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.atomic.AtomicReferenceArray;

/**
 * Menu de escolha de paleta alternativa (personagem ou cenário).
 *
 * Lê Config/AltPalette.dac, linhas "PREFIXO##:valor" (ex.: "CHAR05:alt1=Gi azul").
 * Se não houver nenhuma paleta para o item, não mostra nada e segue direto.
 *
 * Resultado em Palette.slot[s] para cada s de {@code i}:
 *   valor escolhido | "cancel" (jogador fechou) | "" (sem paletas)
 *
 * Uso: Palette.load(ctx, "Char", new int[]{slot}, charId);  Palette.await();
 */
// "extends Activity" é mantido só por compatibilidade com o AndroidManifest/classe antiga.
public final class Palette extends Activity {
    private static final String TAG = "Palette";

    public volatile static boolean mshow3 = true;
    public volatile static AtomicReferenceArray<String> slot = new AtomicReferenceArray<>(31);
    public volatile static boolean z2 = false;
    public volatile static boolean first = false;

    private static final MenuKit.Gate gate = new MenuKit.Gate();

    /** Bloqueia a thread do jogo até o menu fechar (substitui o laço vazio com mshow3). */
    public static void await() {
        gate.await();
    }

    public static void load(final Context context, final String prefix, final int[] i, final int i2) {
        mshow3 = true;
        gate.begin(); // síncrono: quando este método retorna, o jogo já pode esperar

        // 1) Lê o arquivo aqui mesmo: sem paletas não precisa nem de interface.
        final String tag = prefix.toUpperCase() + Utility.InttoString(2, i2) + ":";
        final boolean isChar = prefix.equals("Char");
        final List<String> values = new ArrayList<String>(); // o que vai para Palette.slot
        final List<String> labels = new ArrayList<String>(); // o que aparece na lista

        File dac = AndroidData.getFile(context, "Config/AltPalette.dac");
        if (dac.isFile()) {
            BufferedReader br = null;
            try {
                br = new BufferedReader(new FileReader(dac));
                String line;
                while ((line = br.readLine()) != null) {
                    line = line.trim();
                    if (!line.startsWith(tag)) continue;
                    String raw = line.substring(tag.length()).trim();
                    String value = raw.replaceAll("\\s+", "");
                    if (value.length() == 0) continue;
                    if (!z2 && isChar) { // a primeira paleta listada é a padrão do personagem
                        TCBManajer.charPalette = value;
                        z2 = true;
                        first = true;
                    }
                    int eq = raw.indexOf('=');
                    String label = eq >= 0 ? raw.substring(eq + 1).trim() : raw;
                    values.add(value);
                    labels.add(label.length() == 0 ? value : label);
                }
            } catch (IOException e) {
                Log.w(TAG, "Falha lendo AltPalette.dac", e);
            } finally {
                if (br != null) try { br.close(); } catch (IOException ignored) {}
            }
        }

        if (values.isEmpty()) {
            complete(i, "");
            return;
        }

        // 2) Mostra a lista na thread de UI.
        final String title = prefix.equals("Char") ? MenuKit.tr("Choose palette", "Escolha a paleta")
                : prefix.equals("Back") ? MenuKit.tr("Choose stage palette", "Escolha a paleta do cenário")
                : MenuKit.tr("Choose palette", "Escolha a paleta");
        MenuKit.runOnUi(new Runnable() {
            @Override public void run() {
                try {
                    MenuKit.playSound(context, "select_color.ogg");
                    boolean shown = ListPicker.show(context, title, labels, new ListPicker.Listener() {
                        @Override public void onPick(int index) { complete(i, values.get(index)); }
                        @Override public void onCancel()        { complete(i, "cancel"); }
                    });
                    if (!shown) complete(i, ""); // sem Activity: segue com a paleta padrão
                } catch (Throwable t) {
                    Log.e(TAG, "Falha ao abrir o menu de paleta", t);
                    complete(i, "");
                }
            }
        });
    }

    private static void complete(int[] slots, String result) {
        for (int s : slots) slot.set(s, result); // primeiro o resultado...
        mshow3 = false;                          // ...depois libera quem espera
        gate.end();
    }
}
