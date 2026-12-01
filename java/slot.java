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

/**
 * Menu de escolha de slot extra do personagem (roupas/versões alternativas).
 *
 * Lê Config/ExtraSlot.dac, linhas "ACHAR:<id do personagem> ECHAR:<prefixo>=<nome>"
 * e lista só as do personagem atual (LoadData[3]). Sem nenhuma, segue direto.
 *
 * Ao escolher, grava tcbManajer.slotprefix e slotpath (slots/charXX/). Cancelar não muda nada.
 *
 * Uso: slot.slot(ctx);  slot.await();
 */
// "extends Activity" é mantido só por compatibilidade com o AndroidManifest/classe antiga.
public final class slot extends Activity {
    private static final String TAG = "slot";

    public volatile static boolean mshow3 = true;

    private static final MenuKit.Gate gate = new MenuKit.Gate();

    /** Bloqueia a thread do jogo até o menu fechar (substitui o laço vazio com mshow3). */
    public static void await() {
        gate.await();
    }

    /** true enquanto o menu de slot esta aberto (versao nao bloqueante de await()). */
    public static boolean busy() {
        return gate.isBusy();
    }

    public static void slot(final Context context) {
        mshow3 = true;
        gate.begin(); // síncrono: quando este método retorna, o jogo já pode esperar

        final TCBManajer tcbm = Utility.GetGlobalWork().getTCBM();
        final int charId = tcbm.LoadData[3];
        final List<String> prefixes = new ArrayList<String>(); // o que vai para slotprefix
        final List<String> labels = new ArrayList<String>();   // o que aparece na lista

        final String achar = "ACHAR:";
        final String echar = "ECHAR:";
        File dac = AndroidData.getFile(context, "Config/ExtraSlot.dac");
        if (dac.isFile()) {
            BufferedReader br = null;
            try {
                br = new BufferedReader(new FileReader(dac));
                String line;
                while ((line = br.readLine()) != null) {
                    line = line.trim();
                    int e = line.indexOf(echar);
                    if (!line.startsWith(achar) || e < 0) continue;
                    try {
                        int owner = Integer.parseInt(line.substring(achar.length(), e).trim());
                        if (owner != charId) continue;
                    } catch (NumberFormatException ex) {
                        Log.w(TAG, "ExtraSlot.dac: personagem inválido na linha: " + line);
                        continue;
                    }
                    String entry = line.substring(e + echar.length()).trim();
                    int eq = entry.indexOf('=');
                    String prefix = (eq >= 0 ? entry.substring(0, eq) : entry).trim().replaceAll("\\s+", "");
                    String label = eq >= 0 ? entry.substring(eq + 1).trim() : entry;
                    if (prefix.length() == 0) continue;
                    prefixes.add(prefix);
                    labels.add(label.length() == 0 ? prefix : label);
                }
            } catch (IOException ex) {
                Log.w(TAG, "Falha lendo ExtraSlot.dac", ex);
            } finally {
                if (br != null) try { br.close(); } catch (IOException ignored) {}
            }
        }

        if (prefixes.isEmpty()) {
            complete();
            return;
        }

        MenuKit.runOnUi(new Runnable() {
            @Override public void run() {
                try {
                    MenuKit.playSound(context, "select_slot.ogg");
                    boolean shown = ListPicker.show(context, MenuKit.tr("Choose slot", "Escolha o slot"), labels,
                            new ListPicker.Listener() {
                                @Override public void onPick(int index) {
                                    tcbm.slotprefix = prefixes.get(index);
                                    tcbm.slotpath = "slots/char" + Utility.InttoString(2, charId) + "/";
                                    complete();
                                }
                                @Override public void onCancel() { complete(); }
                            });
                    if (!shown) complete();
                } catch (Throwable t) {
                    Log.e(TAG, "Falha ao abrir o menu de slot", t);
                    complete();
                }
            }
        });
    }

    private static void complete() {
        mshow3 = false;
        gate.end();
    }
}
