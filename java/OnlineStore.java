package com.gdgohan.tapbattle.apk;

import android.content.Context;
import android.graphics.Bitmap;
import android.graphics.Color;
import android.os.Handler;
import android.os.Looper;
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
        String pac1 = "";
        String pac2 = "";
        String pac3 = "";
    }

    static Handler netHandler;
    static Runnable netPoll;
    static boolean polling;
    static Runnable whenSaved;
    static Runnable whenFailed;
    static Bitmap picture;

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
            else if (k.equals("pac1")) m.pac1 = v;
            else if (k.equals("pac2")) m.pac2 = v;
            else if (k.equals("pac3")) m.pac3 = v;
        }
        return out;
    }

    static void showMods() {
        Context ctx = Utility.activ;
        ArrayList<TextView> b = new ArrayList<TextView>();
        b.add(backToStore(ctx));
        for (final Mod m : readCatalog()) {
            String t = m.name;
            if (installedAs(m) >= 0) t += ExtraModes.tr("  -  baixado", "  -  downloaded");
            b.add(ExtraModes.button(ctx, t, new Runnable() {
                public void run() {
                    showMod(m, false);
                    loadPicture(m);
                }
            }));
        }
        page(ctx, ExtraModes.tr("Loja online", "Online store"), b);
    }

    static void loadPicture(final Mod m) {
        fetch(m.thumb, DIR + "thumb.tmp", new Runnable() {
            public void run() {
                showMod(m, true);
            }
        }, new Runnable() {
            public void run() {
            }
        });
    }

    static void showMod(final Mod m, boolean withPicture) {
        Context ctx = Utility.activ;
        ArrayList<TextView> b = new ArrayList<TextView>();
        if (m.description.length() > 0) b.add(ExtraModes.label(ctx, m.description, 15, Color.WHITE, false));
        b.add(ExtraModes.button(ctx, ExtraModes.tr("Baixar", "Download"), new Runnable() {
            public void run() {
                install(m, installTarget(m), 1);
            }
        }));
        b.add(ExtraModes.button(ctx, ExtraModes.tr("Voltar", "Back"), new Runnable() {
            public void run() {
                NetFile.netCancel();
                showMods();
            }
        }));
        if (withPicture) {
            Bitmap old = picture;
            picture = ExtraModes.loadBitmap(DIR + "thumb.tmp");
            ExtraModes.menuPicture = picture;
            page(ctx, m.name, b);
            if (old != null) old.recycle();
        } else {
            page(ctx, m.name, b);
        }
        ExtraModes.backAction = new Runnable() {
            public void run() {
                NetFile.netCancel();
                showMods();
            }
        };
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
            if (out.exists()) out.delete();
            if (!Utility.getFile(DIR + "part" + part + ".tmp").renameTo(out)) ok = false;
        }
        if (!ok) {
            message(ExtraModes.tr("Não foi possível gravar os arquivos.", "Could not write the files."));
            return;
        }
        Utility.saveOnlineChar(target, saleText(m), m.price);
        touhouflowerstap.ensureTotalChars(target + 1);
        message(m.name + ExtraModes.tr(": baixado. Desbloqueie na loja.", ": downloaded. Unlock it in the store."));
    }

    static void message(String text) {
        Context ctx = Utility.activ;
        ArrayList<TextView> b = new ArrayList<TextView>();
        b.add(ExtraModes.label(ctx, text, 15, Color.WHITE, false));
        b.add(backToStore(ctx));
        page(ctx, ExtraModes.tr("Loja online", "Online store"), b);
    }

    static TextView backToStore(Context ctx) {
        return ExtraModes.button(ctx, ExtraModes.tr("Voltar", "Back"), new Runnable() {
            public void run() {
                leaveOnline();
            }
        });
    }

    static void leaveOnline() {
        NetFile.netCancel();
        PortMenu.store();
    }

    static void page(Context ctx, String title, ArrayList<TextView> b) {
        PortMenu.showMenu(ctx, title, b);
        ExtraModes.backAction = new Runnable() {
            public void run() {
                leaveOnline();
            }
        };
    }
}
