package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.app.Dialog;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.os.Bundle;
import android.os.Build;
import android.view.View;
import android.view.Window;
import android.widget.Button;
import android.widget.HorizontalScrollView;
import android.widget.ImageButton;
import android.widget.ImageView;
import android.widget.LinearLayout;
import android.widget.RelativeLayout;
import android.widget.TextView;
import java.io.FileReader;
import java.io.BufferedReader;
import java.io.StringReader;
import java.io.IOException;
import java.net.URL;
import java.net.HttpURLConnection;
import android.os.Handler;
import android.os.Looper;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.util.ArrayList;
import java.util.List;
import android.graphics.drawable.Drawable;
import android.graphics.Color;
import android.view.Gravity;
import java.io.FileInputStream;

public class OnlineStoreActivity extends Activity {

    private LinearLayout container;
    private ImageButton btnVoltar;
    private List<OnlineChar> lista = new ArrayList<>();
    public volatile String iniContent = "";
    private String localStorePath;
    private String localPath;

    private int drawable(String n) {
        return getResources().getIdentifier(n, "drawable", getPackageName());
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

        RelativeLayout root = new RelativeLayout(this);
        root.setBackgroundResource(drawable("back"));

        RelativeLayout header = new RelativeLayout(this);
        RelativeLayout.LayoutParams headerParams = new RelativeLayout.LayoutParams(
                RelativeLayout.LayoutParams.MATCH_PARENT,
                dp(42)
        );
        header.setLayoutParams(headerParams);
        header.setBackgroundResource(drawable("bar"));
        header.setId(View.generateViewId());

        TextView shopText = new TextView(this);
        shopText.setText("SHOP");
        shopText.setTextColor(Color.WHITE);
        shopText.setTextSize(16f);
        shopText.setGravity(Gravity.CENTER_VERTICAL);
        RelativeLayout.LayoutParams params = new RelativeLayout.LayoutParams(
                RelativeLayout.LayoutParams.WRAP_CONTENT,
                RelativeLayout.LayoutParams.MATCH_PARENT
        );
        params.leftMargin = dp(10);
        shopText.setLayoutParams(params);

        header.addView(shopText);
        root.addView(header);

        HorizontalScrollView hsv = new HorizontalScrollView(this);
        RelativeLayout.LayoutParams hsvParams = new RelativeLayout.LayoutParams(
                RelativeLayout.LayoutParams.MATCH_PARENT,
                RelativeLayout.LayoutParams.MATCH_PARENT
        );
        hsvParams.addRule(RelativeLayout.BELOW, header.getId());
        hsv.setLayoutParams(hsvParams);
        container = new LinearLayout(this);
        container.setOrientation(LinearLayout.HORIZONTAL);
        RelativeLayout.LayoutParams lp = new RelativeLayout.LayoutParams(
                RelativeLayout.LayoutParams.MATCH_PARENT,
                RelativeLayout.LayoutParams.MATCH_PARENT
        );
        container.setLayoutParams(lp);
        hsv.addView(container);

        Button btnVoltar = new Button(this);
        btnVoltar.setText("Exit");
        btnVoltar.setTextSize(16);
        btnVoltar.setTextColor(Color.parseColor("#FFFFFFFF"));
        btnVoltar.setBackgroundResource(drawable("button_base"));
        RelativeLayout.LayoutParams lp2 = new RelativeLayout.LayoutParams(dp(110), dp(36));
        lp2.setMargins(0, 0, dp(10), 0);
        lp2.addRule(RelativeLayout.ALIGN_PARENT_RIGHT);
        btnVoltar.setLayoutParams(lp2);
        btnVoltar.setOnClickListener(new View.OnClickListener() {
            @Override
            public void onClick(View v) {
                finish();
            }
        });

        root.addView(hsv);
        root.addView(btnVoltar);

        setContentView(root);
        
        localPath = AndroidData.getFile(this, "").getAbsolutePath();
        localStorePath = localPath + "/Store";

        carregarIni();
    }

    private void carregarIni() {
        try {
            new Thread(new Runnable() {
    @Override
    public void run() {
        try {
            // Ler o TXT local
            File txt = new File (localStorePath, "link.txt");
            if (txt == null) return;
            BufferedReader br = new BufferedReader(new FileReader(txt));
            String url = br.readLine();
            
            boolean z = false;
            if (url != null && url.startsWith("//")) url = br.readLine();
            if (url == null || url.isEmpty() || !url.startsWith("http")) z = true;
            br.close();
            
            BufferedReader reader = null;
            FileInputStream filein = null;
            
            if (Utility.DebugMode2() && z) filein = Utility.getFileIn("Store/Online/OnlineStoreExample.ini");
            if (filein == null) {
                URL u = new URL(url);
                HttpURLConnection conn = (HttpURLConnection) u.openConnection();
                InputStream iniStream = conn.getInputStream();
                reader = new BufferedReader(new InputStreamReader(iniStream));
            } else {
                reader = new BufferedReader(new InputStreamReader(filein));
            }
            StringBuilder sb = new StringBuilder();
            String line;

            while ((line = reader.readLine()) != null) {
                sb.append(line).append("\n");
            }

            iniContent = sb.toString();

            // Voltar para a UI
            Handler h = new Handler(Looper.getMainLooper());
            h.post(new Runnable() {
                @Override
                public void run() {
                    BufferedReader br = new BufferedReader(new StringReader(iniContent));

            String linha;
            OnlineChar atual = null;
            try {
                while ((linha = br.readLine()) != null) {
                    linha = linha.trim();
                    if (linha.length() == 0) continue;
    
                    if (linha.startsWith("//") || linha.startsWith(";") || linha.startsWith("#")) continue;

                    if (linha.startsWith("[") && linha.endsWith("]")) {
                        if (atual != null) lista.add(atual);
                        // [stage:id] / [subchar:id] / [saga:id] = pacote extra (zip em pack=)
                        String[] ex = ExtrasInstaller.parseExtraHeader(linha.substring(1, linha.length() - 1));
                        if (ex != null) {
                            atual = new OnlineChar();
                            atual.type = ex[0];
                            atual.extraId = ex[1];
                            atual.thumb = ""; atual.img1 = ""; atual.img2 = ""; atual.img3 = "";
                            atual.name = ex[1]; atual.description = ""; atual.price = "";
                            continue;
                        }
                        // [XX] = char novo (proximo numero livre) | [XX-R] = substitui o char XX
                        OnlineStoreIds.Header hd = OnlineStoreIds.parseHeader(linha.substring(1, linha.length() - 1));
                        if (hd == null) {
                            atual = null; // cabecalho invalido: ignora a secao inteira
                            continue;
                        }
                        atual = new OnlineChar();
                        atual.id = hd.number;
                        atual.replace = hd.replace;
                        continue;
                    }
    
                    if (atual != null && linha.indexOf("=") > 0) {
                        String[] p = linha.split("=", 2);
                        String k = p[0].trim();
                        String v = p[1].trim();
    
                        if (k.equals("name")) atual.name = v;
                        else if (k.equals("description")) atual.description = v;
                        else if (k.equals("price")) atual.price = v;
                        else if (k.equals("thumb")) atual.thumb = v;
                        else if (k.equals("img1")) atual.img1 = v;
                        else if (k.equals("img2")) atual.img2 = v;
                        else if (k.equals("img3")) atual.img3 = v;
                        else if (k.equals("pack")) atual.pack = v;
                        else if (k.equals("pac1")) atual.pac1 = v;
                        else if (k.equals("pac2")) atual.pac2 = v;
                        else if (k.equals("pac3")) atual.pac3 = v;
                        else if (k.equals("x")) atual.cropX = parseIntOr(v, atual.cropX);
                        else if (k.equals("y")) atual.cropY = parseIntOr(v, atual.cropY);
                        else if (k.equals("size")) atual.cropSize = parseIntOr(v, atual.cropSize);
                    }
                }
            } catch (IOException e) {
            }

            if (atual != null) lista.add(atual);
            
            montarLista();
                }
            });

        } catch (IOException e) {
            e.printStackTrace();
        }
    }
}).start();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    private void montarLista() {
        for (int i = 0; i < lista.size(); i++) {
            final OnlineChar ch = lista.get(i);

            LinearLayout item = new LinearLayout(this);
            Bitmap bmpLeft   = BitmapFactory.decodeFile(new File(localStorePath, "window9_left.png").getAbsolutePath());
            Bitmap bmpCenter = BitmapFactory.decodeFile(new File(localStorePath, "window9_center.png").getAbsolutePath());
            Bitmap bmpRight  = BitmapFactory.decodeFile(new File(localStorePath, "window9_right.png").getAbsolutePath());
            item.setBackground(new ThreePartDrawable(bmpLeft, bmpCenter, bmpRight));
            item.setOrientation(LinearLayout.VERTICAL);
            item.setPadding(dp(8), dp(8), dp(8), dp(8));

            ImageView iv = new ImageView(this);
            iv.setLayoutParams(new LinearLayout.LayoutParams(dp(150), dp(150)));
            carregarImagem(ch.thumb, iv);
            
            TextView tv = new TextView(this);
            tv.setText(ch.type == null ? ch.name : "[" + ExtrasInstaller.typeFolder(ch.type).replaceAll("s$", "") + "] " + ch.name);

            item.addView(iv);
            item.addView(tv);

            item.setOnClickListener(new View.OnClickListener() {
                public void onClick(View v) {
                    abrirDialog(ch);
                }
            });

            container.addView(item);
        }
    }

    private void abrirDialog(final OnlineChar ch) {

        final Dialog d = new Dialog(this);
        d.requestWindowFeature(Window.FEATURE_NO_TITLE);

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);

        Bitmap bmpLeft   = BitmapFactory.decodeFile(new File(localStorePath, "window9_left.png").getAbsolutePath());
        Bitmap bmpCenter = BitmapFactory.decodeFile(new File(localStorePath, "window9_center.png").getAbsolutePath());
        Bitmap bmpRight  = BitmapFactory.decodeFile(new File(localStorePath, "window9_right.png").getAbsolutePath());
        root.setBackground(new ThreePartDrawable(bmpLeft, bmpCenter, bmpRight));

        HorizontalScrollView hsv = new HorizontalScrollView(this);
        LinearLayout slide = new LinearLayout(this);
        slide.setOrientation(LinearLayout.HORIZONTAL);

        slide.addView(criarImgSlide(ch.img1));
        slide.addView(criarImgSlide(ch.img2));
        slide.addView(criarImgSlide(ch.img3));

        hsv.addView(slide);

        Button btnDown = new Button(this);
        btnDown.setText("Download");
        btnDown.setOnClickListener(new View.OnClickListener() {
            public void onClick(View v) {
                if (ch.type != null) baixarExtra(ch);
                else baixarPacotes(ch);
                d.dismiss();
            }
        });

        root.addView(hsv);
        root.addView(btnDown);

        d.setContentView(root);
        d.show();
    }

    private ImageView criarImgSlide(String url) {
        ImageView iv = new ImageView(this);
        LinearLayout.LayoutParams lp =
                new LinearLayout.LayoutParams(dp(250), dp(250));
        lp.setMargins(dp(8), dp(8), dp(8), dp(8));
        iv.setLayoutParams(lp);
        carregarImagem(url, iv);
        return iv;
    }

    private void carregarImagem(final String url, final ImageView iv) {
        if (!url.startsWith("http")) {
            Bitmap bmp = BitmapFactory.decodeFile(new File(localStorePath, "Online/" + url).getAbsolutePath());
            iv.setImageBitmap(bmp);
            return;
        }
        new Thread(new Runnable() {
            public void run() {
                try {
                    InputStream is = new java.net.URL(url).openStream();
                    final Bitmap bmp = BitmapFactory.decodeStream(is);

                    runOnUiThread(new Runnable() {
                        public void run() {
                            iv.setImageBitmap(bmp);
                        }
                    });

                } catch (Exception e) {
                    e.printStackTrace();
                }
            }
        }).start();
    }
    
    public interface DeleteCallback {
        void onResult(boolean replaced);
    }
    
    public void deleteF(final File out, final DeleteCallback callback) {
        if (!out.exists()) {
            callback.onResult(true);
            return;
        }
        showReplaceFileDialog(out.getName(), new Runnable() {
            @Override
            public void run() {
                new Thread(new Runnable() {
                    @Override
                    public void run() {
                        out.delete();
                        runOnUiThread(new Runnable() {
                            @Override
                            public void run() {
                                if (callback != null) callback.onResult(true);
                            }
                        });
                    }
                }).start();
            }
        }, new Runnable() {
            @Override
            public void run() {
                runOnUiThread(new Runnable() {
                    @Override
                    public void run() {
                        Utility.showToast("The file was not replaced");
                        if (callback != null) callback.onResult(false);
                    }
                });
            }
        });
    }
        
    private void salvarThumb(final String url, final String nomeArquivo) {
        if (!url.startsWith("http")) {
            Utility.copyFile(new File(localStorePath, "Online/" + url), new File(localStorePath, nomeArquivo));
            return;
        }
        final File out = new File(localStorePath, nomeArquivo);
        deleteF(out, new DeleteCallback() {
            @Override
            public void onResult(boolean replaced) {
                if (replaced) {
                    try {
                        InputStream is = new java.net.URL(url).openStream();
                        if (is == null) {
                            Utility.showToast("Error trying to open URL stream.");
                            return;
                        }
                        FileOutputStream fos = new FileOutputStream(out);
                        byte[] buf = new byte[4096];
                        int len;
                        while ((len = is.read(buf)) > 0) fos.write(buf, 0, len);
                        fos.close();
                        is.close();
                    } catch (Exception e) {
                        e.printStackTrace();
                    }
                } else {
                    Utility.showToast("Operation cancelled");
                }
            }
        });
    }
    
    private static volatile boolean baixando = false;

    // ---------------- Extras: [stage:id] / [subchar:id] / [saga:id] ----------------

    private File extrasRoot() {
        return new File(localPath, "Store/Extras");
    }

    private void baixarExtra(final OnlineChar ch) {
        if (ch.pack == null || ch.pack.length() == 0) {
            Utility.showToast("Invalid entry: pack is required.");
            return;
        }
        if (!ExtrasInstaller.validId(ch.extraId)) {
            Utility.showToast("Invalid entry: bad id.");
            return;
        }
        if (baixando) {
            Utility.showToast("A download is already in progress.");
            return;
        }
        File dest = ExtrasInstaller.packDir(extrasRoot(), ch.type, ch.extraId);
        if (dest.exists()) {
            showReplaceFileDialog(ch.extraId, new Runnable() {
                public void run() { instalarExtra(ch); }
            }, new Runnable() {
                public void run() { Utility.showToast("Operation cancelled"); }
            });
        } else {
            instalarExtra(ch);
        }
    }

    private void instalarExtra(final OnlineChar ch) {
        baixando = true;
        new Thread(new Runnable() {
            public void run() {
                try {
                    InputStream is = ch.pack.startsWith("http") ? new java.net.URL(ch.pack).openStream()
                            : (ch.pack.contains("..") ? null : Utility.getFileIn("Store/Online/" + ch.pack));
                    if (is == null) {
                        Utility.showToast("Error trying to open URL stream.");
                        return;
                    }
                    File dest;
                    try {
                        dest = ExtrasInstaller.install(is, extrasRoot(), ch.type, ch.extraId, ch.price, backIdsDoJogoBase());
                    } finally {
                        try { is.close(); } catch (Exception ignored) {}
                    }
                    if (!new File(dest, "icon.png").isFile() && !new File(dest, "mod_icon.png").isFile()) gerarIconeExtra(ch, new File(dest, "icon.png"));
                    StoreExtras.applyOwned(OnlineStoreActivity.this); // se ja era comprado, a versao nova vale na hora
                    Utility.showToast("Done. " + ch.extraId + " installed. Unlock it in the Store.");
                } catch (Exception e) {
                    e.printStackTrace();
                    Utility.showToast("Install failed: " + e.getMessage());
                } finally {
                    baixando = false;
                }
            }
        }).start();
    }

    /** backNN.pac do jogo base: pasta de dados + assets (os pacotes extras ficam de fora). */
    private java.util.Set<Integer> backIdsDoJogoBase() {
        List<String> nomes = new ArrayList<String>();
        File[] arquivos = new File(localPath).listFiles();
        if (arquivos != null) for (File f : arquivos) nomes.add(f.getName());
        try {
            String[] assets = getAssets().list("");
            if (assets != null) for (String a : assets) nomes.add(a);
        } catch (Exception ignored) {
        }
        return ExtrasInstaller.backIdsIn(nomes);
    }

    /** Pacote sem icone: usa a miniatura do catalogo, recortada por x/y/size como nos chars. */
    private void gerarIconeExtra(OnlineChar ch, File out) {
        try {
            if (ch.thumb == null || ch.thumb.length() == 0) return;
            Bitmap original;
            if (ch.thumb.startsWith("http")) {
                InputStream is = new java.net.URL(ch.thumb).openStream();
                try { original = BitmapFactory.decodeStream(is); } finally { is.close(); }
            } else {
                original = BitmapFactory.decodeFile(new File(localStorePath, "Online/" + ch.thumb).getAbsolutePath());
            }
            if (original == null) return;
            int x = Math.max(0, Math.min(ch.cropX, original.getWidth() - 1));
            int y = Math.max(0, Math.min(ch.cropY, original.getHeight() - 1));
            int size = Math.min(ch.cropSize, Math.min(original.getWidth() - x, original.getHeight() - y));
            if (size <= 0) return;
            Bitmap cropped = Bitmap.createBitmap(original, x, y, size, size);
            FileOutputStream fos = new FileOutputStream(out);
            try { cropped.compress(Bitmap.CompressFormat.PNG, 100, fos); } finally { fos.close(); }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }

    private void baixarPacotes(final OnlineChar ch) {
        if (ch.pac1 == null || ch.pac2 == null || ch.pac3 == null) {
            Utility.showToast("Invalid entry: pac1, pac2 and pac3 are required.");
            return;
        }
        if (baixando) {
            Utility.showToast("A download is already in progress.");
            return;
        }
        baixando = true;
        new Thread(new Runnable() {
            public void run() {
                try {
                    // [XX-R]: substitui o char XX (nomes vindos da URL, como antes)
                    // [XX]  : char novo, usa o proximo numero livre e renomeia os pacs para ele
                    final int target = ch.replace ? ch.id : proximoIdLivre();
                    if (ch.replace) {
                        baixarUm(ch.pac1, OnlineStoreIds.ultimoSegmento(ch.pac1));
                        baixarUm(ch.pac2, OnlineStoreIds.ultimoSegmento(ch.pac2));
                        baixarUm(ch.pac3, OnlineStoreIds.ultimoSegmento(ch.pac3));
                    } else {
                        baixarUm(ch.pac1, OnlineStoreIds.nomeLocal(ch.pac1, 1, target));
                        baixarUm(ch.pac2, OnlineStoreIds.nomeLocal(ch.pac2, 2, target));
                        baixarUm(ch.pac3, OnlineStoreIds.nomeLocal(ch.pac3, 3, target));
                    }

                    gerarPacDePreview(ch, target);
                    Utility.saveOnlineChar(target, ch.name + "|" + ch.description, ch.price);
                    touhouflowerstap.ensureTotalChars(target + 1);
                    Utility.showToast("Done. Char " + Utility.InttoString(2, target) + (ch.replace ? " (replaced)." : " (new)."));
                } finally {
                    baixando = false;
                }
            }
        }).start();
    }

    /** Proximo numero depois do ultimo char do armazenamento (pasta do jogo + assets). */
    private int proximoIdLivre() {
        List<String> nomes = new ArrayList<String>();
        File[] arquivos = new File(localPath).listFiles();
        if (arquivos != null) for (File f : arquivos) nomes.add(f.getName());
        try {
            String[] assets = getAssets().list("");
            if (assets != null) for (String a : assets) nomes.add(a);
        } catch (Exception ignored) {
        }
        int id = OnlineStoreIds.proximoId(nomes);
        // garantia extra: nunca cair em cima de um char que ja exista (inclusive em assets)
        while (charExiste(id)) id++;
        return id;
    }

    private boolean charExiste(int id) {
        String nn = Utility.InttoString(2, id);
        return Utility.checkFile(this, "char" + nn + ".pac")
                || Utility.checkFile(this, "chardemo" + nn + ".pac")
                || Utility.checkFile(this, "charf00" + nn + ".pac");
    }

    private static int parseIntOr(String v, int def) {
        try {
            return Integer.parseInt(v.trim());
        } catch (Exception e) {
            return def;
        }
    }

    private void baixarUm(final String url, final String nomeFinal) {
        final File out = new File(localPath, nomeFinal);
        deleteF(out, new DeleteCallback() {
            @Override
            public void onResult(boolean replaced) {
                if (replaced) {
                    try {
                        InputStream is = null;
                        if (!url.startsWith("http")) is = Utility.getFileIn("Store/Online/" + url);
                        else is = new java.net.URL(url).openStream();
                        if (is == null) {
                            Utility.showToast("Error trying to open URL stream.");
                            return;
                        }
                        FileOutputStream fos = new FileOutputStream(out);
                        byte[] buf = new byte[4096];
                        int len;
                        while ((len = is.read(buf)) > 0) fos.write(buf, 0, len);
                        fos.close();
                        is.close();
                    } catch (Exception e) {
                        e.printStackTrace();
                    }
                } else {
                    Utility.showToast("Operation cancelled");
                }
            }
        });
    }
    
    private void gerarPacDePreview(final OnlineChar ch, final int target) {
        final String str = "char" + Utility.InttoString(2, target) + ".png";
        new Thread(new Runnable() {
            @Override
            public void run() {
                salvarThumb(ch.thumb, str);
                // recorte (x, y, size) vem da propria secao do .ini ([XX] ou [XX-R])
                int x = ch.cropX, y = ch.cropY, size = ch.cropSize;

                try {
                    File previewFile = new File(localStorePath, str);
                    if (!previewFile.exists()) return;
        
                    Bitmap original = BitmapFactory.decodeFile(previewFile.getAbsolutePath());
                    if (original == null) return;
        
                    if (x + size > original.getWidth()) size = original.getWidth() - x;
                    if (y + size > original.getHeight()) size = original.getHeight() - y;
        
                    final Bitmap cropped = Bitmap.createBitmap(original, x, y, size, size);
        
                    final File out = new File(localStorePath, str);
                    deleteF(out, new DeleteCallback() {
                        @Override
                        public void onResult(boolean replaced) {
                            if (replaced) {
                                try {
                                    FileOutputStream fos = new FileOutputStream(out);
                                    cropped.compress(Bitmap.CompressFormat.PNG, 100, fos);
                                    fos.close();
                                } catch (Exception e) {
                                    e.printStackTrace();
                                }
                            } else {
                                Utility.showToast("Operation cancelled");
                            }
                        }
                    });
                } catch (Exception e) {
                    e.printStackTrace();
                }
            }
        }).start();
    }

    private int dp(int v) {
        return (int)(v * getResources().getDisplayMetrics().density);
    }
    
    private void showReplaceFileDialog(final String nomeArquivo, final Runnable onConfirm, final Runnable onCancel) {
        runOnUiThread(new Runnable() {
            @Override
            public void run() {
                android.app.AlertDialog.Builder builder = new android.app.AlertDialog.Builder(OnlineStoreActivity.this);
                builder.setTitle("Replace file?");
                builder.setMessage("The file " + nomeArquivo + " It already exists. Do you want to replace it?");
                builder.setCancelable(false);
    
                builder.setPositiveButton("Yes", new android.content.DialogInterface.OnClickListener() {
                    @Override
                    public void onClick(android.content.DialogInterface dialog, int which) {
                        if (onConfirm != null) onConfirm.run();
                    }
                });
    
                builder.setNegativeButton("No", new android.content.DialogInterface.OnClickListener() {
                    @Override
                    public void onClick(android.content.DialogInterface dialog, int which) {
                        if (onCancel != null) onCancel.run();
                    }
                });
    
                builder.show();
            }
        });
    }
        
    public class OnlineChar {
        public int id;                 // numero da secao: [XX] ou [XX-R]
        public boolean replace;        // true = [XX-R] (substitui o char XX)
        public int cropX = 0, cropY = 0, cropSize = 128;
        public String name;
        public String description;
        public String price;
        public String thumb;
        public String img1;
        public String img2;
        public String img3;
        public String pac1;
        public String pac2;
        public String pac3;
        public String type;            // != null: pacote extra ("stage", "subchar" ou "saga")
        public String extraId;         // id do pacote extra ([stage:ID])
        public String pack;            // zip do pacote extra
    }
}