package com.gdgohan.tapbattle.apk;

import android.app.AlertDialog;
import android.content.Context;
import android.content.DialogInterface;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.Color;
import android.graphics.drawable.BitmapDrawable;
import android.media.MediaPlayer;
import android.os.Handler;
import android.os.Looper;
import android.view.Gravity;
import android.view.View;
import android.widget.Button;
import android.widget.FrameLayout;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.SeekBar;
import android.widget.TextView;

import java.util.ArrayList;

/**
 * Telas que no Android são Activities e nos ports em C rodam dentro do próprio jogo
 * (Tools/overrides/AndroidGLView.c): sala de música (smap / musicroom.xml) e loja (CharStore / smap_main.xml).
 */
public final class PortMenu {
    private PortMenu() {}

    static final int FILL = LinearLayout.LayoutParams.MATCH_PARENT;
    static final int WRAP = LinearLayout.LayoutParams.WRAP_CONTENT;

    /** Muda a cada tela: respostas atrasadas (download, relógio) comparam antes de mexer em uma tela que já fechou. */
    static int pageId;
    /** Imagens da tela atual, liberadas quando outra entra no lugar. */
    static ArrayList<Bitmap> pictures = new ArrayList<Bitmap>();

    static Bitmap keep(Bitmap b) {
        if (b != null) pictures.add(b);
        return b;
    }

    /** Começa uma tela nova e devolve as imagens da anterior, para showPage liberar depois da troca. */
    static ArrayList<Bitmap> newPage() {
        ArrayList<Bitmap> old = pictures;
        pictures = new ArrayList<Bitmap>();
        windowParts = new Bitmap[WINDOW_SLOTS * 3];
        pageId++;
        return old;
    }

    static void showPage(Context ctx, View content, ArrayList<Bitmap> old, Runnable back) {
        ExtraModes.backAction = back;
        ExtraModes.setContent(ctx, content);
        for (int i = 0; i < old.size(); i++) old.get(i).recycle();
    }

    static LinearLayout.LayoutParams box(Context ctx, int w, int h, int left, int right) {
        LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(w > 0 ? ExtraModes.dp(ctx, w) : w, h > 0 ? ExtraModes.dp(ctx, h) : h);
        p.setMargins(ExtraModes.dp(ctx, left), 0, ExtraModes.dp(ctx, right), 0);
        return p;
    }

    static LinearLayout linear(Context ctx, boolean vertical) {
        LinearLayout l = new LinearLayout(ctx);
        l.setOrientation(vertical ? LinearLayout.VERTICAL : LinearLayout.HORIZONTAL);
        return l;
    }

    static void picture(Context ctx, View v, String path, int color) {
        Bitmap b = keep(ExtraModes.loadBitmap(path));
        if (b != null) v.setBackground(new BitmapDrawable(ctx.getResources(), b));
        else v.setBackgroundColor(color);
    }

    // ------------------------------------------------------------------ sala de música

    static View playing;
    static View room;
    static SeekBar seek;
    static Handler seekHandler;
    static Runnable seekTick;

    /** Mesma disposição do musicroom.xml: 00 a 04 em linha, duas colunas e a barra da música. */
    public static void musicRoom() {
        final Context ctx = Utility.activ;
        ArrayList<Bitmap> old = newPage();
        playing = null;
        LinearLayout row = linear(ctx, false);
        row.setPadding(ExtraModes.dp(ctx, 8), ExtraModes.dp(ctx, 8), ExtraModes.dp(ctx, 8), ExtraModes.dp(ctx, 8));
        picture(ctx, row, "Config/MusicRoom/back2.jpg", 0xFF3A1E10);
        room = row;
        for (int i = 0; i <= 4; i++) addSong(ctx, row, i);
        LinearLayout left = linear(ctx, true);
        addSong(ctx, left, 5);
        for (int i = 13; i <= 16; i++) addSong(ctx, left, i);
        left.addView(plainButton(ctx, "Next", new Runnable() {
            public void run() {
                musicList();
            }
        }), box(ctx, WRAP, WRAP, 0, 0));
        row.addView(left, box(ctx, WRAP, FILL, 8, 8));
        LinearLayout right = linear(ctx, true);
        for (int i = 6; i <= 11; i++) addSong(ctx, right, i);
        addSeekBar(ctx, right);
        right.addView(plainButton(ctx, "Exit", new Runnable() {
            public void run() {
                leaveMenu();
            }
        }), box(ctx, WRAP, WRAP, 0, 0));
        LinearLayout.LayoutParams rp = new LinearLayout.LayoutParams(0, FILL, 1f);
        row.addView(right, rp);
        showPage(ctx, row, old, new Runnable() {
            public void run() {
                leaveMenu();
            }
        });
    }

    static Button plainButton(Context ctx, String text, final Runnable action) {
        Button b = new Button(ctx);
        b.setText(text);
        b.setTextSize(12f);
        b.setTextColor(Color.BLACK);
        b.setPadding(ExtraModes.dp(ctx, 8), ExtraModes.dp(ctx, 8), ExtraModes.dp(ctx, 8), ExtraModes.dp(ctx, 8));
        b.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                action.run();
            }
        });
        return b;
    }

    static void addSong(final Context ctx, LinearLayout to, int number) {
        final String name = "bgm_" + Utility.InttoString(2, number);
        final Button[] self = new Button[1];
        self[0] = plainButton(ctx, name, new Runnable() {
            public void run() {
                playSong(ctx, name, self[0]);
            }
        });
        self[0].setAlpha(0.75f);
        to.addView(self[0], box(ctx, WRAP, WRAP, 0, 0));
    }

    static void addSeekBar(Context ctx, LinearLayout to) {
        seek = new SeekBar(ctx);
        seek.setOnSeekBarChangeListener(new SeekBar.OnSeekBarChangeListener() {
            public void onProgressChanged(SeekBar bar, int progress, boolean fromUser) {
                MediaPlayer mp = SoundEffect.getInstance().mp;
                if (fromUser && mp != null && playing != null) mp.seekTo(progress);
            }

            public void onStartTrackingTouch(SeekBar bar) {
            }

            public void onStopTrackingTouch(SeekBar bar) {
            }
        });
        to.addView(seek, box(ctx, FILL, WRAP, 0, 0));
    }

    static void playSong(Context ctx, String name, View item) {
        if (!Utility.checkFile(ctx, name + ".ogg")) return;
        if (playing == item) {
            SoundEffect.getInstance().stopBgm();
            playing = null;
            return;
        }
        float vol = (float) (TCBManajer.ConfigData[2] & 255) / 100.0F * 0.7F;
        SoundEffect.getInstance().playBgm2(ctx, name, vol, true);
        playing = item;
        seek.setMax(SoundEffect.getInstance().mp.getDuration());
        if (room != null) {
            ArrayList<Bitmap> old = pictures;
            pictures = new ArrayList<Bitmap>();
            picture(ctx, room, "Config/MusicRoom/" + name + ".jpg", 0xFF3A1E10);
            for (int i = 0; i < old.size(); i++) old.get(i).recycle();
        }
        followSong(pageId);
    }

    static int seekPage;

    static void followSong(int page) {
        seekPage = page;
        if (seekHandler == null) {
            seekHandler = new Handler(Looper.getMainLooper());
            seekTick = new Runnable() {
                public void run() {
                    moveSeekBar();
                }
            };
        }
        seekHandler.removeCallbacks(seekTick);
        seekHandler.postDelayed(seekTick, 250);
    }

    static void moveSeekBar() {
        if (seekPage != pageId || playing == null) return;
        seek.setProgress(SoundEffect.getInstance().mp.getCurrentPosition());
        seekHandler.postDelayed(seekTick, 250);
    }

    /** Botão Next (MusicPlayerActivity): barra em cima e a lista de todas as músicas. */
    static void musicList() {
        final Context ctx = Utility.activ;
        ArrayList<Bitmap> old = newPage();
        SoundEffect.getInstance().stopBgm();
        playing = null;
        room = null;
        LinearLayout root = linear(ctx, true);
        picture(ctx, root, "Store/ui_back.png", 0xFF0B2A4A);
        addSeekBar(ctx, root);
        LinearLayout list = linear(ctx, true);
        list.setBackgroundColor(0x80FFFFFF);
        for (int i = 0; i < 100; i++) {
            final String name = "bgm_" + Utility.InttoString(2, i);
            if (!Utility.checkFile(ctx, name + ".ogg")) continue;
            final TextView[] self = new TextView[1];
            self[0] = ExtraModes.label(ctx, name + ".ogg", 16, Color.BLACK, false);
            self[0].setGravity(Gravity.LEFT);
            self[0].setPadding(ExtraModes.dp(ctx, 12), ExtraModes.dp(ctx, 10), ExtraModes.dp(ctx, 12), ExtraModes.dp(ctx, 10));
            self[0].setOnClickListener(new View.OnClickListener() {
                public void onClick(View v) {
                    playSong(ctx, name, self[0]);
                }
            });
            list.addView(self[0], box(ctx, FILL, WRAP, 0, 0));
        }
        ScrollView sv = new ScrollView(ctx);
        sv.addView(list, new ScrollView.LayoutParams(FILL, WRAP));
        root.addView(sv, new LinearLayout.LayoutParams(FILL, 0, 1f));
        root.addView(plainButton(ctx, "Exit", new Runnable() {
            public void run() {
                leaveMusicList();
            }
        }), box(ctx, WRAP, WRAP, 0, 0));
        showPage(ctx, root, old, new Runnable() {
            public void run() {
                leaveMusicList();
            }
        });
    }

    static void leaveMusicList() {
        SoundEffect.getInstance().stopBgm();
        musicRoom();
    }

    // ------------------------------------------------------------------ loja

    static final double DAILY_BONUS = 0.2;
    static final int FIRST_CARD = 46;

    /** Barra de cima da loja: "SHOP" à esquerda e os botões à direita. */
    static LinearLayout shopBar(Context ctx) {
        LinearLayout bar = linear(ctx, false);
        bar.setGravity(Gravity.CENTER_VERTICAL);
        picture(ctx, bar, "Store/ui_bar.png", 0xFF0B2A4A);
        bar.addView(ExtraModes.label(ctx, "SHOP", 16, Color.WHITE, false), box(ctx, WRAP, WRAP, 10, 0));
        bar.addView(new View(ctx), new LinearLayout.LayoutParams(0, 1, 1f));
        return bar;
    }

    static void addBarButton(Context ctx, LinearLayout bar, String text, int width, final Runnable action) {
        TextView b = ExtraModes.label(ctx, text, 16, Color.WHITE, false);
        picture(ctx, b, "Store/ui_button_base.png", 0xFF39506B);
        b.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                action.run();
            }
        });
        bar.addView(b, box(ctx, width, 36, 0, 10));
    }

    /** Loja: personagens e cartas em troca de Zeni, com os textos e preços de Store/*.txt (mesmas regras de CharStore). */
    public static void store() {
        final Context ctx = Utility.activ;
        Utility.loadZeni();
        ArrayList<Bitmap> old = newPage();
        LinearLayout root = linear(ctx, true);
        LinearLayout bar = shopBar(ctx);
        if (NetFile.netAvailable()) {
            addBarButton(ctx, bar, "Online Store", 110, new Runnable() {
                public void run() {
                    OnlineStore.showCatalog();
                }
            });
        }
        addBarButton(ctx, bar, "Daily Bonus", 110, new Runnable() {
            public void run() {
                if (bonusTaken()) {
                    Utility.showToast("Daily bonus already collected!");
                    return;
                }
                takeBonus();
                store();
                Utility.showToast("Daily bonus collected: 0.2 Zeni!");
            }
        });
        addBarButton(ctx, bar, "Exit", 55, new Runnable() {
            public void run() {
                leaveMenu();
            }
        });
        bar.addView(ExtraModes.label(ctx, zeni(TCBManajer.Zeni), 16, Color.WHITE, false), box(ctx, WRAP, WRAP, 0, 10));
        root.addView(bar, box(ctx, FILL, 42, 0, 0));

        LinearLayout list = linear(ctx, true);
        ArrayList<String> text = ExtraModes.readLines("Store/CharDescription.txt");
        ArrayList<String> value = ExtraModes.readLines("Store/CharValues.txt");
        for (int i = 0; i < touhouflowerstap.totalchars; i++) {
            if (ExtraModes.charExists(i)) addItem(ctx, list, false, i, line(text, i), price(value, i));
        }
        text = ExtraModes.readLines("Store/CardDescription.txt");
        value = ExtraModes.readLines("Store/CardValues.txt");
        for (int i = 0; i < text.size(); i++) {
            int id = FIRST_CARD + i;
            if (Utility.checkFile(ctx, "card" + Utility.InttoString(3, id) + ".pac")) addItem(ctx, list, true, id, line(text, i), price(value, i));
        }
        ScrollView sv = new ScrollView(ctx);
        picture(ctx, sv, "Store/ui_back.png", 0xFF0B2A4A);
        sv.addView(list, new ScrollView.LayoutParams(FILL, WRAP));
        root.addView(sv, new LinearLayout.LayoutParams(FILL, 0, 1f));
        showPage(ctx, root, old, new Runnable() {
            public void run() {
                leaveMenu();
            }
        });
    }

    static final int WINDOW_SLOTS = 9;
    static Bitmap[] windowParts = new Bitmap[WINDOW_SLOTS * 3];
    static final String[] WINDOW_FILES = {"left", "center", "right"};

    /** Faixa de preço (CharStore.getPriceColorSlot): 0 = cor original, 8 = já desbloqueado. */
    static int priceSlot(double price) {
        if (price == 0) return 1;
        if (price >= 1 && price <= 2) return 2;
        if (price >= 7 && price <= 10) return 3;
        if (price >= 11 && price <= 20) return 4;
        if (price >= 21 && price <= 49) return 5;
        if (price >= 50) return 6;
        return price < 0 ? 7 : 0;
    }

    static int slotColor(int slot) {
        if (slot == 2) return 0xFF00FF00;
        if (slot == 3) return 0xFFFFFF00;
        if (slot == 4) return 0xFFFF8C00;
        if (slot == 5) return 0xFF8C001C;
        if (slot == 6) return 0xFF7700FF;
        return slot == 7 ? 0xFFFF0000 : 0xFFFFFFFF;
    }

    /** Parte da moldura window9 na cor da faixa: troca só o matiz; desbloqueado fica escurecido. */
    static Bitmap windowPart(int slot, int part) {
        int at = slot * 3 + part;
        if (windowParts[at] != null) return windowParts[at];
        Bitmap src = ExtraModes.loadBitmap("Store/window9_" + WINDOW_FILES[part] + ".png");
        if (src == null) return null;
        int w = src.getWidth();
        int h = src.getHeight();
        int[] px = new int[w * h];
        src.getPixels(px, 0, w, 0, 0, w, h);
        src.recycle();
        float[] hue = new float[3];
        float[] hsv = new float[3];
        Color.colorToHSV(slotColor(slot), hue);
        for (int i = 0; i < px.length && slot != 0; i++) {
            Color.colorToHSV(px[i], hsv);
            if (slot == 8) hsv[2] = hsv[2] * 0.533f;
            else hsv[0] = hue[0];
            px[i] = Color.HSVToColor(px[i] >>> 24, hsv);
        }
        Bitmap out = Bitmap.createBitmap(w, h, Bitmap.Config.ARGB_8888);
        out.setPixels(px, 0, w, 0, 0, w, h);
        windowParts[at] = keep(out);
        return out;
    }

    /** Põe a moldura de três partes atrás do conteúdo. */
    static FrameLayout windowBox(Context ctx, int slot, View content, int height) {
        FrameLayout f = new FrameLayout(ctx);
        LinearLayout back = linear(ctx, false);
        for (int part = 0; part < 3; part++) {
            ImageView iv = new ImageView(ctx);
            iv.setScaleType(ImageView.ScaleType.FIT_XY);
            iv.setImageBitmap(windowPart(slot, part));
            if (part == 1) back.addView(iv, new LinearLayout.LayoutParams(0, FILL, 1f));
            else back.addView(iv, box(ctx, 5, FILL, 0, 0));
        }
        f.addView(back, new FrameLayout.LayoutParams(FILL, ExtraModes.dp(ctx, height)));
        f.addView(content, new FrameLayout.LayoutParams(FILL, ExtraModes.dp(ctx, height)));
        return f;
    }

    /** Ícone de 40 dp: fundo icBg, desenho do item e moldura icFg. */
    static Bitmap itemIcon(Context ctx, String path) {
        Bitmap art = ExtraModes.loadBitmap(path);
        if (art == null) return null;
        int s = ExtraModes.dp(ctx, 40);
        Bitmap out = Bitmap.createBitmap(s, s, Bitmap.Config.ARGB_8888);
        Canvas c = new Canvas(out);
        drawLayer(c, ExtraModes.loadBitmap("Store/icBg.png"), s);
        drawLayer(c, art, s);
        drawLayer(c, ExtraModes.loadBitmap("Store/icFg.png"), s);
        return keep(out);
    }

    static void drawLayer(Canvas c, Bitmap b, int size) {
        if (b == null) return;
        Bitmap scaled = Bitmap.createScaledBitmap(b, size, size, true);
        c.drawBitmap(scaled, 0, 0, null);
        if (scaled != b) scaled.recycle();
        b.recycle();
    }

    static void addItem(final Context ctx, LinearLayout list, final boolean card, final int id, String text, final double cost) {
        int bar = text.indexOf('|');
        String title = bar >= 0 ? text.substring(0, bar) : text;
        if (title.length() == 0) title = (card ? "Card" : "Char") + id;
        final String name = title;
        final String desc = bar >= 0 ? text.substring(bar + 1) : title;
        final boolean owned = owned(card, id);
        LinearLayout row = linear(ctx, false);
        row.setGravity(Gravity.CENTER_VERTICAL);
        ImageView icon = new ImageView(ctx);
        Bitmap art = itemIcon(ctx, "Store/" + (card ? "card" + Utility.InttoString(3, id) : "char" + Utility.InttoString(2, id)) + ".png");
        if (art != null) icon.setImageBitmap(art);
        row.addView(icon, box(ctx, 40, 40, 8, 4));
        TextView t = ExtraModes.label(ctx, name, 14, Color.WHITE, false);
        t.setGravity(Gravity.LEFT);
        row.addView(t, new LinearLayout.LayoutParams(0, WRAP, 1f));
        row.addView(ExtraModes.label(ctx, owned ? "Unlocked" : zeni(cost), 14, owned ? Color.GREEN : Color.WHITE, false), box(ctx, WRAP, WRAP, 4, 8));
        FrameLayout f = windowBox(ctx, owned ? 8 : priceSlot(cost), row, 48);
        f.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                confirm(ctx, card, id, name, desc, cost);
            }
        });
        LinearLayout.LayoutParams p = new LinearLayout.LayoutParams(FILL, ExtraModes.dp(ctx, 48));
        p.setMargins(ExtraModes.dp(ctx, 4), ExtraModes.dp(ctx, 3), ExtraModes.dp(ctx, 4), ExtraModes.dp(ctx, 3));
        list.addView(f, p);
    }

    static void confirm(Context ctx, final boolean card, final int id, String name, String desc, final double cost) {
        boolean owned = owned(card, id);
        AlertDialog.Builder d = new AlertDialog.Builder(ctx);
        d.setTitle(name);
        d.setMessage((owned ? "Unlocked" : "Blocked") + "\n\n" + desc + "\n" + zeni(cost));
        if (!owned && TCBManajer.Zeni >= cost) {
            d.setPositiveButton("Unlock (" + zeni(cost) + ")", new DialogInterface.OnClickListener() {
                public void onClick(DialogInterface dialog, int which) {
                    buy(card, id, cost);
                    store();
                }
            });
        }
        d.setNegativeButton("Close", null);
        d.show();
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

    static void leaveMenu() {
        ArrayList<Bitmap> old = newPage();
        playing = null;
        room = null;
        ExtraModes.backAction = null;
        ExtraModes.closeDialog();
        for (int i = 0; i < old.size(); i++) old.get(i).recycle();
        SoundEffect.getInstance().stopBgm();
        TCBManajer.iPlayBGMNo = -1;          // a próxima tela do jogo volta a tocar a música dela
        Utility.GetGlobalWork().glview.SmapEnd();
    }
}
