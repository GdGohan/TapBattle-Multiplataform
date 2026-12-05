package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.os.Handler;
import android.os.Looper;
import android.view.View;
import android.view.ViewGroup;
import android.widget.FrameLayout;
import android.widget.HorizontalScrollView;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.TextView;

import java.io.File;
import java.util.ArrayList;

/** Loja online dos ports: mesmo catálogo e mesmas regras da OnlineStoreActivity, dentro do próprio jogo. */
final class OnlineStore {
    private OnlineStore() {}

    static final String DIR = "Store/Online/";
    static final String DEFAULT_URL = "https://github.com/GdGohan/TapUtilPlus/raw/refs/heads/main/CHARS/OnlineStoreExample.ini";

    /** Uma seção do catálogo: [XX] = personagem novo, [XX-R] = substitui o personagem XX. */
    static final class Mod {
        int id;
        boolean replace;
        String name = "";
        String description = "";
        String price = "0";
        String thumb = "";
        String img1 = "";
        String img2 = "";
        String img3 = "";
        int cropX = 0;
        int cropY = 0;
        int cropSize = 128;
        String pac1 = "";
        String pac2 = "";
        String pac3 = "";
    }

    static Handler netHandler;
    static Runnable netPoll;
    static boolean polling;
    static Runnable whenSaved;
    static Runnable whenFailed;

    static void fetch(String url, String path, Runnable saved, Runnable failed) {
        String src = url;
        if (!url.startsWith("http")) src = url.length() == 0 || url.contains("..") ? "" : Utility.getFile(DIR + url).getAbsolutePath();
        Utility.getFolder("Store/Online");
        whenSaved = saved;
        whenFailed = failed;
        NetFile.netBegin(src, Utility.getFile(path).getAbsolutePath());
        if (polling) return;
        polling = true;
        if (netHandler == null) {
            netHandler = new Handler(Looper.getMainLooper());
            netPoll = new Runnable() {
                public void run() {
                    pollNet();
                }
            };
        }
        netHandler.postDelayed(netPoll, 50);
    }

    static void pollNet() {
        int st = NetFile.netState();
        if (st == 0) {
            netHandler.postDelayed(netPoll, 50);
            return;
        }
        polling = false;
        if (st == 1) whenSaved.run();
        else if (st == -1) whenFailed.run();
    }

    /** Endereço do catálogo: primeira linha de Store/link.txt que não é comentário. */
    static String catalogUrl() {
        for (String l : ExtraModes.readLines("Store/link.txt")) {
            String v = l.trim();
            if (v.startsWith("http")) return v;
        }
        if (Utility.DebugMode2() && Utility.getFile(DIR + "OnlineStoreExample.ini").exists()) return "OnlineStoreExample.ini";
        return DEFAULT_URL;
    }

    static void showCatalog() {
        message(ExtraModes.tr("Carregando...", "Loading..."));
        fetch(catalogUrl(), DIR + "catalog.tmp", new Runnable() {
            public void run() {
                gotPictures.clear();
                showMods();
            }
        }, new Runnable() {
            public void run() {
                message(ExtraModes.tr("Sem conexão com a loja online.", "Could not reach the online store."));
            }
        });
    }

    static ArrayList<Mod> readCatalog() {
        ArrayList<Mod> out = new ArrayList<Mod>();
        Mod m = null;
        for (String l : ExtraModes.readLines(DIR + "catalog.tmp")) {
            String s = l.trim();
            if (s.length() == 0 || s.startsWith("//") || s.startsWith(";") || s.startsWith("#")) continue;
            if (s.startsWith("[") && s.endsWith("]")) {
                OnlineStoreIds.Header h = OnlineStoreIds.parseHeader(s.substring(1, s.length() - 1));
                m = null;
                if (h == null || h.number > 99) continue;
                m = new Mod();
                m.id = h.number;
                m.replace = h.replace;
                out.add(m);
                continue;
            }
            int eq = s.indexOf('=');
            if (m == null || eq <= 0) continue;
            String k = s.substring(0, eq).trim();
            String v = s.substring(eq + 1).trim();
            if (k.equals("name")) m.name = v;
            else if (k.equals("description")) m.description = v;
            else if (k.equals("price")) m.price = v;
            else if (k.equals("thumb")) m.thumb = v;
            else if (k.equals("img1")) m.img1 = v;
            else if (k.equals("img2")) m.img2 = v;
            else if (k.equals("img3")) m.img3 = v;
            else if (k.equals("x")) m.cropX = ExtraModes.toInt(v, m.cropX);
            else if (k.equals("y")) m.cropY = ExtraModes.toInt(v, m.cropY);
            else if (k.equals("size")) m.cropSize = ExtraModes.toInt(v, m.cropSize);
            else if (k.equals("pac1")) m.pac1 = v;
            else if (k.equals("pac2")) m.pac2 = v;
            else if (k.equals("pac3")) m.pac3 = v;
        }
        return out;
    }

    /** Imagens da tela atual na fila de download: endereço, arquivo local e onde mostrar. */
    static ArrayList<String> pictureUrls = new ArrayList<String>();
    static ArrayList<ImageView> pictureViews = new ArrayList<ImageView>();
    /** Endereços já baixados: a posição é o número do arquivo picN.tmp. */
    static ArrayList<String> gotPictures = new ArrayList<String>();
    static int pictureSize;

    static void addPicture(Context ctx, LinearLayout to, String url, int size) {
        ImageView iv = new ImageView(ctx);
        iv.setScaleType(ImageView.ScaleType.FIT_CENTER);
        pictureSize = ExtraModes.dp(ctx, size);
        pictureUrls.add(url);
        pictureViews.add(iv);
        to.addView(iv, PortMenu.box(ctx, size, size, 8, 8));
    }

    static String pictureFile(int n) {
        return DIR + "pic" + n + ".tmp";
    }

    /** Carrega a imagem i e segue para a próxima; para sozinho se a tela mudou. */
    static void loadPicture(final int i, final int page) {
        if (page != PortMenu.pageId || i >= pictureUrls.size()) return;
        final String url = pictureUrls.get(i);
        int got = gotPictures.indexOf(url);
        if (got >= 0) {
            showPicture(i, got);
            loadPicture(i + 1, page);
            return;
        }
        if (url.length() == 0) {
            loadPicture(i + 1, page);
            return;
        }
        fetch(url, pictureFile(gotPictures.size()), new Runnable() {
            public void run() {
                gotPictures.add(url);
                loadPicture(i, page);
            }
        }, new Runnable() {
            public void run() {
                loadPicture(i + 1, page);
            }
        });
    }

    static void showPicture(int i, int file) {
        Bitmap b = ExtraModes.loadBitmap(pictureFile(file));
        if (b == null) return;
        int big = Math.max(b.getWidth(), b.getHeight());
        if (big > pictureSize) {
            Bitmap small = Bitmap.createScaledBitmap(b, Math.max(1, b.getWidth() * pictureSize / big), Math.max(1, b.getHeight() * pictureSize / big), true);
            b.recycle();
            b = small;
        }
        pictureViews.get(i).setImageBitmap(PortMenu.keep(b));
    }

    /** Catálogo como na OnlineStoreActivity: cartões lado a lado, com a imagem em cima e o nome embaixo. */
    static void showMods() {
        Context ctx = Utility.activ;
        ArrayList<Bitmap> old = startPage();
        LinearLayout root = shopPage(ctx);
        LinearLayout cards = PortMenu.linear(ctx, false);
        for (final Mod m : readCatalog()) {
            LinearLayout card = PortMenu.linear(ctx, true);
            card.setPadding(0, ExtraModes.dp(ctx, 8), 0, 0);
            addPicture(ctx, card, m.thumb, 150);
            card.addView(ExtraModes.label(ctx, m.name + (installedAs(m) >= 0 ? " *" : ""), 14, Color.WHITE, false), PortMenu.box(ctx, 150, PortMenu.WRAP, 8, 8));
            FrameLayout f = PortMenu.windowBox(ctx, 0, card, 200);
            f.setOnClickListener(new View.OnClickListener() {
                public void onClick(View v) {
                    NetFile.netCancel();
                    showMod(m);
                }
            });
            cards.addView(f, PortMenu.box(ctx, 166, 200, 0, 0));
        }
        HorizontalScrollView hsv = new HorizontalScrollView(ctx);
        hsv.addView(cards, new ViewGroup.LayoutParams(PortMenu.WRAP, PortMenu.WRAP));
        root.addView(hsv, new LinearLayout.LayoutParams(PortMenu.FILL, 0, 1f));
        showShop(ctx, root, old, false);
    }

    /** Detalhes: as três imagens lado a lado e o botão Download. */
    static void showMod(final Mod m) {
        Context ctx = Utility.activ;
        ArrayList<Bitmap> old = startPage();
        LinearLayout root = shopPage(ctx);
        LinearLayout slide = PortMenu.linear(ctx, false);
        addPicture(ctx, slide, m.img1, 170);
        addPicture(ctx, slide, m.img2, 170);
        addPicture(ctx, slide, m.img3, 170);
        HorizontalScrollView hsv = new HorizontalScrollView(ctx);
        hsv.addView(slide, new ViewGroup.LayoutParams(PortMenu.WRAP, PortMenu.WRAP));
        root.addView(hsv, new LinearLayout.LayoutParams(PortMenu.FILL, 0, 1f));
        String text = m.description.length() > 0 ? m.name + " - " + m.description : m.name;
        root.addView(ExtraModes.label(ctx, text, 13, Color.WHITE, false), PortMenu.box(ctx, PortMenu.FILL, PortMenu.WRAP, 8, 8));
        root.addView(PortMenu.plainButton(ctx, "Download", new Runnable() {
            public void run() {
                install(m, installTarget(m), 1);
            }
        }), PortMenu.box(ctx, PortMenu.FILL, 36, 8, 8));
        showShop(ctx, root, old, true);
    }

    static ArrayList<Bitmap> startPage() {
        pictureUrls = new ArrayList<String>();
        pictureViews = new ArrayList<ImageView>();
        return PortMenu.newPage();
    }

    static Runnable exitPage;

    static LinearLayout shopPage(Context ctx) {
        LinearLayout root = PortMenu.linear(ctx, true);
        PortMenu.picture(ctx, root, "Store/ui_back.png", 0xFF0B2A4A);
        LinearLayout bar = PortMenu.shopBar(ctx);
        PortMenu.addBarButton(ctx, bar, "Exit", 110, new Runnable() {
            public void run() {
                exitPage.run();
            }
        });
        root.addView(bar, PortMenu.box(ctx, PortMenu.FILL, 42, 0, 0));
        return root;
    }

    /** Mostra a tela montada. Exit/voltar leva ao catálogo (toList) ou à loja. */
    static void showShop(Context ctx, View root, ArrayList<Bitmap> old, final boolean toList) {
        exitPage = new Runnable() {
            public void run() {
                NetFile.netCancel();
                if (toList) showMods();
                else PortMenu.store();
            }
        };
        PortMenu.showPage(ctx, root, old, exitPage);
        loadPicture(0, PortMenu.pageId);
    }

    static String saleText(Mod m) {
        return m.name + "|" + m.description;
    }

    static boolean anyFile(int id) {
        String nn = Utility.InttoString(2, id);
        Context ctx = Utility.activ;
        return Utility.checkFile(ctx, "char" + nn + ".pac") || Utility.checkFile(ctx, "chardemo" + nn + ".pac")
                || Utility.checkFile(ctx, "charf00" + nn + ".pac");
    }

    /** Número com que o personagem novo já foi baixado, ou -1. */
    static int installedAs(Mod m) {
        if (m.replace) return -1;
        ArrayList<String> text = ExtraModes.readLines("Store/CharDescription.txt");
        for (int i = 0; i < text.size(); i++) {
            if (text.get(i).trim().equals(saleText(m).trim()) && Utility.getFile("chardemo" + Utility.InttoString(2, i) + ".pac").exists()) return i;
        }
        return -1;
    }

    static int installTarget(Mod m) {
        if (m.replace) return m.id;
        int same = installedAs(m);
        if (same >= 0) return same;
        int next = 0;
        for (int i = 0; i < 100; i++) if (anyFile(i)) next = i + 1;
        return next;
    }

    static String pac(Mod m, int part) {
        return part == 1 ? m.pac1 : part == 2 ? m.pac2 : m.pac3;
    }

    /** Baixa as 3 partes para arquivos temporários; só troca os arquivos do jogo quando todas chegaram. */
    static void install(final Mod m, final int target, final int part) {
        if (target > 99) {
            message(ExtraModes.tr("Não há mais espaço para personagens.", "No free character slot."));
            return;
        }
        if (part > 3) {
            finishInstall(m, target);
            return;
        }
        message(ExtraModes.tr("Baixando ", "Downloading ") + part + "/3...");
        fetch(pac(m, part), DIR + "part" + part + ".tmp", new Runnable() {
            public void run() {
                install(m, target, part + 1);
            }
        }, new Runnable() {
            public void run() {
                message(ExtraModes.tr("O download falhou. Nada foi instalado.", "Download failed. Nothing was installed."));
            }
        });
    }

    static void finishInstall(Mod m, int target) {
        boolean ok = true;
        for (int part = 1; part <= 3; part++) {
            File out = Utility.getFile(OnlineStoreIds.nomeLocal(pac(m, part), part, target));
            if (out.exists()) { // guarda o arquivo original: nos ports a pasta do jogo pode ser uma so
                File keep = new File(Utility.getFolder(DIR + "original"), out.getName());
                if (keep.exists()) out.delete();
                else out.renameTo(keep);
            }
            if (!Utility.getFile(DIR + "part" + part + ".tmp").renameTo(out)) ok = false;
        }
        if (!ok) {
            message(ExtraModes.tr("Não foi possível gravar os arquivos.", "Could not write the files."));
            return;
        }
        int got = gotPictures.indexOf(m.thumb);
        if (got >= 0) {
            NetFile.saveIcon(Utility.getFile(pictureFile(got)).getAbsolutePath(),
                    Utility.getFile("Store/char" + Utility.InttoString(2, target) + ".png").getAbsolutePath(), m.cropX, m.cropY, m.cropSize);
        }
        Utility.saveOnlineChar(target, saleText(m), m.price);
        touhouflowerstap.ensureTotalChars(target + 1);
        message(m.name + ExtraModes.tr(": baixado. Desbloqueie na loja.", ": downloaded. Unlock it in the store."));
    }

    static void message(String text) {
        Context ctx = Utility.activ;
        ArrayList<Bitmap> old = startPage();
        LinearLayout root = shopPage(ctx);
        TextView t = ExtraModes.label(ctx, text, 16, Color.WHITE, false);
        root.addView(t, new LinearLayout.LayoutParams(PortMenu.FILL, 0, 1f));
        showShop(ctx, root, old, false);
    }
}
