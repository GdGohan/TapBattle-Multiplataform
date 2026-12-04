package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Color;
import android.widget.TextView;

import java.util.ArrayList;

/**
 * Telas que no Android são Activities e nos ports em C rodam dentro do próprio jogo
 * (Tools/overrides/AndroidGLView.c): sala de música e loja.
 */
public final class PortMenu {
    private PortMenu() {}

    static TextView playing;

    /** Lista as músicas bgm_XX.ogg da pasta assets; tocar num item troca a música. */
    public static void musicRoom() {
        final Context ctx = Utility.activ;
        playing = null;
        ArrayList<TextView> b = new ArrayList<TextView>();
        b.add(backButton(ctx));
        for (int i = 0; i < 100; i++) {
            final String name = "bgm_" + Utility.InttoString(2, i);
            if (!Utility.checkFile(ctx, name + ".ogg")) continue;
            b.add(song(ctx, name, b.size()));
        }
        showMenu(ctx, ExtraModes.tr("Sala de Música", "Music Room"), b);
    }

    static TextView song(final Context ctx, final String name, int number) {
        final TextView[] self = new TextView[1];
        self[0] = ExtraModes.button(ctx, ExtraModes.tr("Música ", "Track ") + number, new Runnable() {
            public void run() {
                playSong(ctx, name, self[0]);
            }
        });
        return self[0];
    }

    static void playSong(Context ctx, String name, TextView item) {
        if (playing != null) playing.setTextColor(Color.WHITE);
        if (playing == item) {
            SoundEffect.getInstance().stopBgm();
            playing = null;
            return;
        }
        float vol = (float) (TCBManajer.ConfigData[2] & 255) / 100.0F * 0.7F;
        SoundEffect.getInstance().playBgm2(ctx, name, vol, true);
        item.setTextColor(0xFFFFD34D);
        playing = item;
    }

    static final double DAILY_BONUS = 0.2;
    static final int FIRST_CARD = 46;

    /** Loja: personagens e cartas em troca de Zeni, com os textos e preços de Store/*.txt (mesmas regras de CharStore). */
    public static void store() {
        final Context ctx = Utility.activ;
        Utility.loadZeni();
        ArrayList<TextView> b = new ArrayList<TextView>();
        b.add(backButton(ctx));
        if (!bonusTaken()) {
            b.add(ExtraModes.button(ctx, ExtraModes.tr("Bônus diário: +", "Daily bonus: +") + zeni(DAILY_BONUS), new Runnable() {
                public void run() {
                    takeBonus();
                    store();
                }
            }));
        }
        if (NetFile.netAvailable()) {
            b.add(ExtraModes.button(ctx, ExtraModes.tr("Loja online", "Online store"), new Runnable() {
                public void run() {
                    OnlineStore.showCatalog();
                }
            }));
        }
        ArrayList<String> text = ExtraModes.readLines("Store/CharDescription.txt");
        ArrayList<String> value = ExtraModes.readLines("Store/CharValues.txt");
        for (int i = 0; i < touhouflowerstap.totalchars; i++) {
            if (ExtraModes.charExists(i)) b.add(item(ctx, false, i, line(text, i), price(value, i)));
        }
        text = ExtraModes.readLines("Store/CardDescription.txt");
        value = ExtraModes.readLines("Store/CardValues.txt");
        for (int i = 0; i < text.size(); i++) {
            int id = FIRST_CARD + i;
            if (Utility.checkFile(ctx, "card" + Utility.InttoString(3, id) + ".pac")) b.add(item(ctx, true, id, line(text, i), price(value, i)));
        }
        showMenu(ctx, ExtraModes.tr("Loja", "Store") + "  -  " + zeni(TCBManajer.Zeni), b);
    }

    static TextView item(final Context ctx, final boolean card, final int id, String text, final double cost) {
        int bar = text.indexOf('|');
        String title = bar >= 0 ? text.substring(0, bar) : text;
        if (title.length() == 0) title = (card ? ExtraModes.tr("Carta ", "Card ") : ExtraModes.tr("Personagem ", "Character ")) + id;
        final String name = title;
        final String desc = bar >= 0 ? text.substring(bar + 1) : "";
        final boolean owned = owned(card, id);
        TextView t = ExtraModes.button(ctx, name + "  -  " + (owned ? ExtraModes.tr("desbloqueado", "unlocked") : zeni(cost)), new Runnable() {
            public void run() {
                if (!owned) confirm(ctx, card, id, name, desc, cost);
            }
        });
        if (owned) t.setAlpha(0.45f);
        return t;
    }

    static void confirm(Context ctx, final boolean card, final int id, String name, String desc, final double cost) {
        ArrayList<TextView> b = new ArrayList<TextView>();
        if (desc.length() > 0) b.add(ExtraModes.label(ctx, desc, 15, Color.WHITE, false));
        if (TCBManajer.Zeni >= cost) {
            b.add(ExtraModes.button(ctx, ExtraModes.tr("Desbloquear por ", "Unlock for ") + zeni(cost), new Runnable() {
                public void run() {
                    buy(card, id, cost);
                    store();
                }
            }));
        } else {
            b.add(ExtraModes.label(ctx, ExtraModes.tr("Zeni insuficiente: custa ", "Not enough zeni: costs ") + zeni(cost), 15, Color.WHITE, false));
        }
        b.add(ExtraModes.button(ctx, ExtraModes.tr("Voltar", "Back"), new Runnable() {
            public void run() {
                store();
            }
        }));
        showMenu(ctx, name, b);
        ExtraModes.backAction = new Runnable() {
            public void run() {
                store();
            }
        };
    }

    static boolean owned(boolean card, int id) {
        TCBManajer t = Utility.GetGlobalWork().getTCBM();
        return card ? t.isCardUnlocked(id) : t.isCharUnlocked(id);
    }

    static void buy(boolean card, int id, double cost) {
        if (owned(card, id) || TCBManajer.Zeni < cost) return;
        addZeni(-cost);
        TCBManajer t = Utility.GetGlobalWork().getTCBM();
        if (card) t.UnlockCardFromZeni(id);
        else t.UnlockCharFromZeni(id);
    }

    static void addZeni(double v) {
        TCBManajer.Zeni = Math.round((TCBManajer.Zeni + v) * 100.0) / 100.0;
        Utility.saveZeni(TCBManajer.Zeni);
    }

    static String today() {
        return "" + (int) (System.currentTimeMillis() / 8.64E7);
    }

    static boolean bonusTaken() {
        ArrayList<String> l = ExtraModes.readLines("Config/StoreBonus.sav");
        return l.size() > 0 && l.get(0).trim().equals(today());
    }

    static void takeBonus() {
        if (bonusTaken()) return;
        ExtraModes.writeText("Config/StoreBonus.sav", today());
        addZeni(DAILY_BONUS);
    }

    static String line(ArrayList<String> l, int i) {
        return i < l.size() ? l.get(i).trim() : "";
    }

    static double price(ArrayList<String> l, int i) {
        try {
            return Double.parseDouble(line(l, i));
        } catch (Exception e) {
            return 0;
        }
    }

    static String zeni(double v) {
        int cents = (int) Math.round(v * 100.0);
        String s = "" + cents / 100;
        if (cents % 100 != 0) s += "." + cents / 10 % 10 + (cents % 10 != 0 ? "" + cents % 10 : "");
        return s + " Zeni";
    }

    static TextView backButton(Context ctx) {
        return ExtraModes.button(ctx, ExtraModes.tr("Voltar", "Back"), new Runnable() {
            public void run() {
                leaveMenu();
            }
        });
    }

    static void showMenu(Context ctx, String title, ArrayList<TextView> b) {
        ExtraModes.closeDialog();
        ExtraModes.backAction = new Runnable() {
            public void run() {
                leaveMenu();
            }
        };
        ExtraModes.setContent(ctx, ExtraModes.menuLayout(ctx, title, b));
    }

    static void leaveMenu() {
        playing = null;
        ExtraModes.backAction = null;
        ExtraModes.closeDialog();
        SoundEffect.getInstance().stopBgm();
        TCBManajer.iPlayBGMNo = -1;          // a próxima tela do jogo volta a tocar a música dela
        Utility.GetGlobalWork().glview.SmapEnd();
    }
}
