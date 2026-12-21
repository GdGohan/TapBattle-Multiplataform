//
// Decompiled by Jadx - 973ms
//
package com.gdgohan.tapbattle.apk;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.net.Uri;
import android.os.Environment;
import android.os.Vibrator;
import android.util.Log;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.RandomAccessFile;
import android.os.Build;
import android.util.DisplayMetrics;
import android.view.WindowManager;
import android.graphics.Rect;
import android.graphics.Insets;
import android.view.WindowInsets;
import java.lang.reflect.*;
import java.io.BufferedReader;
import java.io.FileReader;
import java.io.BufferedWriter;
import java.io.FileWriter;
import java.security.MessageDigest;
import android.content.pm.PackageInfo;
import java.io.InputStreamReader;
import android.widget.Toast;
import android.os.Handler;
import android.os.Looper;
import java.util.List;
import java.util.ArrayList;
import java.util.regex.Pattern;
import java.util.Map;
import java.io.ByteArrayInputStream;
import android.util.Base64;
import java.io.OutputStream;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import android.view.KeyEvent;
import Utils.*;
import java.util.Collections;
import java.util.Arrays;

public class Utility {
    private static final String TAG = "Utility";
    private static int ac;
    public static Context activ;
    private static GlobalWork gw = null;
    private static Vibrator vibrator = null;
    private static final ByteArrayOutputStream bo = new ByteArrayOutputStream(5120);
    private static final byte[] arr = new byte[1024];
    private static int cards = -1;
    private static int backs = -1;
    public static ConnectionManajer cm = new ConnectionManajer();
    public static List<AndroidGLTexture> GIFtex = new ArrayList<>();
    public static boolean[] firstRead = new boolean[17];
    public static volatile boolean[] check = new boolean[firstRead.length];
    public static int[] checkInt = new int[500];
    public static int[] checkInt2 = new int[500];
    public static int[] checkInt3 = new int[500];
    public static boolean story = false;
    public static Utils.GamepadInput gamepad = new Utils.GamepadInput();
    public static HashSet<Integer> activeThisFrame = new HashSet<>();
    public static HashSet<Integer> activeLastFrame = new HashSet<>();
    public static WhiteBallController whiteBall;
    public static boolean useM = false;
    static StickCfg leftStick;
    static DpadCfg dpad;
    static HashMap<String, ButtonCfg> buttons = new HashMap<>();
    public static int[] ZoomIn;
    public static int[] ZoomOut;
    
    static class StickCfg {
        int cx, cy, radius, id;
        float deadzone;
    }
    
    static class DpadCfg {
        int upX, upY;
        int downX, downY;
        int leftX, leftY;
        int rightX, rightY;
        int ldownX, ldownY;
        int rdownX, rdownY;
        int lupX, lupY;
        int rupX, rupY;
        int id;
    }
    
    static class ButtonCfg {
        String name;
        int x, y;
        int id;
    }

    public static void writeExtraFiles() {
        for (int i = 0; i < checkInt.length; i++) checkInt[i] = -1;
        for (int i = 0; i < checkInt2.length; i++) checkInt2[i] = -1;
        for (int i = 0; i < checkInt3.length; i++) checkInt3[i] = -1;
        File dir = getOwnFolder("Config");
        File mainDir = getOwnFolder("");
        File storeDir = getOwnFolder("Store");
        writeFromAssets("Store");
        writeFromAssets("Config");
        writeFromAssets("Mods");
        
        createFileIfNotExists(dir, "PreBattle.dac",
                "MusicMenuInArcade=false"
        );
        
        createFileIfNotExists(dir, "Audio.dac",
                "Extra audio function made by GdGohan\n" +
                "//$SE_STOPBGM:19 $TIME:10\n" +
                "//$SE_STOPBGM:20 $TIME:10\n" +
                "//$SE_MP: 19 20\n"
        );
        createFileIfNotExists(dir, "AudioSND.dac",
                "$SND_55:bgm_03=Test\n" +
                "$SND_56:bgm_04\n" +
                "$SND_57:bgm_05\n" +
                "$SND_58:bgm_06\n" +
                "$SND_59:bgm_07\n" +
                "$SND_60:bgm_14\n" +
                "$SND_61:bgm_15\n" +
                "$SND_62:bgm_02\n" +
                "$SND_:bgm_17=Solid State Scouter\n" +
                "$SND_:bgm_18=FLOW - Cha-La Head-Cha-La\n" +
                "$SND_:bgm_19=FLOW - Hero - Kibou no uta\n" +
                "$SND_:bgm_20=FLOW - Hero - Kibou no uta - Instrumental (2020 Live)"
        );
        createFileIfNotExists(dir, "BackDestruction.dac",
                "//NEWBACK:2 ABACK:0 SE:25\n"
        );
        createFileIfNotExists(dir, "BackNo.dac",
                "$BACK_:0=Stage 1\n" +
                "$BACK_:1=Stage 2\n" +
                "$BACK_:2=Stage 3\n" +
                "$BACK_:3=Stage 4\n"
        );
        createFileIfNotExists(dir, "CharUnlocked.sav",
        "//ALL"
        );
        createFileIfNotExists(dir, "CharTransformation.dac",
                "ACHAR:0 TCHAR:9 SYNCHROSPEED:0.5\nACHAR:9 TCHAR:0 SYNCHRO:45 SYNCHROSPEED:0.8 LIFE:80\n" +
                "ACHAR:13 SUBCHAR:0 SYNCHRO:20 SYNCHROSPEED:1.15 LIFE:50"
        );
        createFileIfNotExists(dir, "ExtraSlot.dac",
                "//Folder: slots/CHARXX/charxx_y.pac, chardemoxx_y.pac, charf0xxx_y.pac\n" +
                "//ACHAR:0 ECHAR:_slot1=Goku 02\n"
        );
        createFileIfNotExists(dir, "SwapChar.dac",
                "//PCHAR: 0 SE: 6\n"
        );
        createFileIfNotExists(dir, "Power.dac",
                "//Gradual Increase (GI): the character grows stronger as the enemy hits him (Saitama style).\n" +
                "//One block per character; a block starts at 'Gradual increase' and ends at the next one.\n" +
                "//Type=EnemyPower: grows with the enemy's power (damage taken, as % of his life bar).\n" +
                "//Change=Life,Strength,Synchro (omit or All = everything). Life = damage resistance, Strength = attack, Synchro = synchro gain.\n" +
                "//Vulnerability (GI)=true/false or a number (true = 0.5): a hit stronger than anything he adapted to deals extra damage.\n" +
                "//Optional: Rate=2.0 (growth speed) | Max=5.0 (max multiplier) | Adapt=0.5 (0..1, how fast he adapts to a stronger hit)\n" +
                "//Gradual increase=char13\n" +
                "//Type=EnemyPower\n" +
                "//Change=Life,Strength,Synchro\n" +
                "//Vulnerability (GI)=true\n"
        );
        createFileIfNotExists(dir, "CameraZoom.dac",
                "useCustomZoom=true\nZoomIn\n0|20|0|120|120|100\n\nZoomOut\n0|-10|0|80|80|90"
        );
        createFileIfNotExists(dir, "NewShadow.dac",
                "useShadow=false\n// ShadowMode=blob (elipse no chao) | reflection (reflexo antigo, so com paleta)\nShadowMode=blob\nShadowWidth=64\nShadowHeight=16\nShadowAlpha=110\nShadowYOffset=0\nShadowFadeDist=120\nShadowMinScale=40\n// ShadowImage=Config/shadow.png (opcional)\n"
        );
        createFileIfNotExists(dir, "BackShadow.dac",
                "4=false"
        );
        // Icons.dac (menu antigo por icones do pac) esta aposentado: nao e mais criado por padrao,
        // mas continua funcionando se o arquivo existir e NewMenu.dac estiver com UseMenu=false.
        createFileIfNotExists(dir, "NewMenu.dac",
                "//New character selection menu (replaces Icons.dac, which is now optional)\n" +
                "//Character icon: Store/charNN.png (NN = 2-digit ID) on the background Config/select/base.png\n" +
                "//Slot positions: Config/select/select.ini (generated by editor_layout_selecao.html)\n" +
                "UseMenu=true\nPersistentMenu=true\n" +
                "Layout=select.ini\nBase=base.png\nSelected=selected.png|behind\n" +
                "//AREAX/AREAY: Layout position on screen 480x320 (omit = centered)\n" +
                "//AREAX=0\n//AREAY=0\n" +
                "//Padding: icon margin within the slot, in pixels\nPadding=0\n" +
                "//Smooth=true Smooth the icon when resizing.\nSmooth=false\n" +
                "//Elements=elements.ini (optional, in Config/select): title, counter, name, portrait, buttons, frames... see elements.ini\n" +
                "Elements=elements.ini"
        );
        createFileIfNotExists(dir, "Examples.txt", "effect.pac\ndac:\n\n$ANO_416: {\n      $PRIO: -2, \n      $MPTS:{ \n         $MPT_0:{" +
        "            $TIME: 30, $IMG: 85, $MID:[-152, -8], $OPT:{$FLAG: 0, $DATA: B[0,0,1,0]}, $RAZ:{$ROT: 0, $ALPHA: 255, $XZOOM: 600, $YZOOM: 460}, " +
        "         }, \n         $MPT_1:{\n            $TIME: 90, $IMG: 85, $MID:[-152, -8], $RAZ:{$ROT: 0, $ALPHA: 0, $XZOOM: 600, $YZOOM: 460}, \n         }, " +
        "         $MPT_2:{\n            $TIME: 60, $IMG: 85, $MID:[-152, -8], $OPT:{$FLAG: 0, $DATA: B[0,0,1,0]}, $RAZ:{$ROT: 0, $ALPHA: 0, $XZOOM: 600, $YZOOM: 460}, " +
        "         }, \n         $MPT_3:{\n            $TIME: 1, $IMG: 85, $MID:[-152, -8], $RAZ:{$ROT: 0, $ALPHA: 255, $XZOOM: 600, $YZOOM: 460}, $SE:27,\n         }, " +
        "      },\n   },\n\n   BackDestruction.dac:\n\n   NEWBACK: 11 ABACK:0 SE:26\n\n   ABACK (Current)\n\n   $SE:number = se_number -1.ogg\n\n   SE_MP: = se_+number.ogg"
        );
        createFileIfNotExists(storeDir, "CharDescription.txt",
                "Goku SSJ|Starting character\nKrillin\nGohan SSJ\nPiccolo\nVegeta\n" +
                "Freeza\nCell\nTrunks\nMajin Boo\nGoku SSJ3\nGotenks SSJ3\n" +
                "Bardock\nVegitto SSJ\nGoku SSJ God|BoG\nBeerus|God of Destruction\n" +
                "Bardock SSJ|The first Super Saiyan"
        );
        createFileIfNotExists(storeDir, "CardDescription.txt",
                "Goku SSJ God Card|Card of a new Super Saiyan God\nBeerus Card|Card of a God of Destruction"
        );
        createFileIfNotExists(storeDir, "CharValues.txt",
                "1\n1\n1\n1\n1\n2\n3\n2\n3\n3\n3\n2\n4\n14\n14\n7.2"
        );
        createFileIfNotExists(storeDir, "CardValues.txt",
                "45\n50"
        );
        createFileIfNotExists(getOwnFolder("Extra"), "Extra.txt",
                "http://web.archive.org/web/20150412230131/http://dbtb.channel.or.jp/\n" +
                "http://web.archive.org/web/20141220030900/http://dbrpg.bngames.net/\n" +
                "http://web.archive.org/web/20140914202837/http://dbus.bngames.net/\n" +
                "https://m.youtube.com/watch?v=Pb859BsRQ3k\n" +
                "https://youtu.be/kBxh4_imdLo?si=6SM4j7KwL26poiaM\n" +
                "https://youtu.be/F0c26hDPr5E?si=KTuUXqWS5NEsrNKT\n" +
                "com.namcobandaigames.dragonballrpg\n" +
                "com.namcobandaigames.dragonballtap.apk\n" +
                "com.namcobandaigames.dragonballswipe\n" +
                "http://web.archive.org/web/https://play.google.com/store/apps/details?id=packageid\n" +
                "ドラゴンボール タップバトル\n" +
                "https://youtu.be/tz1AWl6dz4Q?si=c8gKNl1lNI1o6YnN\n" +
                "https://youtu.be/Netdlf4-gB0?si=Z9sbgM6jLOgc6P5w\n" +
                "http://web.archive.org/web/http://www.bandainamcogames.co.jp/cs/list/dragonball/tagvs/\n" +
                "https://db-zenkai.com/?utm_source=youtube&utm_medium=direct&utm_campaign=direct"
        );
        getOwnFolder("Store/Online");
        createFileIfNotExists(storeDir, "OnlineStoreExample.ini",
                "//[XX]   = NEW character: use the next free number after the last character (characters are renamed)\n" +
                "//[XX-R] = REPLACE: replaces character number XX\n" +
                "[13]\nname = X1\ndescription = test\nprice = 0.0\nthumb = https://site.com/char01/thumb.png\nimg1 = https://site.com/char13/01.png\n" +
                "img2 = https://site.com/char13/02.png\nimg3 = https://site.com/char13/03.png\npac1 = https://site.com/char13/char13.pac\n" +
                "pac2 = https://site.com/char13/chardemo13.pac\npac3 = https://site.com/char13/charf0013.pac\nx=155\ny=79\nsize=137\n"
        );
        createFileIfNotExists(storeDir, "link.txt",
                "//To test a local ini (in DebugMode2 only): Online/OnlineStoreExample.ini\nhttps://github.com/GdGohan/TapUtilPlus/raw/refs/heads/main/CHARS/OnlineStoreExample.ini"
        );
        createFileIfNotExists(dir, "BackScroll.sav",
                "BackScroll=true"
        );
        createFileIfNotExists(dir, "BattleBgm.dac",
                "useBattleBGM=true\nFinal:3=1\n3=1\n4=1\n5=1\n14=1\n15=1\n6=1\n7=1\n17=1\n18=1\n19=1\n20=1"
        );
        createFileIfNotExists(dir, "gamepad.cfg",
                "[LEFT_STICK]\nCENTER_X=44\nCENTER_Y=236\nRADIUS=48\nDEADZONE=0.25\nID=100\n\n[DPAD]\nUP=44,195\nDOWN=44,272\nLEFT=-11,236\nLEFTUP=-11,195\nLEFTDOWN=-11,272\nRIGHT=72,236" +
                "\nRIGHTUP=72,195\nRIGHTDOWN=72,272\nID=101\n\n[A]\nX=481\nY=272\nID=200\n\n[B]\nX=376\nY=272\nID=201\n\n[X]\nX=423\nY=214\nID=202\n\n[Y]\nX=490\nY=188\nID=203\n\n[R1]\nX=489" +
                "\nY=137\nID=204\n\n[R2]\nX=44\nY=0\nID=205\n\n[START]\nX=238\nY=29\nID=206"
        );
        createFileIfNotExists(dir, "HideGamepad.ini", 
                "HideGamepad=false"
        );
        createFileIfNotExists(dir, "Video.dac",
                "//SEPV: 25 PLAYER: VIDEO: VegetaSsj2.mp4 TIME: 12 PAUSE: 1 STOPBGM: 1\n//BGPV: bgm_16 PLAYER: VIDEO: BadApple.mp4 TIME: 219 PAUSE: 2 STOPBGM: 1" +
                "//SEPV: 26 PLAYER: 4 CPU: 0 BACKNO: -1 VIDEO: VegetaSsj2_cpu0.mp4 TIME: 12 PAUSE: 0 STOPBGM: 1\n//SEPV: 27 PLAYER: 4 CPU: 0 BACKNO: 2 VIDEO: VegetaSsj2_cpu0.mp4 TIME: 12 PAUSE: 3 STOPBGM: 0" +
                "//SEPV: 27 PLAYER: 5 CPU: 7 BACKNO: 2 VIDEO: VegetaSsj2_cpu0.mp4 TIME: 12 PAUSE: 3 STOPBGM: 0\n//SEPV: 28 PLAYER: -1 CPU: BACKNO: 2 VIDEO: VegetaSsj2.mp4 TIME: 12 PAUSE: 3 STOPBGM: 1"
        );
        createFileIfNotExists(dir, "Palette.dac",
                "usePalette=true\nloadPaletteOfAll=false\nBACK00: back00\nCHAR00: char00"
        );
        createFileIfNotExists(dir, "AltPalette.dac",
                "BACK00: Evening\nBACK00: Night\n\nCHAR00: test\nCHAR00: test2\n CHAR09 //Not having a definition allows transformations to load the palette of the previous character."
        );
        createFileIfNotExists(dir, "ChrBgEffectAno.dac",
                "13=357\nIcon:13=233\nRender:13=234"
        );
        createFileIfNotExists(dir, "Xml.dac",
                "CHAR13 ANO:61 XML:char13.xml DFXML: LIFE:"
        );
        useTitleSound();
        getOwnFolder("Back");
        getOwnFolder("frames");
        getOwnFolder("Music");
        try {
            if (!new File(mainDir, "loading.gif").exists()) {
                writeDataFile(activ, "loading.gif", getBytes(activ.getAssets().open("loading.gif")), false);
            }
            String[] str = {"music", "color", "stage"};
            for (int i = 0; i < str.length; i++) {
                String str2 = "select_" + str[i] + ".ogg";
                if (!new File(mainDir, str2).exists()) {
                    writeDataFile(activ, str2, getBytes(activ.getAssets().open("Audios/" + str2)), false);
                }
            }
            String str2 = "TapBattle.mp3";
            if (!new File(mainDir, str2).exists()) {
                writeDataFile(activ, str2, getBytes(activ.getAssets().open("Audios/" + str2)), false);
            }
            String effect = "effects/BackXX";
            str2 = "effects.xml";
            if (!new File(getOwnFolder(effect), str2).exists()) {
                writeDataFile(activ, effect + "/" + str2, getBytes(activ.getAssets().open("Extra/" + str2)), false);
            }
            for (int i = 0; i <= 5; i++) {
                str2 = "frame" + i + ".png";
                if (!new File(getOwnFolder(effect), str2).exists()) {
                    writeDataFile(activ, effect + "/" + str2, getBytes(activ.getAssets().open("Extra/" + str2)), false);
                }
            }
            str2 = "dialog.png";
            if (!new File(getOwnFolder("Config/Story"), str2).exists()) {
                writeDataFile(activ, "Config/Story/" + str2, getBytes(activ.getAssets().open("Extra/" + str2)), false);
            }
            str2 = "ball.png";
            if (!new File(dir, str2).exists()) {
                writeDataFile(activ, "Config/" + str2, getBytes(activ.getAssets().open("Extra/" + str2)), false);
            }
        } catch (IOException e) {
        }
    }
    
    public static void writeFromAssets(String str) {
        copyAsset(Utility.activ, str);
    }
    
    public static int getChrRdEffectAno(int i, int i2) {
        if (i < 0) return -2;
        else if (i > checkInt3.length) checkInt3 = Arrays.copyOf(checkInt3, i + 1);
        if (checkInt3[i] != -1) return checkInt3[i];
        checkInt3[i] = -2;
        File saveFile = getFile("Config/ChrBgEffectAno.dac");
        if (!saveFile.exists()) {
            return -2;
        }
        String str = i2 == 178 ? "Render:" : null;
        if (str == null) return -2;
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if ((line.startsWith(str + i) || line.startsWith(str + " " + i)) && line.contains("=")) {
                    checkInt3[i] = Integer.parseInt(line.split("=")[1]);
                    return checkInt3[i];
                } else continue;
            }
            return -2;
        } catch (IOException e) {
            e.printStackTrace();
            return -2;
        }
    }
    
    public static int getChrIcEffectAno(int i, int i2) {
        if (i < 0) return -2;
        else if (i > checkInt2.length) checkInt2 = Arrays.copyOf(checkInt2, i + 1);
        if (checkInt2[i] != -1) return checkInt2[i];
        checkInt2[i] = -2;
        File saveFile = getFile("Config/ChrBgEffectAno.dac");
        if (!saveFile.exists()) {
            return -2;
        }
        String str = i2 == 77 ? "Icon:" : null;
        if (str == null) return -2;
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if ((line.startsWith(str + i) || line.startsWith(str + " " + i)) && line.contains("=")) {
                    checkInt2[i] = Integer.parseInt(line.split("=")[1]);
                    return checkInt2[i];
                } else continue;
            }
            return -2;
        } catch (IOException e) {
            e.printStackTrace();
            return -2;
        }
    }
    
    public static int getChrBgEffectAno(int i) {
        if (i < 0) return -2;
        else if (i > checkInt.length) checkInt = Arrays.copyOf(checkInt, i + 1);
        if (checkInt[i] != -1) return checkInt[i];
        checkInt[i] = -2;
        File saveFile = getFile("Config/ChrBgEffectAno.dac");
        if (!saveFile.exists()) {
            return -2;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith(String.valueOf(i)) && line.contains("=")) {
                    checkInt[i] = Integer.parseInt(line.split("=")[1]);
                    return checkInt[i];
                } else continue;
            }
            return -2;
        } catch (IOException e) {
            e.printStackTrace();
            return -2;
        }
    }
    
    // ---- cache de arquivos de configuração pequenos (relidos só quando o lastModified muda) ----
    private static final java.util.HashMap<String, Object[]> LINE_CACHE = new java.util.HashMap<String, Object[]>();

    /** Linhas de um arquivo da pasta do jogo, ou null se ele não existir. Seguro para o loop do jogo. */
    public static synchronized java.util.List<String> cachedLines(String rel) {
        // chamado todo quadro por varios sistemas (SetAct de personagem, sombra...): so reconfere o arquivo a cada 1 s
        // (getFile/exists/lastModified alocam e fazem E/S; no PSP isso vazava memoria e custava ms por quadro)
        long nowMs = System.currentTimeMillis();
        Object[] hit0 = LINE_CACHE.get(rel);
        if (hit0 != null && hit0.length > 3 && nowMs >= ((Long) hit0[3]).longValue() && nowMs - ((Long) hit0[3]).longValue() < 1000L) {
            @SuppressWarnings("unchecked")
            java.util.List<String> fast = (java.util.List<String>) hit0[2];
            return fast;
        }
        File f = getFile(rel);
        if (!f.exists()) {
            LINE_CACHE.put(rel, new Object[]{Long.valueOf(-1L), Long.valueOf(-1L), null, Long.valueOf(nowMs)});
            return null;
        }
        long m = f.lastModified();
        long len = f.length();
        Object[] hit = LINE_CACHE.get(rel);
        if (hit != null && ((Long) hit[0]).longValue() == m && ((Long) hit[1]).longValue() == len && hit[2] != null) {
            hit[3] = Long.valueOf(nowMs);
            @SuppressWarnings("unchecked")
            java.util.List<String> cached = (java.util.List<String>) hit[2];
            return cached;
        }
        java.util.ArrayList<String> out = new java.util.ArrayList<String>();
        try (BufferedReader reader = new BufferedReader(new FileReader(f))) {
            String line;
            while ((line = reader.readLine()) != null) out.add(line);
        } catch (IOException e) {
            e.printStackTrace();
            return null;
        }
        LINE_CACHE.put(rel, new Object[]{Long.valueOf(m), Long.valueOf(len), out, Long.valueOf(nowMs)});
        return out;
    }
    
    private static final Pattern CHAR_RE =
        Pattern.compile("^CHAR(\\d+)\\b");

    /** Valor de KEY: numa linha do Xml.dac ("" se vazio, null se não existir). */
    private static String dacField(String line, String key) {
        java.util.regex.Matcher m = java.util.regex.Pattern
                .compile("(?<![A-Za-z])" + key + ":[ \\t]*((?!\\w+:)\\S*)")
                .matcher(line);
        return m.find() ? m.group(1) : null;
    }
    
    // ---- indice do Xml.dac: (CHAR, ANO) -> {XML, DFXML, LIFE}. Antes cada SetAct de personagem varria o arquivo inteiro com regex
    // (1,4 ms no PC, ~30 ms no PSP, por chamada, varias vezes por quadro). Agora o indice e montado 1x por versao do arquivo. ----
    private static int[] dacChr = new int[0];
    private static int[] dacAno = new int[0];
    private static String[][] dacVal = new String[0][];
    private static Object dacSrc = null;
    private static long dacChecked = -100000L;

    private static void dacIndexRebuild(java.util.List<String> lines) {
        int n = lines.size();
        int[] chrs = new int[n];
        int[] anos = new int[n];
        String[][] vals = new String[n][];
        int cnt = 0;
        for (int li = 0; li < n; li++) {
            String line = lines.get(li);
            java.util.regex.Matcher m = CHAR_RE.matcher(line.trim());
            if (!m.find()) continue;
            int c = Integer.parseInt(m.group(1));
            int a;
            try { a = Integer.parseInt(dacField(line, "ANO")); } catch (RuntimeException e) { continue; }
            boolean dup = false;
            for (int k = 0; k < cnt; k++) if (chrs[k] == c && anos[k] == a) { dup = true; break; }   // vale a primeira linha, como antes
            if (dup) continue;
            chrs[cnt] = c; anos[cnt] = a;
            vals[cnt] = new String[] { dacField(line, "XML"), dacField(line, "DFXML"), dacField(line, "LIFE") };
            cnt++;
        }
        dacChr = chrs; dacAno = anos; dacVal = vals; dacLen = cnt;
    }
    private static int dacLen = 0;

    /** {XML, DFXML, LIFE} da linha do personagem + ANO; null se nao houver. O arquivo so e reconferido a cada 1 s. */
    private static String[] dacEntry(int chr, int ano) {
        long now = System.currentTimeMillis();
        if (now - dacChecked > 1000L || now < dacChecked) {
            dacChecked = now;
            java.util.List<String> lines = cachedLines("Config/Xml.dac");
            if (lines == null) { dacSrc = null; dacLen = 0; }
            else if (lines != dacSrc) { dacSrc = lines; dacIndexRebuild(lines); }
        }
        for (int k = 0; k < dacLen; k++) if (dacChr[k] == chr && dacAno[k] == ano) return dacVal[k];
        return null;
    }

    public static String getAnim(int chr, int ano) {
        String[] e = dacEntry(chr, ano);
        String v = e == null ? null : e[0];
        return (v == null || v.isEmpty()) ? null : v;
    }
    public static String getFinalAnim(int chr, int ano) {   // DFXML
        String[] e = dacEntry(chr, ano);
        return e == null ? null : e[1];
    }
    public static String getFinalLifeAnim(int chr, int ano) { // LIFE
        String[] e = dacEntry(chr, ano);
        return e == null ? null : e[2];
    }

    // indice do BackShadow.dac ("N=false"): montado 1x por versao do arquivo (isAirBack roda todo quadro, por lutador, no estado da sombra)
    private static Object airSrc = null;
    private static int[] airIds = new int[0];
    private static int airCnt = 0;
    public static boolean isAirBack(int i) {
        if (i < 0) return false;
        java.util.List<String> lines = cachedLines("Config/BackShadow.dac");
        if (lines == null) return false;
        if (lines != airSrc) {
            airSrc = lines;
            int n = lines.size();
            int[] ids = new int[n];
            int c = 0;
            for (int li = 0; li < n; li++) {
                String line = lines.get(li);
                if (line.endsWith("=false")) {
                    try { ids[c] = Integer.parseInt(line.substring(0, line.length() - 6)); c++; } catch (RuntimeException e) { }
                }
            }
            airIds = ids;
            airCnt = c;
        }
        for (int k = 0; k < airCnt; k++) if (airIds[k] == i) return true;
        return false;
    }

    public static boolean useShadow() {
        if (firstRead[14]) return check[14];
        firstRead[14] = true;
        File saveFile = getFile("Config/NewShadow.dac");
        if (!saveFile.exists()) {
            return check[14] = false;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("useShadow=true")) {
                    check[14] = true;
                    return check[14];
                }
                else continue;
            }
            return check[14] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[14] = false;
        }
    }
    
    public static boolean loadPalette() {
        if (firstRead[4]) return check[4];
        firstRead[4] = true;
        File saveFile = getFile("Config/Palette.dac");
        if (!saveFile.exists()) {
            return check[4] = false;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("usePalette=true")) {
                    check[4] = true;
                    return check[4];
                }
                else continue;
            }
            return check[4] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[4] = false;
        }
    }
    
    public static boolean checkAltPalette(String str) {
        File saveFile = getFile("Config/AltPalette.dac");
        if (!saveFile.exists()) {
            return false;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith(str)) return true;
                else continue;
            }
            return false;
        } catch (IOException e) {
            e.printStackTrace();
            return false;
        }
    }
    
    public static String loadPalette(String str2, int i, int i2) {
        File saveFile = getFile("Config/Palette.dac");
        if (!saveFile.exists()) {
            return null;
        }
        if (str2 == null) str2 = "";
        else if (!str2.isEmpty()) str2 = str2 + "/";
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            String[] str = new String[31];
            for (int i3 = 0; i3 < str.length; i3++) str[i3] = "";
            String b = "BACK";
            String c = "CHAR";
            if (i == 2) i2 -= 1;
            str[0] = b;
            str[1] = b;
            str[2] = b;
            str[3] = c;
            str[4] = c;
            str[6] = c;
            str[7] = c;
            if (i == 1) i2 -= 1;
            String n = InttoString(2, i2);
            if (!checkAltPalette(str[i] + n)) return null;
            while ((line = reader.readLine()) != null) {
                if (!str[i].isEmpty() && !str2.isEmpty()) {
                    if (line.startsWith(str[i] + n)) return str2 + line.split(str[i] + n + ":")[1].trim().replaceAll("\\s+", "");
                    else continue;
                }
                if (line.equals("loadPaletteOfAll=true")) return "";
            }
            return null;
        } catch (IOException e) {
            e.printStackTrace();
            return null;
        }
    }
    
    public static void loadGamepadConfig() {
        try {
            BufferedReader br = new BufferedReader(
                    new FileReader(getFile("Config/gamepad.cfg"))
            );
    
            String line;
            String section = "";
    
            while ((line = br.readLine()) != null) {
                line = line.trim();
                if (line.isEmpty() || line.startsWith("#")) continue;
    
                if (line.startsWith("[") && line.endsWith("]")) {
                    section = line.substring(1, line.length() - 1);
                    continue;
                }
    
                String[] p = line.split("=");
                if (p.length != 2) continue;
    
                String key = p[0].trim();
                String val = p[1].trim();
    
                // LEFT STICK
                if (section.equals("LEFT_STICK")) {
                    if (leftStick == null) leftStick = new StickCfg();
    
                    if (key.equals("CENTER_X")) leftStick.cx = (int) (Integer.parseInt(val) / 2.1 * getAspectRatio());
                    else if (key.equals("CENTER_Y")) leftStick.cy = Integer.parseInt(val);
                    else if (key.equals("RADIUS")) leftStick.radius = Integer.parseInt(val);
                    else if (key.equals("DEADZONE")) leftStick.deadzone = Float.parseFloat(val);
                    else if (key.equals("ID")) leftStick.id = Integer.parseInt(val);
                    continue;
                }
    
                // DPAD (offset relativo ao stick)
                if (section.equals("DPAD")) {
                    if (dpad == null) dpad = new DpadCfg();
                    if (key.equals("ID")) {
                        dpad.id = Integer.parseInt(val);
                        continue;
                    }
                    
                    String[] xy = val.split(",");
                    int dx = (int) (Integer.parseInt(xy[0]) / 2.1 * getAspectRatio());
                    int dy = Integer.parseInt(xy[1]);
    
                    if (key.equals("UP"))    { dpad.upX = dx;    dpad.upY = dy; }
                    else if (key.equals("DOWN"))  { dpad.downX = dx;  dpad.downY = dy; }
                    else if (key.equals("LEFT"))  { dpad.leftX = dx;  dpad.leftY = dy; }
                    else if (key.equals("RIGHT")) { dpad.rightX = dx; dpad.rightY = dy; }
                    else if (key.equals("LEFTDOWN"))  { dpad.ldownX = dx;  dpad.downY = dy; }
                    else if (key.equals("LEFTUP"))  { dpad.lupX = dx;  dpad.lupY = dy; }
                    else if (key.equals("RIGHTDOWN")) { dpad.rdownX = dx; dpad.rdownY = dy; }
                    else if (key.equals("RIGHTUP")) { dpad.rupX = dx; dpad.rupY = dy; }
                    continue;
                }
    
                // BOTÕES
                ButtonCfg btn = buttons.get(section);
                if (btn == null) {
                    btn = new ButtonCfg();
                    btn.name = section;
                    buttons.put(section, btn);
                }
    
                if (key.equals("X")) btn.x = (int) (Integer.parseInt(val) / 2.1 * getAspectRatio());
                else if (key.equals("Y")) btn.y = Integer.parseInt(val);
                else if (key.equals("ID")) btn.id = Integer.parseInt(val);
            }
    
            br.close();
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
   public static int getAspectRatio() {
        GlobalWork gw = GetGlobalWork();
        return gw.iScreenBaseHeight == 0 ? 1 : gw.iScreenBaseWidth / gw.iScreenBaseHeight; // antes da 1a tela a altura e 0
   }

    /**
     * Chamado todo frame logo depois do Controller.SetKey.
     * - Nos menus (useM): move o ponteiro (bolinha) e o botão A vira clique. Nada de toque fantasma enquanto
     *   só se move, então mouse/toque real continuam funcionando com o controle ligado.
     * - Na luta o controle NÃO gera mais toques em coordenadas: os botões são aplicados direto nos botões do
     *   jogo por TCBManajer.applyGamepadButtons().
     */
    public static void injectGamepad(KeyData kd, GamepadInput gp) {
        trackPanelButtons(gp);
        if (useM || TCBManajer.bPause || TCBManajer.iMarkVisible == 1) { // iMarkVisible 1 = botões do gamepad fora da tela
            if (whiteBall != null) whiteBall.step(GetGlobalWork(), gp, kd);
        } else if (whiteBall != null) {
            whiteBall.release(kd);
        }
    }

    /**
     * Luta sem os botoes do gamepad na tela (choque de poderes, cenas): em aparelhos sem toque o cursor precisa aparecer.
     * No Android ha toque, entao nunca; o port C troca esta funcao (Tools/overrides/Utility.c).
     */
    public static boolean battleCursor() {
        return false;
    }

    private static int panelHeld, panelPend, panelAge;

    /** Guarda por alguns quadros cada botão recém-apertado: 1 = A, 2 = B, 4 = X, 8 = Y. */
    private static void trackPanelButtons(GamepadInput gp) {
        int now = 0;
        if (gp.held(android.view.KeyEvent.KEYCODE_BUTTON_A)) now |= 1;
        if (gp.held(android.view.KeyEvent.KEYCODE_BUTTON_B)) now |= 2;
        if (gp.held(android.view.KeyEvent.KEYCODE_BUTTON_X)) now |= 4;
        if (gp.held(android.view.KeyEvent.KEYCODE_BUTTON_Y)) now |= 8;
        int edge = now & ~panelHeld;
        panelHeld = now;
        if (edge != 0) {
            panelPend |= edge;
            panelAge = 6;
        } else if (panelAge > 0) {
            --panelAge;
            if (panelAge == 0) panelPend = 0;
        }
    }

    /**
     * Colisão dos personagens: painel verde (kind 0) = botão de ataque (A/X), vermelho (kind 1) = botão de ki (B/Y).
     * Sem painel do outro tipo na tela, qualquer um dos quatro vale. Cada apertada acerta um painel só.
     */
    public static boolean panelHit(int kind) {
        if (panelPend == 0) return false;
        int m = panelPend & (kind == 0 ? 5 : 10);
        if (m == 0) {
            for (TCB t = TCBManajer.tcbHead.next; t != null; t = t.next) {
                if (t.md == 625 && t._work[7] != kind) return false;
            }
            m = panelPend;
        }
        panelPend &= ~(m & -m);
        return true;
    }

    /** Disputa de poder e painéis em sequência: cada apertada de A, B, X ou Y vale um toque. */
    public static boolean panelTap() {
        if (panelPend == 0) return false;
        panelPend &= panelPend - 1;
        return true;
    }

    /** Um mouse/toque real foi usado: esconde o ponteiro do controle até ele ser movido de novo. */
    public static void onRealPointerUsed() {
        if (whiteBall != null) whiteBall.use = false;
    }

    public static void createGPoint() {
        if (whiteBall == null) {
            whiteBall = new WhiteBallController();
            whiteBall.createTexture();
        }
    }
        
    static int mapSectionToAndroidKey(String name) {
        switch (name) {
            case "A":       return KeyEvent.KEYCODE_BUTTON_A;
            case "B":       return KeyEvent.KEYCODE_BUTTON_B;
            case "X":       return KeyEvent.KEYCODE_BUTTON_X;
            case "Y":       return KeyEvent.KEYCODE_BUTTON_Y;
            case "R1":      return KeyEvent.KEYCODE_BUTTON_R1;
            case "L1":      return KeyEvent.KEYCODE_BUTTON_L1;
            case "R2":      return KeyEvent.KEYCODE_BUTTON_R2;
            case "L2":      return KeyEvent.KEYCODE_BUTTON_L2;
            case "START":  return KeyEvent.KEYCODE_BUTTON_START;
            case "SELECT": return KeyEvent.KEYCODE_BUTTON_SELECT;
        }
        return -1;
    }
    
    public static int[] setZoomIn() {
        if (ZoomIn != null) return ZoomIn;
        File saveFile = getFile("Config/CameraZoom.dac");
        if (!saveFile.exists()) {
            ZoomIn = new int[]{0, 0, 0, 100, 100, 100};
            return ZoomIn;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            int i2 = 0;
            boolean z = false;
            while ((line = reader.readLine()) != null) {
                if (i2 == 0 && !line.equals("useCustomZoom=true")) break;
                else if (i2 != 1) i2++;
                if (line.startsWith("ZoomIn")) {
                    z = true;
                    continue;
                } else if (!z) continue;
                String[] stringArray = line.split("\\|");
                int[] intArray = new int[stringArray.length];
                for (int i3 = 0; i3 < stringArray.length; i3++) {
                    intArray[i3] = Integer.parseInt(stringArray[i3].trim().replaceAll("\\s+", ""));
                }
                ZoomIn = intArray;
                return ZoomIn;
            }
            ZoomIn = new int[]{0, 0, 0, 100, 100, 100};
            return ZoomIn;
        } catch (IOException e) {
            e.printStackTrace();
            ZoomIn = new int[]{0, 0, 0, 100, 100, 100};
            return ZoomIn;
        }
    }
    
    public static int[] setZoomOut() {
        if (ZoomOut != null) return ZoomOut;
        File saveFile = getFile("Config/CameraZoom.dac");
        if (!saveFile.exists()) {
            ZoomOut = new int[]{0, 0, 0, 90, 90, 90};
            return ZoomOut;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            int i2 = 0;
            boolean z = false;
            while ((line = reader.readLine()) != null) {
                if (i2 == 0 && !line.equals("useCustomZoom=true")) break;
                else if (i2 != 1) i2++;
                if (line.startsWith("ZoomOut")) {
                    z = true;
                    continue;
                } else if (!z) continue;
                String[] stringArray = line.split("\\|");
                int[] intArray = new int[stringArray.length];
                for (int i3 = 0; i3 < stringArray.length; i3++) {
                    intArray[i3] = Integer.parseInt(stringArray[i3].trim().replaceAll("\\s+", ""));
                }
                ZoomOut = intArray;
                return ZoomOut;
            }
            ZoomOut = new int[]{0, 0, 0, 90, 90, 90};
            return ZoomIn;
        } catch (IOException e) {
            e.printStackTrace();
            ZoomOut = new int[]{0, 0, 0, 90, 90, 90};
            return ZoomOut;
        }
    }
    
    public static int[] getGdtBGM(int i) {
        File saveFile = getFile("Config/BattleBgm.dac");
        if (!saveFile.exists()) {
            return new int[]{3, 1};
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            int i2 = -1;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("Final") || line.startsWith("useBattleBGM") ||  i < 0) continue;
                i2++;
                if (i != i2) continue;
                String[] stringArray = line.split("=");
                int[] intArray = new int[stringArray.length];
                for (int i3 = 0; i3 < stringArray.length; i3++) {
                    intArray[i3] = Integer.parseInt(stringArray[i3].trim().replaceAll("\\s+", ""));
                }
                return intArray;
            }
            return new int[]{3, 1};
        } catch (IOException e) {
            e.printStackTrace();
            return new int[]{3, 1};
        }
    }
    
    public static boolean HideGamepad() {
        if (firstRead[13]) return check[13];
        firstRead[13] = true;
        File saveFile = getFile("Config/HideGamepad.ini");
        if (!saveFile.exists()) {
            return check[13] = false;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                check[13] = line.equals("HideGamepad=true");
                return check[13];
            }
            return check[13] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[13] = false;
        }
    }
    
    public static int[] getFinalGdtBGM() {
        File saveFile = getFile("Config/BattleBgm.dac");
        if (!saveFile.exists()) {
            return new int[]{3, 1};
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("Final:")) {
                    String[] stringArray = line.substring("Final:".length()).split("=");
                    int[] intArray = new int[stringArray.length];
                    for (int i = 0; i < stringArray.length; i++) {
                        intArray[i] = Integer.parseInt(stringArray[i].trim().replaceAll("\\s+", ""));
                    }
                    return intArray;
                }
            }
            return new int[]{3, 1};
        } catch (IOException e) {
            e.printStackTrace();
            return new int[]{3, 1};
        }
    }
    
    public static int getGdtBGMSize() {
        File saveFile = getFile("Config/BattleBgm.dac");
        if (!saveFile.exists()) {
            return 7;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            int i = 0;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("useBattleBGM")) continue;
                i++;
            }
            return i;
        } catch (IOException e) {
            e.printStackTrace();
            return 7;
        }
    }
    
    public static boolean useCutout() {
        File saveFile = getFile("Config/Cutout.dac");
        if (!saveFile.exists()) {
            createFileIfNotExists(saveFile, "",
            "useCutout=true"
            );
            return true;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                return line.equals("useCutout=true");
            }
            return true;
        } catch (IOException e) {
            e.printStackTrace();
            return true;
        }
    }
    
    public static boolean useNewGdtBGM() {
        if (firstRead[11]) return check[11];
        firstRead[11] = true;
        File saveFile = getFile("Config/BattleBgm.dac");
        if (!saveFile.exists()) {
            return check[11] = false;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                check[11] = line.equals("useBattleBGM=true");
                return check[11];
            }
            return check[11] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[11] = false;
        }
    }

    public static boolean useStory() {
        if (firstRead[9]) return check[9];
        firstRead[9] = true;
        File saveFile = getFile("Config/StoryMode.ini");
        if (!saveFile.exists()) {
            return check[9] = false;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                check[9] = line.equals("UseStory=true");
                return check[9];
            }
            return check[9] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[9] = false;
        }
    }
    
    public static int storyTextPadding(int i) {
        int[] defaultPadding = {40, 60, 40, 60};
        File saveFile = getFile("Config/StoryMode.ini");
    
        if (!saveFile.exists()) {
            return defaultPadding[i];
        }
    
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (!line.startsWith("textpadding=")) continue;
    
                String[] values = line.substring("textpadding=".length()).split(",");
                if (i >= 0 && i < values.length && isNumber(values[i].trim().replaceAll("\\s+", ""))) {
                    return Integer.parseInt(values[i].trim().replaceAll("\\s+", ""));
                } else {
                    return defaultPadding[i];
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    
        return defaultPadding[i];
    }
    
    public static boolean backScroll() {
        if (firstRead[10]) return check[10];
        firstRead[10] = true;
        File saveFile = getFile("Config/BackScroll.sav");
        if (!saveFile.exists()) {
            return check[10] = true;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                check[10] = line.equals("BackScroll=true");
                return check[10];
            }
            return check[10] = true;
        } catch (IOException e) {
            e.printStackTrace();
            return check[10] = true;
        }
    }
    
    public static void Base64toFile(File file, String str) {
        if (file.exists()) return;
        byte[] dados = Base64.decode(str, Base64.DEFAULT);
        try (FileOutputStream fos = new FileOutputStream(file)) {
            fos.write(dados);
        } catch (Exception e) {
        }
    }

    public static void createFileIfNotExists(File folder, String fileName, String content) {
        File file = new File(folder, fileName);
        if (!file.exists()) {
            try (FileOutputStream fos = new FileOutputStream(file)) {
                fos.write(content.getBytes());
                fos.flush();
            } catch (IOException e) {
                e.printStackTrace();
            }
        }
    }
    
    public static File getFolder(String str) {
        File folder = AndroidData.getFile(activ, str);
        if (!folder.exists()) folder.mkdirs();
        return folder;
    }
    
    public static File getFile(String str) {
        File file = AndroidData.getFile(activ, str);
        return file;
    }

    /** getFolder sem os mods Multiple/Loja: a pasta é do mod principal (ou do jogo base) e é ela que recebe os arquivos padrão. */
    public static File getOwnFolder(String str) {
        File folder = AndroidData.getOwnFile(activ, str);
        if (!folder.exists()) folder.mkdirs();
        return folder;
    }
    
    public static boolean check(String str) {
        if (str == null) return false;
        if (cards == -1) cards = checkCountFiles("card", 11);
        if (backs == -1) backs = checkMaxIndex("back", 10);
        String numPart = str.replaceAll("[^0-9]", "");
        if (!numPart.isEmpty()) {
            int i;
            try {
                i = Integer.parseInt(numPart);
            } catch (NumberFormatException e) {
                return false;
            }
            if (str.startsWith("char")) return touhouflowerstap.totalchars >= i + 1;
            else if (str.startsWith("card")) return cards >= i + 1;
            else if (str.startsWith("back")) return backs >= i + 1;
        }
        return true;
    }
        
    public static boolean checkVersion(String str) {
        try {
            PackageInfo info = activ.getPackageManager().getPackageInfo(activ.getPackageName(), 0);
            String versionName = info.versionName;
            return str.equals(versionName);
        } catch (Exception e) {
            return false;
        }
    }
    
    public static boolean checkCountPac(int i, int i2) {
        return i == i2;
    }
    
    public static boolean compareBinary(byte[] data1, byte[] data2) {
        if (data1 == null || data2 == null) return false;
        if (data1.length != data2.length) return false;
        for (int i = 0; i < data1.length; i++) {
            if (data1[i] != data2[i]) return false;
        }
        return true;
        /*Exemplo
        boolean igual = Utility.compareBinary(gameData1.data[GameData.TYPE_BIN], gameData2.data[GameData.TYPE_BIN]);
        boolean igualDAC = Utility.compareBinary(gameData1.data[GameData.TYPE_DAC], gameData2.data[GameData.TYPE_DAC]);
        boolean igualCNV = Utility.compareBinary(gameData1.data[GameData.TYPE_CNV], gameData2.data[GameData.TYPE_CNV]);
        if (!igual || !igualDAC || !igualCNV) {
            killBluetooth(); 
        }*/
    }

    public static boolean compareBinaryMD5(byte[] data1, byte[] data2) {
        try {
            MessageDigest md = MessageDigest.getInstance("MD5");
            byte[] hash1 = md.digest(data1);
            byte[] hash2 = md.digest(data2);
            if (hash1.length != hash2.length) return false;
            for (int i = 0; i < hash1.length; i++) {
                if (hash1[i] != hash2[i]) return false;
            }
            return true;
        } catch (Exception e) {
            return false;
        }
    }

    public static boolean fileExists(String str) {
        return AndroidData.getFile(activ, str).exists();
    }
    
    public static FileInputStream getFileIn(String str) {
        try {
            return new FileInputStream(AndroidData.getFile(activ, str));
        } catch (Exception e) {
            return null;
        }
    }
    
    public static FileInputStream getFileIn(File file) {
        try {
            return new FileInputStream(file);
        } catch (Exception e) {
            return null;
        }
    }
    
    /**
     * Arquivos da pasta de dados. Com um mod ativo junta os da pasta do mod com os do jogo base (o que o mod nao tem vem do base,
     * como em AndroidData.getFile), sem repetir nomes. Sem mod e o mesmo que listFiles().
     */
    /** Zera as contagens em cache de backNN/cardNNN (depois de a loja liberar um cenário novo). */
    static void resetFileCounts() {
        cards = -1;
        backs = -1;
    }

    /** listDataFiles + a raiz dos pacotes extras ativos (Multiple e Loja), sem repetir nomes. */
    public static File[] listDataFiles(Context context) {
        File[] core = listDataFilesCore(context);
        java.util.ArrayList<File> extras = ModLoader.multipleDirs;
        if (extras == null || extras.isEmpty()) return core;
        java.util.ArrayList<File> all = new java.util.ArrayList<File>();
        java.util.HashSet<String> names = new java.util.HashSet<String>();
        if (core != null) for (int i = 0; i < core.length; i++) { all.add(core[i]); names.add(core[i].getName()); }
        for (int i = 0; i < extras.size(); i++) {
            File[] fs = extras.get(i).listFiles();
            if (fs == null) continue;
            for (int j = 0; j < fs.length; j++) if (names.add(fs[j].getName())) all.add(fs[j]);
        }
        return all.toArray(new File[all.size()]);
    }

    private static File[] listDataFilesCore(Context context) {
        File dir = AndroidData.getFile(context, "");
        File[] own = dir == null ? null : dir.listFiles();
        if (ModLoader.dir == null) return own;
        File[] base = AndroidData.getBaseFile(context, "").listFiles();
        if (base == null) return own;
        if (own == null) return base;
        java.util.ArrayList<File> all = new java.util.ArrayList<File>();
        for (int i = 0; i < own.length; i++) all.add(own[i]);
        for (int i = 0; i < base.length; i++) {
            boolean dup = false;
            for (int j = 0; j < own.length; j++) {
                if (own[j].getName().equals(base[i].getName())) {
                    dup = true;
                    break;
                }
            }
            if (!dup) all.add(base[i]);
        }
        File[] out = new File[all.size()];
        for (int i = 0; i < out.length; i++) out[i] = all.get(i);
        return out;
    }

    /**
     * Maior numero de strNN.pac + 1 (0 se nao houver). Como checkCountFiles, mas aguenta buracos:
     * um cenario da loja (back12) comprado sem o back11 continua valido.
     */
    public static int checkMaxIndex(String str, int len) {
        int max = -1;
        File[] files = listDataFiles(activ);
        if (files != null) {
            for (File file : files) {
                String n = file.getName();
                if (!n.startsWith(str) || n.length() != len) continue;
                try {
                    max = Math.max(max, Integer.parseInt(n.substring(str.length(), str.length() + 2)));
                } catch (Exception ignored) {
                }
            }
        }
        return max + 1;
    }

    public static int checkCountFiles(String str, int i) {
        int count = 0;
        File dir = AndroidData.getFile(activ, "");
        if (dir != null && dir.isDirectory()) {
            File[] files = listDataFiles(activ);
            if (files != null) {
                for (File file : files) {
                    if (file.getName().startsWith(str) && file.getName().length() == i) {
                        count++;
                    }
                }
            }
        }
        return count;
    }
    
    public static int firstSE(int i) {
        File dir = AndroidData.getFile(activ, "");
        if (dir != null && dir.isDirectory()) {
            File[] files = listDataFiles(activ);
            if (files != null) {
                for (File file : files) {
                    if (file.getName().startsWith("se_") && file.getName().split("se_")[1].split("\\.")[0].length() == i) {
                        try {
                            return Integer.parseInt(file.getName().split("se_")[1].split("\\.")[0]);
                        } catch (Exception e) {
                            return -1;
                        }
                    }
                }
            }
        }
        return -1;
    }
    
    public static int countSE(int i) {
        int count = 0;
        File dir = AndroidData.getFile(activ, "");
        if (dir != null && dir.isDirectory()) {
            File[] files = listDataFiles(activ);
            if (files != null) {
                for (File file : files) {
                    if (file.getName().startsWith("se_") && file.getName().split("se_")[1].split("\\.")[0].length() > 3) {
                        count++;
                    }
                }
            }
        }
        return count;
    }
    
    public static int InitSENumber() {
        int min = Integer.MAX_VALUE;
        File dir = AndroidData.getFile(activ, "");
        if (dir != null && dir.isDirectory()) {
            File[] files = listDataFiles(activ);
            if (files != null) {
                for (File file : files) {
                    String name = file.getName();
                    if (name.startsWith("se_")) {
                        try {
                            String numberPart = name.split("se_")[1].split("\\.")[0].trim();
                            int value = Integer.parseInt(numberPart);
    
                            if (value < min) {
                                min = value;
                            }
                        } catch (NumberFormatException ignored) {
                        }
                    }
                }
            }
        }
        return (min == Integer.MAX_VALUE) ? 0 : min;
    }

    public static int loadCharUnlockedState(int i) {
        File saveFile = getFile("Config/CharUnlocked.sav");
        if (!saveFile.exists()) {
            return 0;
        }
        
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                String[] parts = line.split(":");
                if (parts.length < 2) continue;
                int charID = Integer.parseInt(parts[parts.length -2].trim());
                int unlocked = Integer.parseInt(parts[parts.length -1].trim());
                if (charID == i && unlocked == 1) {
                    return 1;
                }
            }
            return 0;
        } catch (IOException e) {
            e.printStackTrace();
            return 0;
        }
    }
    public static boolean loadCharUnlockedState(String i) {
        File saveFile = getFile("Config/CharUnlocked.sav");
        if (!saveFile.exists()) {
            return false;
        }
        
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals(i)) {
                    return true;
                } else if (line.contains(i) && !line.contains("//")) {
                    return true;
                }
            }
            return false;
        } catch (IOException e) {
            e.printStackTrace();
            return false;
        }
    }

    public static void saveCharUnlockedState(int i, int i2, String str, boolean z) {
        File saveFile = getFile("Config/CharUnlocked.sav");
        if (saveFile.exists() && (z || loadCharUnlockedState("ALL"))) return;
        try (BufferedWriter writer = new BufferedWriter(new FileWriter(saveFile, true))) {
            if (loadCharUnlockedState("//ALL")) writer.newLine();
            if (i2 == 0) {
                writer.write(str + i);
            } else if (i2 == 1) {
                writer.write(str + i + ":1");
            }
            writer.newLine();
            if (i2 == 0) {
                reorderZChars();
                reorderZChars();
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
    
    public static void reorderZChars() {
        File file = getFile("Config/CharUnlocked.sav");
    
        if (!file.exists()) return;
    
        List<String> linhasFixas = new ArrayList<>();
        List<Integer> zchars = new ArrayList<>();
    
        // Ler arquivo
        try (BufferedReader reader = new BufferedReader(new FileReader(file))) {
            String line;
            while ((line = reader.readLine()) != null) {
                line = line.trim();
    
                if (line.startsWith("ZCHAR:")) {
                    try {
                        int valor = Integer.parseInt(line.substring(6));
                        zchars.add(valor);
                    } catch (NumberFormatException ignored) {}
                } else {
                    linhasFixas.add(line);
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
            return;
        }
    
        // Ordenar apenas os ZCHAR
        Collections.sort(zchars);
    
        // Reescrever arquivo
        try (BufferedWriter writer = new BufferedWriter(new FileWriter(file))) {
    
            // Escreve tudo que não é ZCHAR
            for (String l : linhasFixas) {
                if (!l.isEmpty()) {
                    writer.write(l);
                    writer.newLine();
                }
            }
    
            // Escreve ZCHAR ordenado
            for (int z : zchars) {
                writer.write("ZCHAR:" + z);
                writer.newLine();
            }
    
        } catch (IOException e) {
            e.printStackTrace();
        }
    }

    public static int loadCardUnlockedState(int i) {
        File saveFile = getFile("Config/CardUnlocked.sav");
        if (!saveFile.exists()) {
            return 0;
        }
        
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                String str = line.split(":")[2];
                boolean z = str != null && !str.isEmpty() && isNumber(str);
                int i2 = z ? Integer.parseInt(str) : 0;
                if (line.startsWith("ZCARD:") && line.contains(i + ":") && i2 > 0 && i2 <= 11) {
                    return i2;
                }
            }
            return 0;
        } catch (IOException e) {
            e.printStackTrace();
            return 0;
        }
    }
    
    public static void saveCardUnlockedState(int i, int i2, String str) {
        File saveFile = getFile("Config/CardUnlocked.sav");
        String prefix = str + i + ":";
        List<String> z = replaceLine(saveFile, prefix, prefix + i2);

        try (BufferedWriter writer = new BufferedWriter(new FileWriter(saveFile, false))) {
            for (String line : z) {
                writer.write(line);
                writer.newLine();
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
    
    public static List<String> replaceLine(File file, String prefix, String str) {
        List<String> lines = new ArrayList<>();
        boolean found = false;
        if (file.exists()) {
            try (BufferedReader reader = new BufferedReader(new FileReader(file))) {
                String line;
                while ((line = reader.readLine()) != null) {
                    if (line.startsWith(prefix)) {
                        lines.add(str);
                        found = true;
                    } else {
                        lines.add(line);
                    }
                }
            } catch (IOException e) {
                e.printStackTrace();
            }
        }
        if (!found) {
            lines.add(str);
        }
        return lines;
    }
    
    public static boolean isNumber(String str) {
        return str != null && str.matches("\\d+");
    }
    
    public static void saveOnlineChar(int id, String str, String str2) {
        try {
            writeLineById(getFile("Store/CharDescription.txt"), id, str);
            writeLineById(getFile("Store/CharValues.txt"), id, str2.trim());
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
    
    private static void writeLineById(File file, int id, String value) throws IOException {
        List<String> lines = new ArrayList<>();
    
        if (file.exists()) {
            try (BufferedReader br = new BufferedReader(new FileReader(file))) {
                String line;
                while ((line = br.readLine()) != null) {
                    lines.add(line);
                }
            }
        }
    
        while (lines.size() <= id) {
            lines.add("");
        }
    
        lines.set(id, value);
    
        try (BufferedWriter bw = new BufferedWriter(new FileWriter(file, false))) {
            for (int i = 0; i < lines.size(); i++) {
                bw.write(lines.get(i));
                if (i < lines.size() - 1) {
                    bw.newLine();
                }
            }
        }
    }
    
    public static boolean Dump() {
        File saveFile = getFile("Config/Dump.sav");
        if (!saveFile.exists()) {
            try (BufferedWriter writer = new BufferedWriter(new FileWriter(saveFile, true))) {
                writer.write("Dump=false\nCompileTxt=true");
            } catch (IOException e) {
                e.printStackTrace();
            }
            com.zue.gd.util.PacBuilder.compileTxt = true;
            return false;
        }
        boolean dump = false, compile = true;
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                line = line.trim();
                if (line.equals("Dump=true")) dump = true;
                else if (line.equals("CompileTxt=false")) compile = false;
            }
        } catch (IOException e) {
            e.printStackTrace();
            return false;
        }
        com.zue.gd.util.PacBuilder.compileTxt = compile;
        return dump;
    }

    public static boolean OldLoading() {
        File saveFile = getFile("Config/Loading.sav");
        if (!saveFile.exists()) {
            try (BufferedWriter writer = new BufferedWriter(new FileWriter(saveFile, true))) {
                writer.write("OldLoading=false\nAnimatedLoading=true|loading.gif");
            } catch (IOException e) {
                e.printStackTrace();
            }
            return false;
        } else {
            try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
                String line;
                while ((line = reader.readLine()) != null) {
                    if (line.equals("OldLoading=true")) {
                        return true;
                    }
                }
                return false;
            } catch (IOException e) {
                e.printStackTrace();
                return false;
            }
        }
    }
    
    /**
     * Le o arquivo do loading animado. Procura primeiro na pasta do jogo (AndroidData),
     * onde o loading.gif e copiado e onde ficam GIFs customizados do Loading.sav;
     * so depois usa o caminho padrao (readDataRaw). Retorna null se nao achar.
     */
    public static byte[] readLoadingFile(Context context, String name) {
        try {
            File f = new File(AndroidData.getFile(context, ""), name);
            if (f.exists() && f.isFile()) {
                try (FileInputStream in = new FileInputStream(f)) {
                    return getBytes(in);
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        try {
            return readDataRaw(context, name);
        } catch (Exception e) {
            return null;
        }
    }

    public static String AnimatedLoading() {
        File saveFile = getFile("Config/Loading.sav");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("AnimatedLoading=true|")) {
                    return line.substring("AnimatedLoading=true|".length()).trim();
                }
            }
            return "";
        } catch (IOException e) {
            e.printStackTrace();
            return "";
        }
    }
    
    public static boolean useZeni() {
        if (firstRead[8]) return check[8];
        firstRead[8] = true;
        File saveFile = getFile("Config/Zeni.sav");
        if (!saveFile.exists()) {
            saveZeni(0);
            return check[8] = true;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                check[8] = line.equals("UseZeni=true");
                return check[8];
            }
            return check[8] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[8] = false;
        }
    }
    
    public static void loadZeni() {
        File saveFile = getFile("Config/Zeni.sav");
        if (!saveFile.exists()) {
            saveZeni(0);
            return;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("Zenis:")) {
                    TCBManajer.Zeni = Float.parseFloat(line.substring(6).trim());
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
    
    public static void saveZeni(double i) {
        File saveFile = getFile("Config/Zeni.sav");
        try (BufferedWriter writer = new BufferedWriter(new FileWriter(saveFile, false))) {
            if (i == 0) {
                writer.write("UseZeni=true\n");
                writer.write("Zenis: " + i);
            } else {
                writer.write("UseZeni=" + check[8] + "\n");
                writer.write("Zenis: " + i);
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    }
    
    public static boolean CheckCharUnlByZeni(String str) {
        File saveFile = getFile("Config/CharUnlocked.sav");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals(str)) return true;
            }
            return false;
        } catch (IOException e) {
            e.printStackTrace();
            return false;
        }
    }
    
    public static boolean useTitleSound() {
        if (firstRead[7]) return check[7];
        firstRead[7] = true;
        File saveFile = getFile("Config/TitleSound.sav");
        if (!saveFile.exists()) {
        try (BufferedWriter writer = new BufferedWriter(new FileWriter(saveFile, true))) {
            writer.write("TitleSound=true");
        } catch (IOException e) {
            e.printStackTrace();
        }
        return check[7] = true;
        } else {
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("TitleSound=true")) {
                    check[7] = true;
                    return check[7] = true;
                }
            }
            return check[7] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[7] = false;
        }
        }
    }
    
    public static boolean DebugMode() {
        File saveFile = getFile("Config/DebugMode.sav");
        if (!saveFile.exists()) {
        try (BufferedWriter writer = new BufferedWriter(new FileWriter(saveFile, true))) {
            writer.write("DebugMode=false");
            writer.write("\nDebugMode2=false");
            writer.write("\nShowCase=false");
            writer.write("\nShowTouchPos=false");
        } catch (IOException e) {
            e.printStackTrace();
        }
        return false;
        } else {
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("DebugMode=true")) {
                    return true;
                }
            }
            return false;
        } catch (IOException e) {
            e.printStackTrace();
            return false;
        }
        }
    }
    
    public static boolean DebugMode2() {
        if (firstRead[5]) return check[5];
        firstRead[5] = true;
        File saveFile = getFile("Config/DebugMode.sav");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("DebugMode2=true")) {
                    check[5] = true;
                    VideoLog.DEBUG = true;
                    return check[5] = true;
                }
            }
            return check[5] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[5] = false;
        }
    }
    
    public static boolean DebugProfile() {
        if (firstRead[16]) return check[16];
        firstRead[16] = true;
        File saveFile = getFile("Config/DebugMode.sav");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("Profile=true")) {
                    check[16] = true;
                    return check[16] = true;
                }
            }
            return check[16] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[16] = false;
        }
    }
    
    public static boolean ShowCase() {
        if (firstRead[0]) return check[0];
        firstRead[0] = true;
        File saveFile = getFile("Config/DebugMode.sav");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("ShowCase=true")) {
                    check[0] = true;
                    return check[0] = true;
                }
            }
            return check[0] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[0] = false;
        }
    }
    
    public static boolean ShowTouchPos() {
        if (firstRead[12]) return check[12];
        firstRead[12] = true;
        File saveFile = getFile("Config/DebugMode.sav");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("ShowTouchPos=true")) {
                    check[12] = true;
                    return check[12] = true;
                }
            }
            return check[12] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[12] = false;
        }
    }
    
    public static boolean ZipMode() {
        if (firstRead[1]) return check[1];
        firstRead[1] = true;
        File saveFile = getFile("Config/ZipMode.sav");
        if (!saveFile.exists()) {
        try (BufferedWriter writer = new BufferedWriter(new FileWriter(saveFile, true))) {
            writer.write("ZipMode=false");
            writer.write("\nZipMode=false");
        } catch (IOException e) {
            e.printStackTrace();
        }
        return check[1] = false;
        } else {
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("ZipMode=true")) {
                    check[1] = true;
                    return check[1] = true;
                }
            }
            return check[1] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[1] = false;
        }
        }
    }
    
    public static boolean UseIconsMenu() {
        if (firstRead[6]) return check[6];
        firstRead[6] = true;
        File saveFile = getFile("Config/Icons.dac");
        if (!saveFile.exists()) return check[6] = false; // Icons.dac e opcional
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.equals("UseMenu=true")) {
                    check[6] = true;
                    return check[6] = true;
                }
            }
            return check[6] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[6] = false;
        }
    }
    
    public static boolean PersistentMenu() {
        if (firstRead[3]) return check[3];
        firstRead[3] = true;
        File saveFile = getFile("Config/Icons.dac");
        if (!saveFile.exists()) return check[3] = false; // Icons.dac e opcional
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.contains("PersistentMenu=true")) {
                    check[3] = true;
                    return check[3] = true;
                }
            }
            return check[3] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[3] = false;
        }
    }
    
    public static int getIcon() {
        File saveFile = getFile("Config/Icons.dac");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("ICON:") && !line.contains("ANOSEL")) {
                    return Integer.parseInt(line.substring("ICON:".length()).split("ANO")[0].trim());
                } else if (line.startsWith("ICON:") && line.contains("ANOSEL")) {
                    return Integer.parseInt(line.substring("ICON:".length()).split("ANOSEL")[0].trim());
                }
            }
            return 6;
        } catch (IOException e) {
            e.printStackTrace();
            return 6;
        }
    }
    
    public static int getIconAno(boolean z) {
        File saveFile = getFile("Config/Icons.dac");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (!line.contains("ANOSEL") && z) continue;
                if (line.startsWith("ICON:")) {
                    if (!z) return Integer.parseInt(line.split("ANO:")[1].trim());
                    else return Integer.parseInt(line.split("ANOSEL:")[1].trim());
                }
            }
            return 1;
        } catch (IOException e) {
            e.printStackTrace();
            return 1;
        }
    }
    
    public static int getIconValues(int i) {
        File saveFile = getFile("Config/Icons.dac");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            String[] str = {"AREAX:", "AREAY:", "AREAW:", "AREAH:"};
            while ((line = reader.readLine()) != null) {
                if (line.startsWith(str[i])) {
                    return Integer.parseInt(line.split(str[i])[1].trim());
                }
            }
            return 5;
        } catch (IOException e) {
            e.printStackTrace();
            return 5;
        }
    }
    
    public static int getColumns() {
        File saveFile = getFile("Config/Icons.dac");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("COLS:")) {
                    return Integer.parseInt(line.split("COLS:")[1].trim());
                }
            }
            return 5;
        } catch (IOException e) {
            e.printStackTrace();
            return 5;
        }
    }
    
    public static int getRows() {
        File saveFile = getFile("Config/Icons.dac");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("ROWS:")) {
                    return Integer.parseInt(line.split("ROWS:")[1].trim());
                }
            }
            return 1;
        } catch (IOException e) {
            e.printStackTrace();
            return 1;
        }
    }
    
    public static void showToast(final String str, final boolean z) {
        Handler handler = new Handler(Looper.getMainLooper());
        handler.post(new Runnable() {
            @Override
            public void run() {
                Toast.makeText(activ, str, Toast.LENGTH_SHORT).show();
            }
        });
        if (z) LogUtil.log2(str);
    }

    public static void showToast(final String str) {
        Handler handler = new Handler(Looper.getMainLooper());
        handler.post(new Runnable() {
            @Override
            public void run() {
                Toast.makeText(activ, str, Toast.LENGTH_SHORT).show();
            }
        });
    }

    public static int FontValues(int i, int i2) {
        File saveFile = getFile("Config/Font.sav");
        if (!saveFile.exists()) {
        return 12;
        } else {
        try (BufferedReader reader = new BufferedReader(
            new InputStreamReader(new FileInputStream(saveFile), "UTF-8"))) {
            String line;
            String[] lines = {"W:", "H:", "C:"};
            int check = 0;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith(lines[i])) {
                    if (check == i2) return Integer.parseInt(line.substring(lines[i].length()).trim());
                    else check++;
                }
            }
            return 12;
        } catch (IOException e) {
            e.printStackTrace();
            return 12;
        }
        }
    }
    
    public static String getStringFromFile(String fileStr, String str, int i) {
        File saveFile = AndroidData.getFile(activ, fileStr);
        if (!saveFile.exists()) {
        return "";
        } else {
        try (BufferedReader reader = new BufferedReader(
            new InputStreamReader(new FileInputStream(saveFile), "UTF-8"))) {
            String line;
            int i2 = 0;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith(str)) {
                    if (i2 == i) return line.substring(str.length()).trim();
                    else i2++;
                }
            }
            return "";
        } catch (IOException e) {
            e.printStackTrace();
            return "";
        }
        }
    }
    
    public static int Font() {
        File saveFile = getFile("Config/Font.sav");
        if (!saveFile.exists()) return 0;
        try (BufferedReader reader = new BufferedReader(
            new InputStreamReader(new FileInputStream(saveFile), "UTF-8"))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("FONT:")) return Integer.parseInt(line.substring("FONT:".length()).trim());
            }
            return 0;
        } catch (IOException e) {
            e.printStackTrace();
            return 0;
        }
    }
    
    public static String Font(int i) {
        File saveFile = getFile("Config/Font.sav");
        if (!saveFile.exists()) return "";
        try (BufferedReader reader = new BufferedReader(
            new InputStreamReader(new FileInputStream(saveFile), "UTF-8"))) {
            String line;
            int i2 = 0;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("FILE:")) {
                    if (i2 == i) return line.substring("FILE:".length()).trim();
                    else i2++;
                } 
            }
            return "";
        } catch (IOException e) {
            e.printStackTrace();
            return "";
        }
    }
    
    public static int getFonts() {
        File saveFile = getFile("Config/Font.sav");
        if (!saveFile.exists()) {
        try (BufferedWriter writer = new BufferedWriter(new FileWriter(saveFile, true))) {
            writer.write("//Custom Font: 0=Default, 1=Custom Font, 2=Bitmap Font, 3=MONOSPACE Font, 4=Original Font\n");
            writer.write("FONT:0\nFILE:font/font0.png\nW:12\nH:12\nC:22\n");
            writer.write("CHARACTERS:!“”#$%&’()*+¸-./…~•`°♪—◇◆⬜⎡⎦[¥]ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz^çÁáÃãÀàÂâÊêÉéÈèÌìÎîÍíÒòÔôÕÓóÚúÙùÛûÇ");
            writer.write("\nFILE:font/font1.png\nW:12\nH:12\nC:22\n");
            writer.write("CHARACTERS:!\"#$%&'()*+,-./0123456789:;<=>?@⎡⎦[¥]ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz^ÁáÃãÀàÂâÊêÉéÈèÌìÎîÍíÒòÔôÕÓóÚúÙùÛû");
        } catch (IOException e) {
            e.printStackTrace();
        }
        return 2;
        }
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            int i = 0;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("FILE:")) i++;
            }
            return i;
        } catch (IOException e) {
            e.printStackTrace();
            return 0;
        }
    }
    
    public static boolean isCustomZoom() {
        if (firstRead[2]) return check[2];
        firstRead[2] = true;
        File saveFile = getFile("Config/CameraZoom.dac");
        try (BufferedReader reader = new BufferedReader(new FileReader(saveFile))) {
            String line;
            while ((line = reader.readLine()) != null) {
                if (line.startsWith("CAMERAZOOM:")) {
                    check[2] = true;
                    return check[2] = true;
                }
            }
            return check[2] = false;
        } catch (IOException e) {
            e.printStackTrace();
            return check[2] = false;
        }
    }
    
    public static AndroidGLModel.AndroidGLModelWithTransform createModel(
            String objPath,
            String mtlPath,
            float x, float y, float z,
            float rotX, float rotY, float rotZ,
            float scale) {
    
        AndroidGLModel.AndroidGLModelWithTransform model = null;
    
        try (InputStream objStream = new FileInputStream(AndroidData.getFile(activ, objPath));
             InputStream mtlStream = new FileInputStream(AndroidData.getFile(activ, mtlPath))) {
    
            // Carrega texturas do MTL
            Map<String, AndroidGLTexture> textures = AndroidGLModel.MTLParser.loadMTL(activ, mtlStream);
    
            // Cria modelo
            model = new AndroidGLModel.AndroidGLModelWithTransform(objStream, textures);
    
            // Aplica transformações
            model.setPosition(x, y, z);
            model.setRotation(rotX, rotY, rotZ);
            model.setScale(scale);
        } catch (Exception e) {
        }
    
        return model;
    }
    /* AndroidGLModel.AndroidGLModelWithTransform model = createModel(
            "models/carro.obj",
            "models/carro.mtl",
            0f, 0f, -5f,
            0f, 180f, 0f,
            1.0f);
    // Dentro do loop OpenGL
    model.draw(GetGlobalWork().gl);*/
    
    public static AndroidGLModel.AndroidGLModelWithTransform createModel(
            byte[] objData,
            byte[] mtlData,
            float x, float y, float z,
            float rotX, float rotY, float rotZ,
            float scale) {
    
        AndroidGLModel.AndroidGLModelWithTransform model = null;
    
        try (InputStream objStream = new ByteArrayInputStream(objData);
             InputStream mtlStream = new ByteArrayInputStream(mtlData)) {
    
            // Carrega texturas do MTL
            Map<String, AndroidGLTexture> textures = AndroidGLModel.MTLParser.loadMTL(activ, mtlStream);
    
            // Cria modelo
            model = new AndroidGLModel.AndroidGLModelWithTransform(objStream, textures);
    
            // Aplica transformações
            model.setPosition(x, y, z);
            model.setRotation(rotX, rotY, rotZ);
            model.setScale(scale);
        } catch (Exception e) {
        }
    
        return model;
    }
    
    public static int getIntFromO() {
        try {
            for (Field field : ext.o.class.getFields()) {
                if (field.getType() == int.class) {
                    return field.getInt(null);
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        return 0;
    }
    
    public static String[] getStringArrayFromO() {
        try {
            for (Field field : ext.o.class.getFields()) {
                if (field.getType() == String[].class) {
                    return (String[]) field.get(null);
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        return null;
    }
    
    public static int GetXAR(int var1) {
        Context context = activ;
        float baseAspect = 16f / 9f;
        int screenWidth = 0;
        int screenHeight = 0;
        DisplayMetrics metrics = new DisplayMetrics();
        WindowManager wm = (WindowManager) context.getSystemService(Context.WINDOW_SERVICE);
        if (Build.VERSION.SDK_INT >= 17) {
            wm.getDefaultDisplay().getRealMetrics(metrics);
        } else {
            wm.getDefaultDisplay().getMetrics(metrics);
        }
        screenWidth = metrics.widthPixels;
        screenHeight = metrics.heightPixels;

        float screenAspect = (float) screenWidth / screenHeight;
        if (screenAspect > baseAspect) {
            if (var1 == 90) var1 = 36;
            int x = (int) (var1 / baseAspect * screenAspect);
            var1 = (int) (x - (x - var1) / baseAspect);
        }
        return var1;
    }

    public static GlobalWork GetGlobalWork() {
        return gw;
    }
    
    public static final char readChar(short[] sArr, int i, int[] iArr, int i2) {
        int i3 = iArr[0] + i;
        int i4 = i2 - iArr[0];
        if (i4 > 1 && (sArr[i3] & 224) == 192 && (sArr[i3 + 1] & 192) == 128) {
            iArr[0] = iArr[0] + 2;
            return (char) ((sArr[i3 + 1] & 63) | ((sArr[i3] & 31) << 6));
        }
        if (i4 > 2 && (sArr[i3] & 240) == 224 && (sArr[i3 + 1] & 192) == 128 && (sArr[i3 + 2] & 192) == 128) {
            iArr[0] = iArr[0] + 3;
            return (char) ((sArr[i3 + 2] & 63) | ((sArr[i3] & 15) << 12) | ((sArr[i3 + 1] & 63) << 6));
        }
        if (i4 > 3 && (sArr[i3] & 248) == 240 && (sArr[i3 + 1] & 192) == 128 && (sArr[i3 + 2] & 192) == 128 && (sArr[i3 + 3] & 192) == 128) {
            iArr[0] = iArr[0] + 4;
            return (char) ((sArr[i3 + 3] & 63) | ((sArr[i3] & 7) << 18) | ((sArr[i3 + 1] & 63) << 12) | ((sArr[i3 + 2] & 63) << 6));
        }
        if (i4 > 0) {
            iArr[0] = iArr[0] + 1;
            if ((sArr[i3] & 128) == 0) {
                return (char) (sArr[i3] & 127);
            }
            return (char) 65533;
        }
        return (char) 65535;
    }

    public static String InttoString(int i, int i2) {
        /*String str = "0000000000000000" + i2;
        return str.substring(str.length() - i, str.length());*/
        boolean negative = i2 < 0;
        int abs = Math.abs(i2);
        String number = String.format("%0" + i + "d", abs);
        return negative ? "-" + number : number;
    }

    public static void SetGlobalWork(GlobalWork globalWork) {
        gw = globalWork;
    }
    
    public static void SetVibrator(Context context, int i) {
        if (i <= 0) {
            return;
        }
        if (vibrator == null) {
            vibrator = (Vibrator) ((Activity) context).getSystemService("vibrator");
        }
        vibrator.vibrate(i);
    }

    public static boolean deleteFile(Context context, String str) {
        Log.e("delete", str);
        if (Environment.getExternalStorageState().equals("mounted")) {
            try {
                context.deleteFile(Environment.getExternalStorageDirectory() + "/" + str);
            } catch (Exception e) {
                Log.e(TAG, "67:" + e);
            }
        }
        try {
            return context.deleteFile(str);
        } catch (Exception e2) {
            Log.e(TAG, "77:" + e2);
            return false;
        }
    }

    /**
     * Libera um array temporario grande que ninguem mais referencia. No Java nao faz nada (o GC cuida);
     * no port C (sem GC) devolve a memoria na hora. So use com arrays locais que nao foram guardados em lugar nenhum.
     */
    public static void freeArray(Object array) {
    }

    /** Le o stream inteiro e o fecha. Buffers locais: o Dump chama isto de varias threads ao mesmo tempo. */
    public static final byte[] getBytes(InputStream inputStream) throws IOException {
        try {
            ByteArrayOutputStream out = new ByteArrayOutputStream(5120);
            byte[] buf = new byte[8192];
            int read;
            while ((read = inputStream.read(buf)) != -1) out.write(buf, 0, read);
            return out.toByteArray();
        } finally {
            inputStream.close();
        }
    }

    public static byte[] getPackBinary(byte[] bArr, int i) {
        if (bArr == null) {
            return null;
        }
        int i2 = (i << 3) + 2;
        int i3 = (bArr[0] & 255) + ((bArr[1] & 255) << 8);
        int i4 = (bArr[i2] & 255) + ((bArr[i2 + 1] & 255) << 8) + ((bArr[i2 + 2] & 255) << 16) + ((bArr[i2 + 3] & 255) << 24);
        int i5 = (bArr[i2 + 4] & 255) + ((bArr[i2 + 5] & 255) << 8) + ((bArr[i2 + 6] & 255) << 16) + ((bArr[i2 + 7] & 255) << 24);
        byte[] bArr2 = new byte[i5];
        System.arraycopy(bArr, i4 + (i3 << 3) + 2, bArr2, 0, i5);
        return bArr2;
    }

    public static int getPackCount(byte[] bArr, int i) {
        return (bArr[i] & 255) + ((bArr[i + 1] & 255) << 8);
    }

    public static int getPackPos(byte[] bArr, int i, int i2) {
        int i3 = i2 + (i << 3) + 2;
        return (bArr[i3] & 255) + ((bArr[i3 + 1] & 255) << 8) + ((bArr[i3 + 2] & 255) << 16) + ((bArr[i3 + 3] & 255) << 24) + (((bArr[i2] & 255) + ((bArr[i2 + 1] & 255) << 8)) << 3) + 2 + i2;
    }

    public static int getPackSize(byte[] bArr, int i, int i2) {
        int i3 = i2 + 2 + (i << 3);
        return (bArr[i3 + 4] & 255) + ((bArr[i3 + 5] & 255) << 8) + ((bArr[i3 + 6] & 255) << 16) + ((bArr[i3 + 7] & 255) << 24);
    }

    public static byte[] http2data(String str) throws Exception {
        return new byte[]{49};
    }

    public static String loadSharedPreferences(Context context, String str, String str2) throws Exception {
        try {
            return ((Activity) context).getSharedPreferences(str, 0).getString(str2, "");
        } catch (Exception e) {
            Log.e(TAG, "500:" + e);
            throw e;
        }
    }
    
    public static byte[] getFileBytes(String str) {
        try {
            return getBytes(getFileIn(str));
        } catch (IOException e) {
            return null;
        }
    }

    /** Dados essenciais (gamedata.pac, text00.pac, mk.bin...) que o mod ativo traz na propria pasta de dados; null = usa os do jogo base. */
    static File modDataFile(String str) {
        File d = ModLoader.dir;
        if (d == null || str == null || str.equals("save.bin")) return null;   // save.bin ja vive na pasta do mod (AndroidData.getFile)
        File f = new File(d, str);
        return f.isFile() ? f : null;
    }

    public static byte[] readDataFile(Context context, String str) {
        Log.e("Era 3", str);
        File modFile = modDataFile(str);
        if (modFile != null) {
            try {
                return getBytes(new FileInputStream(modFile));
            } catch (IOException e) {
                e.printStackTrace();
            }
        }
        boolean z = false;
        File dataF = context.getFilesDir();
        File GameF = AndroidData.getFile(context, "");
        File folder = z ? dataF : GameF;
        if (str.equals("save.bin")) {
            try {
                if (!new File(folder, str).exists() && !copyFile(new File((z ? GameF : dataF), str), new File(folder, str))) {
                    writeDataFile(context, str, getBytes(context.getAssets().open(str)), z);
                }
                return getBytes(new FileInputStream(new File(folder, str)));
            } catch (IOException e) {
                e.printStackTrace();
            }
        } else {
            try {
                boolean fileType = str.endsWith(".png") || str.endsWith(".bin");
                if (!AndroidData.privatem && !AndroidData.assets || !TCBManajer.slotprefix.isEmpty() && str.contains(TCBManajer.slotprefix) || fileType) {
                    if (!new File(folder, str).exists() && fileType) {
                        writeDataFile(context, str, getBytes(context.getAssets().open(str)), z);
                    }
                    return getBytes(new FileInputStream(new File(folder, str)));
                }
                return getBytes(context.getAssets().open(str));
            } catch (IOException e2) {
                e2.printStackTrace();
            }
        }
        return null;
    }
    
    public static boolean copyFile(File origem, File destino) {
        if (!origem.exists()) return false;
        try (InputStream in = new FileInputStream(origem);
             OutputStream out = new FileOutputStream(destino)) {
    
            byte[] buffer = new byte[4096];
            int bytesLidos;
    
            while ((bytesLidos = in.read(buffer)) != -1) {
                out.write(buffer, 0, bytesLidos);
            }
        } catch (IOException e) {
            return false;
        }
        return true;
    }

    public static byte[] readDataFile(Context context, String str, int i, int i2) {
        Log.e("Era 2", str);
        byte[] bArr = (byte[]) null;
        try {
            bArr = new byte[i2];
            File modFile = modDataFile(str);
            InputStream open = modFile != null ? new FileInputStream(modFile) : context.getAssets().open(str);
            open.skip(i);
            open.read(bArr, 0, i2);
            open.close();
            return bArr;
        } catch (IOException e) {
            e.printStackTrace();
            return bArr;
        }
    }

    public static byte[] readDataRaw(Context context, String str) throws Exception {
        Log.e("Era 1", str);
        return readDataFile(context, str);
    }

    public static void saveSharedPreferences(Context context, String str, String str2, String str3) throws Exception {
        try {
            SharedPreferences.Editor edit = ((Activity) context).getSharedPreferences(str, 0).edit();
            edit.putString(str2, str3);
            edit.commit();
        } catch (Exception e) {
            Log.e(TAG, "484:" + e);
            throw e;
        }
    }

    public static void startBrowser(Context context, String str) {
        ((Activity) context).startActivityForResult(new Intent("android.intent.action.VIEW", Uri.parse(str)), 0);
    }

    public static boolean writeDataFile(Context context, String str, byte[] bArr, boolean z) {
        FileOutputStream fileOutputStream = null;
        Log.e("write ls", str);
        FileOutputStream fileOutputStream2 = null;
        try {
            File folder = z ? context.getFilesDir() : AndroidData.getFile(context, "");
            fileOutputStream = new FileOutputStream(new File(folder, str));
        } catch (Exception e) {
        } catch (Throwable th) {
            th = th;
        }
        try {
            fileOutputStream.write(bArr, 0, bArr.length);
            fileOutputStream.flush();
            if (fileOutputStream != null) {
                try {
                    fileOutputStream.close();
                } catch (IOException e2) {
                }
            }
            return true;
        } catch (Exception e3) {
            fileOutputStream2 = fileOutputStream;
            if (fileOutputStream2 == null) {
                return false;
            }
            try {
                fileOutputStream2.close();
                return false;
            } catch (IOException e4) {
                return false;
            }
        } catch (Throwable th2) {
            fileOutputStream2 = fileOutputStream;
            if (fileOutputStream2 != null) {
                try {
                    fileOutputStream2.close();
                } catch (IOException e5) {
                }
            }
            throw th2;
        }
    }
    
    /**
     * Destino exclusivo da extração dos assets empacotados no APK.
     * Somente o mod principal (ModLoader.dir) pode receber esses arquivos;
     * os mods Multiple são fontes de leitura e nunca são destinos de extração.
     * A pasta Mods/ continua pertencendo à instalação base.
     */
    private static File getAssetExtractionFile(String relative) {
        if (relative == null || relative.length() == 0) {
            return ModLoader.dir != null ? ModLoader.dir : AndroidData.getBaseFile(activ, "");
        }
        String normalized = relative.replace("\\", "/");
        while (normalized.startsWith("/")) normalized = normalized.substring(1);

        // Mods contém os próprios mods instalados; não deve ser redirecionada
        // para dentro do mod principal.
        if (normalized.equals("Mods") || normalized.startsWith("Mods/")) {
            return AndroidData.getBaseFile(activ, normalized);
        }

        File root = ModLoader.dir != null
                ? ModLoader.dir
                : AndroidData.getBaseFile(activ, "");
        return new File(root, normalized);
    }

    public static void copyAsset(Context context, String assetF) {
        try {
            String[] assets = context.getAssets().list(assetF);
            File destination = getAssetExtractionFile(assetF);
            if (assets.length == 0) {
                if (destination.exists()) return;
                writeDataFile(context, destination, getBytes(context.getAssets().open(assetF)));
            } else {
                // A extração usa um destino explícito: nunca passa pelos overlays
                // de leitura dos mods complementares.
                if (!destination.exists()) destination.mkdirs();
                for (String asset : assets) {
                    String path = assetF.isEmpty() ? asset : assetF + "/" + asset;
                    copyAsset(context, path);
                }
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
    }

    public static boolean writeDataFile(Context context, File file, byte[] data) {
        FileOutputStream fos = null;
        try {
            if (!file.getParentFile().exists()) file.getParentFile().mkdirs();
            fos = new FileOutputStream(file);
            fos.write(data);
            fos.flush();
            return true;
        } catch (Exception e) {
            e.printStackTrace();
            return false;
        } finally {
            if (fos != null) {
                try {
                    fos.close();
                } catch (IOException ignored) {}
            }
        }
    }
    
    public static boolean writeDataFile(String str, byte[] bArr, int i, int i2, int i3, boolean z) {
        RandomAccessFile randomAccessFile = null;
        try {
            if (i + i2 > bArr.length) {
                i2 = bArr.length - i;
            }
            if (i2 <= 0) {
                if (0 != 0) {
                    try {
                        randomAccessFile.close();
                    } catch (Exception e) {
                    }
                }
                return false;
            }
            RandomAccessFile randomAccessFile2 = new RandomAccessFile(/*(Environment.getExternalStorageState().equals("mounted") && z) ? Environment.getExternalStorageDirectory() + "/" + str : */activ.getFilesDir() + "/" + str, "rw");
            try {
                randomAccessFile2.seek(i3);
                randomAccessFile2.write(bArr, i, i2);
                randomAccessFile2.close();
                RandomAccessFile randomAccessFile3 = null;
                if (0 != 0) {
                    try {
                        randomAccessFile3.close();
                    } catch (Exception e2) {
                    }
                }
                return true;
            } catch (Exception e3) {
                randomAccessFile = randomAccessFile2;
                if (randomAccessFile != null) {
                    try {
                        randomAccessFile.close();
                    } catch (Exception e4) {
                    }
                }
                return false;
            } catch (Throwable th) {
                th = th;
                randomAccessFile = randomAccessFile2;
                if (randomAccessFile != null) {
                    try {
                        randomAccessFile.close();
                    } catch (Exception e5) {
                    }
                }
                throw th;
            }
        } catch (Exception e6) {
        } catch (Throwable th2) {
        }
        return false;
    }
    
    public static int checkBgm() {
    try {
        Context context = activ;
        File baseDir = AndroidData.getFile(context, "");
        File[] files = listDataFiles(context);
        int count = 0;
        if (files != null) {
            for (int i = 0; i < files.length; i++) {
                String name = files[i].getName();
                if (name.startsWith("bgm_") && name.endsWith(".ogg")) {
                    count++;
                }
            }
        }
        return count;
    } catch (Exception e) {
        return 0;
    }
}

    public static boolean checkFile(Context context, String str) {
        try {
            if (AndroidData.privatem) {
            context.getAssets().open(str).close();
            return true;
            }
            return AndroidData.getFile(context, str).exists();
        } catch (Exception e) {
            return false;
        }
    }
}
