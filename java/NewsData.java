package com.gdgohan.tapbattle.apk;

import java.text.SimpleDateFormat;
import java.util.Date;
import java.util.Locale;
import android.content.Context;
import java.io.File;
import java.io.BufferedReader;
import java.io.FileReader;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;
import java.io.InputStream;
import java.io.ByteArrayOutputStream;
import java.net.URL;
import java.net.HttpURLConnection;
import android.os.Handler;
import android.os.Looper;

public class NewsData {
    public String dl_url = "";
    public String end = "";
    public String start = "";
    public String web_url = "";
    public final String imageUrl;
    public AndroidGLTexture updateTexture;
    public static NewsData news;
    public byte[] img;
    public boolean created;
    public volatile boolean imgReady;
    public static boolean draw;

    public static final SimpleDateFormat FORMAT =
            new SimpleDateFormat("yyyy/MM/dd", Locale.JAPAN);

    public NewsData(String raw) {
        this.imageUrl = raw != null ? raw.trim() : "";
    }
    
    public static void createNews() {
        File ini = AndroidData.getFile(Utility.activ, "Config/news.ini");
        news = load(ini);
        if (news != null && news.isValid()) {
            news.loadUpdateTexture(Utility.GetGlobalWork().gl, news);
        }
    }
    
    public static void drawBanner(GlobalWork gw) {
        if (news == null) NewsData.createNews();
        if (news != null && news.updateTexture != null)
            if (news.updateTexture.tex[0] == 0 && news.imgReady) {
                news.loadUpdateTexture(Utility.GetGlobalWork().gl, news);
                news.created = false;
            }
            news.drawUpdate(gw.gl, gw);
    }

    public Date parseDate(String v) {
        if (v == null || v.length() == 0) return null;
        try {
            return FORMAT.parse(v);
        } catch (Exception e) {
            return null;
        }
    }

    public boolean isValid() {
        return imageUrl.length() > 0;
    }

    public String getImageUrl() {
        return imageUrl;
    }
    
    public void loadUpdateTexture(final GL10 gl, final NewsData data) {
        try {
            updateTexture = new AndroidGLTexture();
            new Thread(new Runnable() {
                @Override
                public void run() {
                    img = readDataFromUrl(data.getImageUrl());
                    imgReady = true;
                }
            }).start();
        } catch (Exception e) {
            updateTexture = null;
        }
    }
    
    public void drawUpdate(GL10 gl, GlobalWork gw) {
    
        if (!imgReady || updateTexture == null || img == null) {
            return;
        }
        
        if (!created) {
            updateTexture.loadTexture(gl, img, 0, img.length, false);
            created = true;
        }
       
        int w = updateTexture.GetWidth();
        int h = updateTexture.GetHeight();
    
        int x = gw.iScreenDrawOffsetX - (w - 480);
        int y = gw.iScreenDrawOffsetY - (h - gw.iScreenScalHeight);
        
        float[] __coord = new float[12];
        int[] __vertex = new int[12];
        __coord[0] = 0; __coord[1] = 0;
        __coord[2] = 0; __coord[3] = 1;
        __coord[4] = 1; __coord[5] = 1;
        __coord[8] = 1; __coord[9] = 0;
    
        __vertex[0] = x;       __vertex[1] = -y;
        __vertex[2] = x;       __vertex[3] = -(y + h);
        __vertex[4] = x + w;   __vertex[5] = -(y + h);
        __vertex[8] = x + w;   __vertex[9] = -y;
        
<<<<<<< HEAD
        Graphics2D.getInstance().drawMode(gl, 2);
        Graphics2D.getInstance().setColor(gl, 255, 255, 255, 255);
=======
        Graphics2D.getInstance().clearMatrix(gl);
        Graphics2D.getInstance().drawMode(gl, 0);
        Graphics2D.getInstance().setColorGl(gl, 255, 255, 255, 255);
>>>>>>> deec5fe (commit)
        Graphics2D.getInstance().drawTexture(gl, updateTexture.GetImage(), __vertex, __coord);
        //Graphics2D.getInstance().drawTexture(gl, updateTexture.GetImage(), x, y, 0, 0, w, h, 0f, 0f, 1f, 1f, 0, 0, 1f, 1f);
        Graphics2D.getInstance().clearMatrix(gl);
        Graphics2D.getInstance().drawMode(gl, 0);
    }
    
    public static void start() {
        draw = true;
    }
    
    public static void stop() {
        draw = false;
    }

    /**
     * O news.ini local contém o endereço do news.ini remoto.
     * O arquivo remoto mantém o formato antigo: a primeira linha útil
     * contém diretamente a URL da imagem do banner.
     * Linhas vazias e comentários iniciados por # ou ; são ignorados.
     */
    public static NewsData load(File iniFile) {
        String remoteIniUrl = readFirstValue(iniFile);
        if (remoteIniUrl == null || remoteIniUrl.length() == 0) return null;

        String remoteIni = readTextFromUrl(remoteIniUrl);
        if (remoteIni == null) return null;

        String imageUrl = readFirstValue(remoteIni);
        if (imageUrl == null || imageUrl.length() == 0) return null;

        NewsData data = new NewsData(imageUrl);
        return data.isValid() ? data : null;
    }

    private static String readFirstValue(File file) {
        BufferedReader br = null;
        try {
            br = new BufferedReader(new FileReader(file));
            String line;
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.length() == 0 || line.startsWith("#") || line.startsWith(";"))
                    continue;
                return line;
            }
        } catch (Exception e) {
            return null;
        } finally {
            try { if (br != null) br.close(); } catch (Exception ignored) {}
        }
        return null;
    }

    private static String readFirstValue(String content) {
        if (content == null) return null;
        String[] lines = content.split("\\r?\\n");
        for (int i = 0; i < lines.length; i++) {
            String line = lines[i].trim();
            if (line.length() == 0 || line.startsWith("#") || line.startsWith(";"))
                continue;
            return line;
        }
        return null;
    }

    private static String readTextFromUrl(String urlStr) {
        HttpURLConnection con = null;
        InputStream is = null;
        ByteArrayOutputStream bos = null;
        try {
            URL url = new URL(urlStr);
            con = (HttpURLConnection) url.openConnection();
            con.setConnectTimeout(8000);
            con.setReadTimeout(8000);
            con.setRequestMethod("GET");
            con.setDoInput(true);
            con.connect();

            if (con.getResponseCode() != HttpURLConnection.HTTP_OK) return null;
            is = con.getInputStream();
            bos = new ByteArrayOutputStream();
            byte[] buffer = new byte[2048];
            int count;
            while ((count = is.read(buffer)) != -1) bos.write(buffer, 0, count);
            return new String(bos.toByteArray(), "UTF-8");
        } catch (Exception e) {
            return null;
        } finally {
            try { if (is != null) is.close(); } catch (Exception ignored) {}
            try { if (bos != null) bos.close(); } catch (Exception ignored) {}
            if (con != null) con.disconnect();
        }
    }

    public boolean checkDate(int i) {
        String str = "";
        String str2 = "";
        String str3 = "";
        if (this.start.length() == 0 || this.start.startsWith("0")) {
            return true;
        }
        Date date = new Date();
        SimpleDateFormat simpleDateFormat = i == 0 ? new SimpleDateFormat("yyyy/MM/dd", Locale.JAPANESE) : new SimpleDateFormat("yyyy/MM/dd", Locale.JAPANESE);
        try {
            str = simpleDateFormat.format(date);
            str2 = simpleDateFormat.format(SimpleDateFormat.getDateInstance().parse(this.start));
            if (this.end.length() > 1) {
                str3 = simpleDateFormat.format(SimpleDateFormat.getDateInstance().parse(this.end));
            }
        } catch (Exception e) {
        }
        if (str.compareTo(str2) < 0) {
            return false;
        }
        return str3.length() <= 1 || str.compareTo(str3) <= 0;
    }

    public String getDataURL() {
        return this.dl_url;
    }

    public String getWebURL() {
        return this.web_url;
    }
    
    public byte[] readDataFromUrl(String urlStr) {
        try {
            URL url = new URL(urlStr);
            HttpURLConnection con =
                    (HttpURLConnection) url.openConnection();

            con.setConnectTimeout(8000);
            con.setReadTimeout(8000);
            con.setDoInput(true);
            con.connect();

            InputStream is = con.getInputStream();
            ByteArrayOutputStream bos =
                    new ByteArrayOutputStream();

            byte[] buf = new byte[4096];
            int r;
            while ((r = is.read(buf)) != -1) {
                bos.write(buf, 0, r);
            }

            is.close();
            con.disconnect();

            return bos.toByteArray();

        } catch (Exception e) {
            return null;
        }
    }
}