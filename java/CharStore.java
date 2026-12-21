package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.os.Bundle;
import android.os.Build;
import android.widget.*;
import android.view.*;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.app.AlertDialog;
import android.content.DialogInterface;
import android.graphics.Color;
import android.content.Context;
import android.content.SharedPreferences;
import java.io.*;
import java.net.HttpURLConnection;
import java.net.URL;
import java.util.*;
import android.graphics.Canvas;
import android.content.Intent;
import android.graphics.PorterDuff;
import android.graphics.drawable.Drawable;
import android.graphics.ColorFilter;
import android.graphics.ColorMatrix;
import android.graphics.ColorMatrixColorFilter;
import android.graphics.Bitmap;
import android.graphics.Canvas;
import android.graphics.drawable.BitmapDrawable;
import android.graphics.drawable.Drawable;
import java.util.Arrays;
import java.text.SimpleDateFormat;

public class CharStore extends Activity implements View.OnClickListener {

    private CatalogEntry[] CHAR_CATALOG;
    private CatalogEntry[] CARD_CATALOG;
    private CatalogEntry[] ALL_CATALOG;
    private CatalogEntry[] EXTRA_CATALOG;      // cenários, subchars e sagas (Store/Extras)
    private int filter = 0;                    // 0 tudo, 1 chars, 2 cartas, 3 cenários, 4 subchars, 5 sagas, 6 mods
    private boolean headerAdded;
    private TextView[] filterTabs;
    private ItemdataAdapter adapter;
    private int selectItemIndex = 0;
    private TextView tvZeni;
    public Drawable[] tintedDrawable = new Drawable[9];
    public static boolean loaded;
    public static boolean pause;

    private int id(String n) { return getResources().getIdentifier(n, "id", getPackageName()); }
    private int layout(String n) { return getResources().getIdentifier(n, "layout", getPackageName()); }
    private int drawable(String n) { return getResources().getIdentifier(n, "drawable", getPackageName()); }

    private static class CatalogEntry {
        public int id;
        public String name;
        public boolean unlocked;
        //public File file;
        public Bitmap icon;
        public String description;
        public double price;
        public boolean isCard;
        public StoreExtras.Pack pack;          // != null: item de Store/Extras
    }
    
    @Override
    protected void onPause() {
        super.onPause();
        pause = true;
    }
    
    @Override
    protected void onResume() {
        super.onResume();
        if (pause) {
            loadCharacters();
            loadCards();
            loadExtras();
            mergeCatalogs();
            pause = false;
        }
    }

    @Override
    protected void onCreate(Bundle b) {
        super.onCreate(b);
        requestWindowFeature(1);
        if (Build.VERSION.SDK_INT >= 19) {
            getWindow().setFlags(512, 512);
            getWindow().getDecorView().setSystemUiVisibility(4098);
        }
        if (Build.VERSION.SDK_INT >= 28) {
            getWindow().setFlags(512, 512);
            getWindow().getAttributes().layoutInDisplayCutoutMode = 1;
        }
        setContentView(layout("smap_main"));

        ViewSetEvent();
        loadCharacters();
        loadCards();
        loadExtras();
        mergeCatalogs();
        loaded = true;
    }

    private void mergeCatalogs() {
        // Ordena personagens por ID
        CatalogEntry[] sortedChars = new CatalogEntry[0];
        if (CHAR_CATALOG != null) {
            List<CatalogEntry> chars = new ArrayList<>(Arrays.asList(CHAR_CATALOG));
            Collections.sort(chars, new Comparator<CatalogEntry>() {
                @Override
                public int compare(CatalogEntry a, CatalogEntry b) {
                    return a.id - b.id;
                }
            });
            sortedChars = chars.toArray(new CatalogEntry[chars.size()]);
        }
    
        // Ordena cartas por ID
        CatalogEntry[] sortedCards = new CatalogEntry[0];
        if (CARD_CATALOG != null) {
            List<CatalogEntry> cards = new ArrayList<>(Arrays.asList(CARD_CATALOG));
            Collections.sort(cards, new Comparator<CatalogEntry>() {
                @Override
                public int compare(CatalogEntry a, CatalogEntry b) {
                    return a.id - b.id;
                }
            });
            sortedCards = cards.toArray(new CatalogEntry[cards.size()]);
        }
    
        // Cria ALL_CATALOG: personagens, cartas e depois os extras (cenários, subchars, sagas), conforme o filtro
        List<CatalogEntry> merged = new ArrayList<>();
        if (filter == 0 || filter == 1) merged.addAll(Arrays.asList(sortedChars));
        if (filter == 0 || filter == 2) merged.addAll(Arrays.asList(sortedCards));
        if (EXTRA_CATALOG != null) {
            for (CatalogEntry e : EXTRA_CATALOG) {
                String t = e.pack.type;
                if (filter == 0
                        || (filter == 3 && StoreExtras.TYPE_STAGE.equals(t))
                        || (filter == 4 && StoreExtras.TYPE_SUBCHAR.equals(t))
                        || (filter == 5 && StoreExtras.TYPE_SAGA.equals(t))
                        || (filter == 6 && StoreExtras.TYPE_MOD.equals(t))) merged.add(e);
            }
        }
    
        ALL_CATALOG = merged.toArray(new CatalogEntry[merged.size()]);
    
        // Atualiza adapter e ListView
        adapter = new ItemdataAdapter(this, ALL_CATALOG);
        ListView lv = (ListView) findViewById(id("item_listview"));
        if (!headerAdded) { // abas Tudo / Chars / Cartas / Cenários / SubChars / Sagas (antes do 1º setAdapter)
            lv.addHeaderView(buildFilterBar(), null, false);
            headerAdded = true;
        }
        lv.setAdapter(adapter);
        refreshFilterTabs();
        lv.setOnItemClickListener(new ClickEvent());
    }

    private void updateZeniDisplay() {
        runOnUiThread(new Runnable() {
            @Override
            public void run() {
                if (tvZeni != null) tvZeni.setText(TCBManajer.Zeni + " Ƶ");
            }
        });
    }

    private void ViewSetEvent() {
        tvZeni = new TextView(this);
        tvZeni.setTextColor(Color.WHITE);
        tvZeni.setTextSize(16f);
        tvZeni.setPadding(16, 0, 0, 0);
        updateZeniDisplay();

        Button btnBonus = (Button) findViewById(id("btn_restore"));
        btnBonus.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                getAward();
            }
        });

        Button online = (Button) findViewById(id("btn_online"));
        online.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                Intent i = new Intent(CharStore.this, OnlineStoreActivity.class);
                startActivity(i);
            }
        });

        Button btnBack = (Button) findViewById(id("btn_back"));
        btnBack.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                finish();
            }
        });

        ViewGroup parent = (ViewGroup) btnBack.getParent();
        if (parent != null) {
            int btnIndex = parent.indexOfChild(findViewById(id("title_name")));
            parent.addView(tvZeni, btnIndex - 1);
        }
    }

    public void getAward() {
        try {
            String todayUtc = getUtcDateOffline();
            SharedPreferences prefs = getSharedPreferences("CharStorePrefs", MODE_PRIVATE);
            String lastDate = prefs.getString("last_bonus_date", "");
            if (!todayUtc.equals(lastDate)) {
                TCBManajer.Zeni = Math.round((TCBManajer.Zeni + 0.2d) * 100.0) / 100.0;
                Utility.saveZeni(TCBManajer.Zeni);
                prefs.edit().putString("last_bonus_date", todayUtc).apply();
                updateZeniDisplay();
                Utility.showToast("Daily bonus collected: 0.2 Ƶ!");
            } else {
                Utility.showToast("Daily bonus already collected!");
            }
        } catch (Exception e) {
            Utility.showToast("Error retrieving global data.");
        }
    }

    public static String getUtcDate() throws Exception {
        URL url = new URL("https://google.com/generate_204");
        HttpURLConnection conn = (HttpURLConnection) url.openConnection();
        conn.connect();
        
        String dateHeader = conn.getHeaderField("Date");
        
        SimpleDateFormat sdf =
            new SimpleDateFormat("EEE, dd MMM yyyy HH:mm:ss z", Locale.US);
        sdf.setTimeZone(TimeZone.getTimeZone("UTC"));
        
        Date date = sdf.parse(dateHeader);
        
        SimpleDateFormat out =
            new SimpleDateFormat("yyyy-MM-dd", Locale.US);
        out.setTimeZone(TimeZone.getTimeZone("UTC"));
        
        return out.format(date);
    }
    
    public static String getUtcDateOffline() {
        SimpleDateFormat sdf =
            new SimpleDateFormat("yyyy-MM-dd", Locale.US);
        sdf.setTimeZone(TimeZone.getTimeZone("UTC"));
        return sdf.format(new Date());
    }

    // ---------------- Carregamento de personagens ----------------
    private void loadCharacters() {
        List<String> descList = loadDescriptions();
        List<Double> priceList = loadCharValues();
        List<CatalogEntry> list = new ArrayList<CatalogEntry>();

        /*File dir = AndroidData.getFile(this, "");
        File[] files = dir.listFiles();
        if (files == null) {
            CHAR_CATALOG = new CatalogEntry[0];
            return;
        }
        int count = files.length;*/
        int count = touhouflowerstap.totalchars;

        TCBManajer tcbm = Utility.GetGlobalWork().getTCBM();

        for (int i = 0; i < count; i++) {
            /*File f = files[i];
            String n = f.getName();

            if (!n.startsWith("char") || !n.endsWith(".pac")) continue;
            if (n.startsWith("charf") || n.startsWith("chard")) continue;

            String num = n.substring(4, n.length() - 4);*/

            int id = i;
            String num = Utility.InttoString(2, i);
            /*try {
                id = Integer.parseInt(num);
            } catch (Exception e) { continue; }*/

            CatalogEntry ce = new CatalogEntry();
            ce.isCard = false;
            ce.id = id;
            //ce.file = f;
            ce.unlocked = tcbm.isCharUnlocked(ce.id);

            // carregar icon (igual ao seu código)
            String str = "Store/char" + num + ".png";
            File icBg = AndroidData.getFile(this, "Store/icBg.png");
            if (!icBg.exists()) {
                try {
                    Utility.writeDataFile(this, "Store/icBg.png", Utility.getBytes(getAssets().open("Store/icBg.png")), false);
                } catch (IOException e) {
                }
            }
            File icFg = AndroidData.getFile(this, "Store/icFg.png");
            if (!icFg.exists()) {
                try {
                    Utility.writeDataFile(this, "Store/icFg.png", Utility.getBytes(getAssets().open("Store/icFg.png")), false);
                } catch (IOException e) {
                }
            }
            
            File ic = AndroidData.getFile(this, str);
            if (!ic.exists()) {
                try {
                    Utility.writeDataFile(this, str, Utility.getBytes(getAssets().open(str)), false);
                } catch (IOException e) {
                }
            }
            
            if (ic.exists() && icBg.exists() && icFg.exists()) {
                Bitmap iconBitmap = BitmapFactory.decodeFile(ic.getAbsolutePath());
                Bitmap baseBitmap = BitmapFactory.decodeFile(icBg.getAbsolutePath());
                Bitmap fgBitmap = BitmapFactory.decodeFile(icFg.getAbsolutePath());
                baseBitmap = Bitmap.createScaledBitmap(baseBitmap, iconBitmap.getWidth(), iconBitmap.getHeight(), true);
                fgBitmap = Bitmap.createScaledBitmap(fgBitmap, iconBitmap.getWidth(), iconBitmap.getHeight(), true);
                Bitmap combined = Bitmap.createBitmap(iconBitmap.getWidth(), iconBitmap.getHeight(), Bitmap.Config.ARGB_8888);
                Canvas canvas = new Canvas(combined);
                canvas.drawBitmap(baseBitmap, 0, 0, null);
                canvas.drawBitmap(iconBitmap, 0, 0, null);
                canvas.drawBitmap(fgBitmap, 0, 0, null);
                ce.icon = combined;
            }
            
            if (id < descList.size()) str = descList.get(id);
            else str = "Char" + ce.id + "|" + str;
            String[] parts = str.split("\\|");
            ce.name = parts[0];
            ce.description = (parts.length > 1) ? parts[1] : parts[0];
            ce.price = (id < priceList.size()) ? priceList.get(id) : 0;
            list.add(ce);
        }

        Collections.sort(list, new Comparator<CatalogEntry>() {
            public int compare(CatalogEntry a, CatalogEntry b) { return a.id - b.id; }
        });

        CHAR_CATALOG = list.toArray(new CatalogEntry[list.size()]);
    }

    // ---------------- Carregamento de cartas ----------------
    private void loadCards() {
        List<String> descList = loadDescriptions2();
        List<Double> priceList = loadCardValues();
        List<CatalogEntry> list = new ArrayList<CatalogEntry>();

        /*File dir = AndroidData.getFile(this, "");
        File[] files = dir.listFiles();
        if (files == null) {
            CARD_CATALOG = new CatalogEntry[0];
            return;
        }*/

        TCBManajer tcbm = Utility.GetGlobalWork().getTCBM();
        int count = touhouflowerstap.countCardFilesInAssets(Utility.activ) 
                            + touhouflowerstap.countCardFiles(Utility.activ);
        for (int i = 1; i < count; i++) {
            /*File f = files[i];
            String n = f.getName();
            if (!n.startsWith("card") || !n.endsWith(".pac") || n.contains("preview") || n.startsWith("card000")) continue;

            String num = n.substring(4, n.length() - 4);*/

            int id = i;
            String num = Utility.InttoString(3, i);
            /*try {
                id = Integer.parseInt(num);
            } catch (Exception e) { continue; }*/
            
            if (id < 46 || id >= descList.size() + 46) continue;

            CatalogEntry ce = new CatalogEntry();
            ce.isCard = true;
            ce.id = id;
            //ce.file = f;
            ce.unlocked = tcbm.isCardUnlocked(id);
            
            String str = "Store/card" + num + ".png";
            File icBg = AndroidData.getFile(this, "Store/icBg.png");
            if (!icBg.exists()) {
                try {
                    Utility.writeDataFile(this, "Store/icBg.png", Utility.getBytes(getAssets().open("Store/icBg.png")), false);
                } catch (IOException e) {
                }
            }
            File icFg = AndroidData.getFile(this, "Store/icFg.png");
            if (!icFg.exists()) {
                try {
                    Utility.writeDataFile(this, "Store/icFg.png", Utility.getBytes(getAssets().open("Store/icFg.png")), false);
                } catch (IOException e) {
                }
            }
            
            File ic = AndroidData.getFile(this, str);
            if (!ic.exists()) {
                try {
                    Utility.writeDataFile(this, str, Utility.getBytes(getAssets().open(str)), false);
                } catch (IOException e) {
                }
            }
            
            if (ic.exists() && icBg.exists() && icFg.exists()) {
                Bitmap iconBitmap = BitmapFactory.decodeFile(ic.getAbsolutePath());
                Bitmap baseBitmap = BitmapFactory.decodeFile(icBg.getAbsolutePath());
                Bitmap fgBitmap = BitmapFactory.decodeFile(icFg.getAbsolutePath());
                baseBitmap = Bitmap.createScaledBitmap(baseBitmap, iconBitmap.getWidth(), iconBitmap.getHeight(), true);
                fgBitmap = Bitmap.createScaledBitmap(fgBitmap, iconBitmap.getWidth(), iconBitmap.getHeight(), true);
                Bitmap combined = Bitmap.createBitmap(iconBitmap.getWidth(), iconBitmap.getHeight(), Bitmap.Config.ARGB_8888);
                Canvas canvas = new Canvas(combined);
                canvas.drawBitmap(baseBitmap, 0, 0, null);
                canvas.drawBitmap(iconBitmap, 0, 0, null);
                canvas.drawBitmap(fgBitmap, 0, 0, null);
                ce.icon = combined;
            }

            if (id >= 46 && id < descList.size() + 46) {
                String[] parts = descList.get(id - 46).split("\\|");
                ce.name = parts[0];
                ce.description = (parts.length > 1) ? parts[1] : parts[0];
            }

            ce.price = (id >= 46 && id < priceList.size() + 46) ? priceList.get(id - 46) : 0;
            list.add(ce);
        }

        Collections.sort(list, new Comparator<CatalogEntry>() {
            public int compare(CatalogEntry a, CatalogEntry b) { return a.id - b.id; }
        });

        CARD_CATALOG = list.toArray(new CatalogEntry[list.size()]);
    }
    
    ThreePartDrawable cloneThreePart(ThreePartDrawable d) {
        return new ThreePartDrawable(
            d.getBp()[0],
            d.getBp()[1],
            d.getBp()[2]
        );
    }
    
    public Drawable copyDrawable(Drawable drawable, LinearLayout row) {
        if (drawable == null) return null;
    
        int width = drawable.getIntrinsicWidth();
        int height = drawable.getIntrinsicHeight();
    
        if (width <= 0) width = row.getWidth();
        if (height <= 0) height = row.getHeight();
    
        if (width <= 0) width = 1;
        if (height <= 0) height = 1;
    
        Bitmap bitmap = Bitmap.createBitmap(
                width,
                height,
                Bitmap.Config.ARGB_8888
        );
    
        Canvas canvas = new Canvas(bitmap);
        drawable.setBounds(0, 0, canvas.getWidth(), canvas.getHeight());
        drawable.draw(canvas);
    
        return new BitmapDrawable(getResources(), bitmap);
    }

    public Drawable tintDrawable(Drawable drawable, int color, LinearLayout row) {
        if (drawable == null) return null;
    
        // cria bitmap do drawable
        int width = drawable.getIntrinsicWidth();
        int height = drawable.getIntrinsicHeight();
        
        if (width <= 0) width = row.getWidth();
        if (height <= 0) height = row.getHeight();
        
        if (width <= 0) width = 1;
        if (height <= 0) height = 1;

        Bitmap bitmap = Bitmap.createBitmap(
                width,
                height,
                Bitmap.Config.ARGB_8888
        );
        Canvas canvas = new Canvas(bitmap);
        drawable.setBounds(0, 0, canvas.getWidth(), canvas.getHeight());
        drawable.draw(canvas);
    
        // converte a cor para HSV
        float[] hue = new float[3];
        Color.colorToHSV(color, hue);
    
        // percorre pixels do bitmap
        int[] pixels = new int[width * height];
        bitmap.getPixels(pixels, 0, width, 0, 0, width, height);
    
        float[] hsv = new float[3];
        for (int i = 0; i < pixels.length; i++) {
            int alpha = Color.alpha(pixels[i]);
            Color.colorToHSV(pixels[i], hsv);
            hsv[0] = hue[0]; // aplica matiz da cor desejada
            pixels[i] = Color.HSVToColor(alpha, hsv);
        }
    
        bitmap.setPixels(pixels, 0, width, 0, 0, width, height);
    
        return new BitmapDrawable(getResources(), bitmap);
    }
    
    public int getPriceColorSlot(double price) {
        if (price == 0) return 1;
        if (price >= 1 && price <= 2) return 2; 
        if (price >= 7 && price <= 10) return 3;
        if (price >= 11 && price <= 20) return 4;
        if (price >= 21 && price <= 49) return 5;
        if (price >= 50) return 6; 
        if (price < 0) return 7; 
        return 0;
    }
        
    private int getPriceColor(double price) {
        if (price == 0) return Color.WHITE;
        if (price >= 1 && price <= 2) return Color.GREEN; 
        if (price >= 7 && price <= 10) return Color.YELLOW;
        if (price >= 11 && price <= 20) return 0xFF8C00; // orange
        if (price >= 21 && price <= 49) return 0x8C001C; // dark red
        if (price >= 50) return 0x7700FF; // purple
        if (price < 0) return Color.RED; 
        return -1;
    }
    
    // ----------------- Carrega descrições dos personagens -----------------
    private List<String> loadDescriptions() {
        List<String> out = new ArrayList<String>();
        File txt = AndroidData.getFile(this, "Store/CharDescription.txt");
    
        if (!txt.exists()) return out;
    
        try {
            BufferedReader br = new BufferedReader(new FileReader(txt));
            String line;
            while ((line = br.readLine()) != null) {
                out.add(line.trim());
            }
            br.close();
        } catch (Exception e) {}
    
        return out;
    }
    
    // ----------------- Carrega descrições das cartas -----------------
    private List<String> loadDescriptions2() {
        List<String> out = new ArrayList<String>();
        File txt = AndroidData.getFile(this, "Store/CardDescription.txt");
    
        if (!txt.exists()) return out;
    
        try {
            BufferedReader br = new BufferedReader(new FileReader(txt));
            String line;
            while ((line = br.readLine()) != null) {
                out.add(line.trim());
            }
            br.close();
        } catch (Exception e) {}
    
        return out;
    }
    
    // ----------------- Carrega valores dos personagens -----------------
    private List<Double> loadCharValues() {
        List<Double> out = new ArrayList<Double>();
        File txt = AndroidData.getFile(this, "Store/CharValues.txt");
    
        if (!txt.exists()) return out;
    
        try {
            BufferedReader br = new BufferedReader(new FileReader(txt));
            String line;
            while ((line = br.readLine()) != null) {
                try {
                    out.add(Double.parseDouble(line.trim()));
                } catch (Exception e) {
                    out.add(0.0d);
                }
            }
            br.close();
        } catch (Exception e) {}
    
        return out;
    }
    
    // ----------------- Carrega valores das cartas -----------------
    private List<Double> loadCardValues() {
        List<Double> out = new ArrayList<Double>();
        File txt = AndroidData.getFile(this, "Store/CardValues.txt");
    
        if (!txt.exists()) return out;
    
        try {
            BufferedReader br = new BufferedReader(new FileReader(txt));
            String line;
            while ((line = br.readLine()) != null) {
                try {
                    out.add(Double.parseDouble(line.trim()));
                } catch (Exception e) {
                    out.add(0.0d);
                }
            }
            br.close();
        } catch (Exception e) {}
    
        return out;
    }

    // ---------------- Clique no item ----------------
    class ClickEvent implements AdapterView.OnItemClickListener {
        public void onItemClick(AdapterView<?> ad, View v, int pos, long id) {
            int header = (ad instanceof ListView) ? ((ListView) ad).getHeaderViewsCount() : 0;
            pos -= header;
            if (pos < 0 || ALL_CATALOG == null || pos >= ALL_CATALOG.length) return;
            selectItemIndex = pos;
            final CatalogEntry ce = ALL_CATALOG[pos];

            AlertDialog.Builder d = new AlertDialog.Builder(CharStore.this);
            d.setTitle(ce.name);
            String txt = (ce.unlocked ? "Unlocked\n" : "Blocked\n");
            if (ce.pack != null) txt = ce.pack.typeLabel() + "\n" + txt;
            txt += "\n" + ce.description + "\n" + ce.price + " Ƶ";
            d.setMessage(txt);

            if (!ce.unlocked && TCBManajer.Zeni >= ce.price) {
                d.setPositiveButton("Unlock (" + ce.price + " Ƶ)", new DialogInterface.OnClickListener() {
                    public void onClick(DialogInterface dialog, int which) {
                        if (ce.pack != null) unlockExtra(ce);
                        else if (ce.isCard) unlockCard(ce);
                        else forceUnlock(ce);
                    }
                });
            }

            d.setNegativeButton("Close", null);
            d.show();
        }
    }

    private void forceUnlock(CatalogEntry ce) {
        if (TCBManajer.Zeni < ce.price) {
            Toast.makeText(this, "Not enough zeni.", Toast.LENGTH_SHORT).show();
            return;
        }
        TCBManajer.Zeni = Math.round((TCBManajer.Zeni - ce.price) * 100.0) / 100.0;

        TCBManajer tcbm = Utility.GetGlobalWork().getTCBM();
        tcbm.UnlockCharFromZeni(ce.id);
        ce.unlocked = true;
        
        Utility.saveZeni(TCBManajer.Zeni);
        Utility.loadZeni();
        updateZeniDisplay();

        adapter.notifyDataSetChanged();
        Toast.makeText(this, "Character Unlocked.", Toast.LENGTH_SHORT).show();
    }

    private void unlockCard(CatalogEntry ce) {
        if (TCBManajer.Zeni < ce.price) {
            Toast.makeText(this, "Not enough zeni.", Toast.LENGTH_SHORT).show();
            return;
        }
        TCBManajer.Zeni = Math.round((TCBManajer.Zeni - ce.price) * 100.0) / 100.0;

        // desbloqueio específico para cartas
        TCBManajer tcbm = Utility.GetGlobalWork().getTCBM();
        tcbm.UnlockCardFromZeni(ce.id);
        ce.unlocked = true;
        
        Utility.saveZeni(TCBManajer.Zeni);
        Utility.loadZeni();
        updateZeniDisplay();

        adapter.notifyDataSetChanged();
        Toast.makeText(this, "Card Unlocked.", Toast.LENGTH_SHORT).show();
    }

    // ---------------- Extras da loja (Store/Extras) ----------------
    private void unlockExtra(CatalogEntry ce) {
        if (ce.pack == null) return;
        if (!StoreExtras.buy(this, ce.pack)) {
            Toast.makeText(this, "Not enough zeni.", Toast.LENGTH_SHORT).show();
            return;
        }
        ce.unlocked = true;
        updateZeniDisplay();
        adapter.notifyDataSetChanged();
        String extra = StoreExtras.TYPE_MOD.equals(ce.pack.type) ? " Tick it on the Mods screen when the game starts." : "";
        Toast.makeText(this, ce.pack.typeLabel() + " Unlocked." + extra, Toast.LENGTH_LONG).show();
    }

    private void loadExtras() {
        List<CatalogEntry> list = new ArrayList<CatalogEntry>();
        try {
            for (StoreExtras.Pack p : StoreExtras.scan(this)) {
                CatalogEntry ce = new CatalogEntry();
                ce.pack = p;
                ce.isCard = false;
                ce.id = list.size();
                ce.unlocked = p.owned;
                ce.name = "[" + p.typeLabel() + "] " + p.name;
                String d = p.desc.length() > 0 ? p.desc : p.name;
                if (StoreExtras.TYPE_SUBCHAR.equals(p.type) && p.forChar.length() > 0) d += " (Char " + p.forChar + ")";
                if (p.author.length() > 0) d += "\nby " + p.author;
                ce.description = d;
                ce.price = p.price;
                ce.icon = frameIcon(p.icon);
                list.add(ce);
            }
        } catch (Throwable t) {
            LogUtil.log("CharStore.loadExtras: " + t);
        }
        EXTRA_CATALOG = list.toArray(new CatalogEntry[list.size()]);
    }

    /** Mesma moldura (icBg + ícone + icFg) dos personagens e cartas. */
    private Bitmap frameIcon(File ic) {
        try {
            if (ic == null || !ic.isFile()) return null;
            File icBg = AndroidData.getFile(this, "Store/icBg.png");
            File icFg = AndroidData.getFile(this, "Store/icFg.png");
            Bitmap iconBitmap = BitmapFactory.decodeFile(ic.getAbsolutePath());
            if (iconBitmap == null) return null;
            if (!icBg.exists() || !icFg.exists()) return iconBitmap;
            Bitmap baseBitmap = BitmapFactory.decodeFile(icBg.getAbsolutePath());
            Bitmap fgBitmap = BitmapFactory.decodeFile(icFg.getAbsolutePath());
            baseBitmap = Bitmap.createScaledBitmap(baseBitmap, iconBitmap.getWidth(), iconBitmap.getHeight(), true);
            fgBitmap = Bitmap.createScaledBitmap(fgBitmap, iconBitmap.getWidth(), iconBitmap.getHeight(), true);
            Bitmap combined = Bitmap.createBitmap(iconBitmap.getWidth(), iconBitmap.getHeight(), Bitmap.Config.ARGB_8888);
            Canvas canvas = new Canvas(combined);
            canvas.drawBitmap(baseBitmap, 0, 0, null);
            canvas.drawBitmap(iconBitmap, 0, 0, null);
            canvas.drawBitmap(fgBitmap, 0, 0, null);
            return combined;
        } catch (Throwable t) {
            return null;
        }
    }

    private View buildFilterBar() {
        String[] names = {"All", "Chars", "Cards", "Stages", "SubChars", "Sagas", "Mods"};
        HorizontalScrollView sv = new HorizontalScrollView(this);
        sv.setHorizontalScrollBarEnabled(false);
        LinearLayout bar = new LinearLayout(this);
        bar.setOrientation(LinearLayout.HORIZONTAL);
        bar.setPadding(dp(6), dp(6), dp(6), dp(4));
        filterTabs = new TextView[names.length];
        for (int i = 0; i < names.length; i++) {
            final int idx = i;
            TextView tv = new TextView(this);
            tv.setText(names[i]);
            tv.setTextSize(13f);
            tv.setTextColor(Color.WHITE);
            tv.setGravity(Gravity.CENTER);
            tv.setPadding(dp(14), dp(7), dp(14), dp(7));
            LinearLayout.LayoutParams lp = new LinearLayout.LayoutParams(
                    LinearLayout.LayoutParams.WRAP_CONTENT, LinearLayout.LayoutParams.WRAP_CONTENT);
            lp.rightMargin = dp(6);
            tv.setLayoutParams(lp);
            tv.setOnClickListener(new View.OnClickListener() {
                @Override public void onClick(View v) {
                    filter = idx;
                    mergeCatalogs();
                }
            });
            filterTabs[i] = tv;
            bar.addView(tv);
        }
        sv.addView(bar);
        return sv;
    }

    private void refreshFilterTabs() {
        if (filterTabs == null) return;
        for (int i = 0; i < filterTabs.length; i++) {
            android.graphics.drawable.GradientDrawable g = new android.graphics.drawable.GradientDrawable();
            g.setCornerRadius(dp(14));
            if (i == filter) { g.setColor(0xCC1F6FEB); g.setStroke(dp(2), 0xFFC0F0FF); }
            else { g.setColor(0x66000000); g.setStroke(dp(1), 0x88C0C8D0); }
            filterTabs[i].setBackground(g);
        }
    }

    // ---------------- Adapter ----------------
    private static class ViewHolder {
        ImageView icon;
        TextView name;
        TextView status;
    }

    public class ItemdataAdapter extends BaseAdapter {
        private LayoutInflater inflater;
        private CatalogEntry[] data;

        public ItemdataAdapter(Context ctx, CatalogEntry[] entries) {
            this.inflater = (LayoutInflater) ctx.getSystemService(Context.LAYOUT_INFLATER_SERVICE);
            this.data = entries;
        }

        public int getCount() { return (data != null ? data.length : 0); }
        public Object getItem(int i) { return data[i]; }
        public long getItemId(int i) { return i; }

        public View getView(int i, View view, ViewGroup vg) {
            ViewHolder vh;
            CatalogEntry ce = data[i];
            if (view == null) {
                LinearLayout root = new LinearLayout(CharStore.this);
                root.setOrientation(LinearLayout.HORIZONTAL);
                root.setLayoutParams(new LinearLayout.LayoutParams(
                        LinearLayout.LayoutParams.MATCH_PARENT,
                        LinearLayout.LayoutParams.WRAP_CONTENT
                ));
                root.setPadding(dp(4), dp(3), dp(4), dp(3));

                LinearLayout row = new LinearLayout(CharStore.this);
                row.setOrientation(LinearLayout.HORIZONTAL);
                row.setLayoutParams(new LinearLayout.LayoutParams(
                        LinearLayout.LayoutParams.MATCH_PARENT,
                        LinearLayout.LayoutParams.WRAP_CONTENT
                ));
                row.setPadding(dp(4), dp(4), dp(4), dp(4));
                row.setGravity(Gravity.CENTER_VERTICAL);
                
                String[] parts = {"left", "center", "right"};
                for (String p : parts) {
                    String fn = "Store/window9_" + p + ".png";
                    saveFile(AndroidData.getFile(CharStore.this, fn), fn);
                }
            
                Bitmap bmpLeft   = BitmapFactory.decodeFile(AndroidData.getFile(CharStore.this, "Store/window9_left.png").getAbsolutePath());
                Bitmap bmpCenter = BitmapFactory.decodeFile(AndroidData.getFile(CharStore.this, "Store/window9_center.png").getAbsolutePath());
                Bitmap bmpRight  = BitmapFactory.decodeFile(AndroidData.getFile(CharStore.this, "Store/window9_right.png").getAbsolutePath());
            
                row.setBackground(new ThreePartDrawable(bmpLeft, bmpCenter, bmpRight));

                ImageView icon = new ImageView(CharStore.this);
                icon.setId(1);
                LinearLayout.LayoutParams ip = new LinearLayout.LayoutParams(dp(40), dp(40));
                ip.leftMargin = dp(4);
                icon.setLayoutParams(ip);
                row.addView(icon);

                TextView name = new TextView(CharStore.this);
                name.setId(2);
                name.setTextColor(Color.WHITE);
                name.setTextSize(14f);
                LinearLayout.LayoutParams np = new LinearLayout.LayoutParams(0, LinearLayout.LayoutParams.WRAP_CONTENT, 1f);
                np.leftMargin = dp(4);
                name.setLayoutParams(np);
                row.addView(name);

                TextView status = new TextView(CharStore.this);
                status.setId(3);
                status.setTextColor(Color.WHITE);
                status.setTextSize(14f);
                LinearLayout.LayoutParams sp = new LinearLayout.LayoutParams(
                        LinearLayout.LayoutParams.WRAP_CONTENT,
                        LinearLayout.LayoutParams.WRAP_CONTENT
                );
                sp.leftMargin = dp(4);
                status.setLayoutParams(sp);
                row.addView(status);

                root.addView(row);
                view = root;

                vh = new ViewHolder();
                vh.icon = icon;
                vh.name = name;
                vh.status = status;
                view.setTag(vh);
            } else {
                vh = (ViewHolder) view.getTag();
            }
            
            LinearLayout row = (LinearLayout) ((LinearLayout) view).getChildAt(0);
            Drawable bg = row.getBackground();

            if (tintedDrawable[0] == null) {
                tintedDrawable[0] = bg.mutate();
            }
            if (tintedDrawable[8] == null) {
                Bitmap bmpLeft2   = BitmapFactory.decodeFile(AndroidData.getFile(CharStore.this, "Store/window9_left.png").getAbsolutePath());
                Bitmap bmpCenter2 = BitmapFactory.decodeFile(AndroidData.getFile(CharStore.this, "Store/window9_center.png").getAbsolutePath());
                Bitmap bmpRight2  = BitmapFactory.decodeFile(AndroidData.getFile(CharStore.this, "Store/window9_right.png").getAbsolutePath());
                tintedDrawable[8] = new ThreePartDrawable(bmpLeft2, bmpCenter2, bmpRight2);
                tintedDrawable[8].setColorFilter(Color.GRAY, PorterDuff.Mode.MULTIPLY);
            }
            
            if (!ce.unlocked) {
                int color = getPriceColor(ce.price);
                int slot = getPriceColorSlot(ce.price);
                if (tintedDrawable[slot] == null) tintedDrawable[slot] = tintDrawable(tintedDrawable[0], color, row);
                if (color != -1) {
                    row.setBackground(tintedDrawable[slot]);
                } else {
                    row.setBackground(tintedDrawable[0]);
                }
            } else {
                row.setBackground(tintedDrawable[8]);
            }

            vh.name.setText(ce.name);
            vh.status.setText(ce.unlocked ? "Unlocked" : ce.price + " Ƶ");
            vh.status.setTextColor(ce.unlocked ? Color.GREEN : Color.WHITE);
            if (ce.icon != null) vh.icon.setImageBitmap(ce.icon);
            else vh.icon.setImageDrawable(null);

            return view;
        }
    }

    @Override
    public void onClick(View v) {
        if (v.getId() == id("item_listview")) finish();
    }
    
    public void saveFile(File file, String str) {
        if (!file.exists()) {
            try {
                Utility.writeDataFile(this, str, Utility.getBytes(getAssets().open(str)), false);
            } catch (IOException e) {
            }
        }
    }

    private int dp(int v) {
        return (int) (v * getResources().getDisplayMetrics().density);
    }
}