/* j2c v4: Utility */
#include "j2c_all.h"

static bool Utility_assetExists(Context * context, const char * str);

/* Existe como asset empacotado? (Java: context.getAssets().open(str).close(), excecao -> false)
 * Os menus testam centenas de nomes (char00..89 x 3 arquivos, cartas, fundos): em PSP/3DS/Vita/Wii U/PS2 cada fopen no cartao custa ~10-15 ms.
 * Uma unica listagem da pasta (sem diferenciar maiusculas, como o FAT) responde a todos os testes; a pasta de assets e somente-leitura. */
/* Existe como asset empacotado? (Java: context.getAssets().open(str).close(), excecao -> false)
 * Os menus testam centenas de nomes (char00..89 x 3 arquivos, cartas, fundos): em PSP/3DS/Vita/Wii U/PS2 cada fopen no cartao custa ~10-15 ms.
 * Uma unica listagem da pasta (sem diferenciar maiusculas, como o FAT) responde a todos os testes; a pasta de assets e somente-leitura. */
static bool Utility_assetExists(Context * context, const char * str) {
    static char ** names; static int nn; static int listed;   /* listed: 0 ainda nao, 1 ok, -1 sem listagem (usa fopen) */
    if (context == NULL || str == NULL) {
        return false;
    }
    if (listed == 0) {
        names = AssetManager_list(Context_getAssets(context), "", &nn);
        listed = (names && nn > 0) ? 1 : -1;
    }
    if (listed > 0 && !strchr(str, '/')) {
        for (int i = 0; i < nn; i++) {
            const unsigned char * x = (const unsigned char *)names[i]; const unsigned char * y = (const unsigned char *)str;
            while (*x && *y && ((*x | 32) == (*y | 32) || *x == *y)) { x++; y++; }
            if (*x == 0 && *y == 0) return true;
        }
        return false;
    }
    FILE * f = AssetManager_open(Context_getAssets(context), str);
    if (f == NULL) {
        return false;
    }
    fclose(f);
    return true;
}


const char * Utility_TAG;
int32_t Utility_ac;
Context * Utility_activ;
GlobalWork * Utility_gw;
Vibrator * Utility_vibrator;
ByteArrayOutputStream * Utility_bo;
int8_t * Utility_arr;
int32_t Utility_cards;
int32_t Utility_backs;
ConnectionManajer * Utility_cm;
J2CList * Utility_GIFtex;
bool * Utility_firstRead;
bool * Utility_check;
int32_t * Utility_checkInt;
int32_t * Utility_checkInt2;
int32_t * Utility_checkInt3;
bool Utility_story;
GamepadInput * Utility_gamepad;
J2CList * Utility_activeThisFrame;
J2CList * Utility_activeLastFrame;
WhiteBallController * Utility_whiteBall;
bool Utility_useM;
StickCfg * Utility_leftStick;
DpadCfg * Utility_dpad;
J2CMap * Utility_buttons;
int32_t * Utility_ZoomIn;
int32_t * Utility_ZoomOut;
J2CMap * Utility_LINE_CACHE;
Pattern * Utility_CHAR_RE;
int32_t * Utility_dacChr;
int32_t * Utility_dacAno;
const char * * * Utility_dacVal;
void * Utility_dacSrc;
int64_t Utility_dacChecked;
int32_t Utility_dacLen;
void * Utility_airSrc;
int32_t * Utility_airIds;
int32_t Utility_airCnt;
int32_t Utility_panelHeld;
int32_t Utility_panelPend;
int32_t Utility_panelAge;
void Utility___init(Utility *self) {
    if (!self) return;
}

Utility *Utility_new(void) {
    Utility *self = (Utility *)J2C_OBJECT_CALLOC(1, sizeof(Utility));
    if (!self) return NULL;
    self->__cls = Utility_CLSID;
    Utility___init(self);
    return self;
}

void Utility_writeExtraFiles(void) {
    for (int32_t i = 0; (i < J2C_ALEN(Utility_checkInt)); (i++)) {
        (Utility_checkInt[i] = (-1));
    }
    for (int32_t i = 0; (i < J2C_ALEN(Utility_checkInt2)); (i++)) {
        (Utility_checkInt2[i] = (-1));
    }
    for (int32_t i = 0; (i < J2C_ALEN(Utility_checkInt3)); (i++)) {
        (Utility_checkInt3[i] = (-1));
    }
    File * dir = Utility_getFolder("Config");
    File * mainDir = Utility_getFolder("");
    File * storeDir = Utility_getFolder("Store");
    Utility_writeFromAssets("Store");
    Utility_writeFromAssets("Config");
    Utility_createFileIfNotExists(dir, "PreBattle.dac", "MusicMenuInArcade=false");
    Utility_createFileIfNotExists(dir, "Audio.dac", J2C_concat(J2C_concat(J2C_concat("Extra audio function made by GdGohan\n", "//$SE_STOPBGM:19 $TIME:10\n"), "//$SE_STOPBGM:20 $TIME:10\n"), "//$SE_MP: 19 20\n"));
    Utility_createFileIfNotExists(dir, "AudioSND.dac", J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("$SND_55:bgm_03=Test\n", "$SND_56:bgm_04\n"), "$SND_57:bgm_05\n"), "$SND_58:bgm_06\n"), "$SND_59:bgm_07\n"), "$SND_60:bgm_14\n"), "$SND_61:bgm_15\n"), "$SND_62:bgm_02\n"), "$SND_:bgm_17=Solid State Scouter\n"), "$SND_:bgm_18=FLOW - Cha-La Head-Cha-La\n"), "$SND_:bgm_19=FLOW - Hero - Kibou no uta\n"), "$SND_:bgm_20=FLOW - Hero - Kibou no uta - Instrumental (2020 Live)"));
    Utility_createFileIfNotExists(dir, "BackDestruction.dac", "//NEWBACK:2 ABACK:0 SE:25\n");
    Utility_createFileIfNotExists(dir, "BackNo.dac", J2C_concat(J2C_concat(J2C_concat("$BACK_:0=Stage 1\n", "$BACK_:1=Stage 2\n"), "$BACK_:2=Stage 3\n"), "$BACK_:3=Stage 4\n"));
    Utility_createFileIfNotExists(dir, "CharUnlocked.sav", "//ALL");
    Utility_createFileIfNotExists(dir, "CharTransformation.dac", J2C_concat("ACHAR:0 TCHAR:9 SYNCHROSPEED:0.5\nACHAR:9 TCHAR:0 SYNCHRO:45 SYNCHROSPEED:0.8 LIFE:80\n", "ACHAR:13 SUBCHAR:0 SYNCHRO:20 SYNCHROSPEED:1.15 LIFE:50"));
    Utility_createFileIfNotExists(dir, "ExtraSlot.dac", J2C_concat("//Folder: slots/CHARXX/charxx_y.pac, chardemoxx_y.pac, charf0xxx_y.pac\n", "//ACHAR:0 ECHAR:_slot1=Goku 02\n"));
    Utility_createFileIfNotExists(dir, "SwapChar.dac", "//PCHAR: 0 SE: 6\n");
    Utility_createFileIfNotExists(dir, "CameraZoom.dac", "useCustomZoom=true\nZoomIn\n0|20|0|120|120|100\n\nZoomOut\n0|-10|0|80|80|90");
    Utility_createFileIfNotExists(dir, "NewShadow.dac", "useShadow=false\n// ShadowMode=blob (elipse no chao) | reflection (reflexo antigo, so com paleta)\nShadowMode=blob\nShadowWidth=64\nShadowHeight=16\nShadowAlpha=110\nShadowYOffset=0\nShadowFadeDist=120\nShadowMinScale=40\n// ShadowImage=Config/shadow.png (opcional)\n");
    Utility_createFileIfNotExists(dir, "BackShadow.dac", "4=false");
    Utility_createFileIfNotExists(dir, "NewMenu.dac", J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("//New character selection menu (replaces Icons.dac, which is now optional)\n", "//Character icon: Store/charNN.png (NN = 2-digit ID) on the background Config/select/base.png\n"), "//Slot positions: Config/select/select.ini (generated by editor_layout_selecao.html)\n"), "UseMenu=true\nPersistentMenu=true\n"), "Layout=select.ini\nBase=base.png\nSelected=selected.png|behind\n"), "//AREAX/AREAY: Layout position on screen 480x320 (omit = centered)\n"), "//AREAX=0\n//AREAY=0\n"), "//Padding: icon margin within the slot, in pixels\nPadding=0\n"), "//Smooth=true Smooth the icon when resizing.\nSmooth=false\n"), "//Elements=elements.ini (optional, in Config/select): title, counter, name, portrait, buttons, frames... see elements.ini\n"), "Elements=elements.ini"));
    Utility_createFileIfNotExists(dir, "Examples.txt", J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("effect.pac\ndac:\n\n$ANO_416: {\n      $PRIO: -2, \n      $MPTS:{ \n         $MPT_0:{", "            $TIME: 30, $IMG: 85, $MID:[-152, -8], $OPT:{$FLAG: 0, $DATA: B[0,0,1,0]}, $RAZ:{$ROT: 0, $ALPHA: 255, $XZOOM: 600, $YZOOM: 460}, "), "         }, \n         $MPT_1:{\n            $TIME: 90, $IMG: 85, $MID:[-152, -8], $RAZ:{$ROT: 0, $ALPHA: 0, $XZOOM: 600, $YZOOM: 460}, \n         }, "), "         $MPT_2:{\n            $TIME: 60, $IMG: 85, $MID:[-152, -8], $OPT:{$FLAG: 0, $DATA: B[0,0,1,0]}, $RAZ:{$ROT: 0, $ALPHA: 0, $XZOOM: 600, $YZOOM: 460}, "), "         }, \n         $MPT_3:{\n            $TIME: 1, $IMG: 85, $MID:[-152, -8], $RAZ:{$ROT: 0, $ALPHA: 255, $XZOOM: 600, $YZOOM: 460}, $SE:27,\n         }, "), "      },\n   },\n\n   BackDestruction.dac:\n\n   NEWBACK: 11 ABACK:0 SE:26\n\n   ABACK (Current)\n\n   $SE:number = se_number -1.ogg\n\n   SE_MP: = se_+number.ogg"));
    Utility_createFileIfNotExists(storeDir, "CharDescription.txt", J2C_concat(J2C_concat(J2C_concat("Goku SSJ|Starting character\nKrillin\nGohan SSJ\nPiccolo\nVegeta\n", "Freeza\nCell\nTrunks\nMajin Boo\nGoku SSJ3\nGotenks SSJ3\n"), "Bardock\nVegitto SSJ\nGoku SSJ God|BoG\nBeerus|God of Destruction\n"), "Bardock SSJ|The first Super Saiyan"));
    Utility_createFileIfNotExists(storeDir, "CardDescription.txt", "Goku SSJ God Card|Card of a new Super Saiyan God\nBeerus Card|Card of a God of Destruction");
    Utility_createFileIfNotExists(storeDir, "CharValues.txt", "1\n1\n1\n1\n1\n2\n3\n2\n3\n3\n3\n2\n4\n14\n14\n7.2");
    Utility_createFileIfNotExists(storeDir, "CardValues.txt", "45\n50");
    Utility_createFileIfNotExists(Utility_getFolder("Extra"), "Extra.txt", J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("http://web.archive.org/web/20150412230131/http://dbtb.channel.or.jp/\n", "http://web.archive.org/web/20141220030900/http://dbrpg.bngames.net/\n"), "http://web.archive.org/web/20140914202837/http://dbus.bngames.net/\n"), "https://m.youtube.com/watch?v=Pb859BsRQ3k\n"), "https://youtu.be/kBxh4_imdLo?si=6SM4j7KwL26poiaM\n"), "https://youtu.be/F0c26hDPr5E?si=KTuUXqWS5NEsrNKT\n"), "com.namcobandaigames.dragonballrpg\n"), "com.namcobandaigames.dragonballtap.apk\n"), "com.namcobandaigames.dragonballswipe\n"), "http://web.archive.org/web/https://play.google.com/store/apps/details?id=packageid\n"), "ドラゴンボール タップバトル\n"), "https://youtu.be/tz1AWl6dz4Q?si=c8gKNl1lNI1o6YnN\n"), "https://youtu.be/Netdlf4-gB0?si=Z9sbgM6jLOgc6P5w\n"), "http://web.archive.org/web/http://www.bandainamcogames.co.jp/cs/list/dragonball/tagvs/\n"), "https://db-zenkai.com/?utm_source=youtube&utm_medium=direct&utm_campaign=direct"));
    Utility_getFolder("Store/Online");
    Utility_createFileIfNotExists(storeDir, "OnlineStoreExample.ini", J2C_concat(J2C_concat(J2C_concat(J2C_concat("//[XX]   = NEW character: use the next free number after the last character (characters are renamed)\n", "//[XX-R] = REPLACE: replaces character number XX\n"), "[13]\nname = X1\ndescription = test\nprice = 0.0\nthumb = https://site.com/char01/thumb.png\nimg1 = https://site.com/char13/01.png\n"), "img2 = https://site.com/char13/02.png\nimg3 = https://site.com/char13/03.png\npac1 = https://site.com/char13/char13.pac\n"), "pac2 = https://site.com/char13/chardemo13.pac\npac3 = https://site.com/char13/charf0013.pac\nx=155\ny=79\nsize=137\n"));
    Utility_createFileIfNotExists(storeDir, "link.txt", "//To test a local ini (in DebugMode2 only): Online/OnlineStoreExample.ini\nhttps://github.com/GdGohan/TapUtilPlus/raw/refs/heads/main/CHARS/OnlineStoreExample.ini");
    Utility_createFileIfNotExists(dir, "BackScroll.sav", "BackScroll=true");
    Utility_createFileIfNotExists(dir, "BattleBgm.dac", "useBattleBGM=true\nFinal:3=1\n3=1\n4=1\n5=1\n14=1\n15=1\n6=1\n7=1\n17=1\n18=1\n19=1\n20=1");
    Utility_createFileIfNotExists(dir, "gamepad.cfg", J2C_concat(J2C_concat("[LEFT_STICK]\nCENTER_X=44\nCENTER_Y=236\nRADIUS=48\nDEADZONE=0.25\nID=100\n\n[DPAD]\nUP=44,195\nDOWN=44,272\nLEFT=-11,236\nLEFTUP=-11,195\nLEFTDOWN=-11,272\nRIGHT=72,236", "\nRIGHTUP=72,195\nRIGHTDOWN=72,272\nID=101\n\n[A]\nX=481\nY=272\nID=200\n\n[B]\nX=376\nY=272\nID=201\n\n[X]\nX=423\nY=214\nID=202\n\n[Y]\nX=490\nY=188\nID=203\n\n[R1]\nX=489"), "\nY=137\nID=204\n\n[R2]\nX=44\nY=0\nID=205\n\n[START]\nX=238\nY=29\nID=206"));
    Utility_createFileIfNotExists(dir, "HideGamepad.ini", "HideGamepad=false");
    Utility_createFileIfNotExists(dir, "Video.dac", J2C_concat(J2C_concat("//SEPV: 25 PLAYER: VIDEO: VegetaSsj2.mp4 TIME: 12 PAUSE: 1 STOPBGM: 1\n//BGPV: bgm_16 PLAYER: VIDEO: BadApple.mp4 TIME: 219 PAUSE: 2 STOPBGM: 1", "//SEPV: 26 PLAYER: 4 CPU: 0 BACKNO: -1 VIDEO: VegetaSsj2_cpu0.mp4 TIME: 12 PAUSE: 0 STOPBGM: 1\n//SEPV: 27 PLAYER: 4 CPU: 0 BACKNO: 2 VIDEO: VegetaSsj2_cpu0.mp4 TIME: 12 PAUSE: 3 STOPBGM: 0"), "//SEPV: 27 PLAYER: 5 CPU: 7 BACKNO: 2 VIDEO: VegetaSsj2_cpu0.mp4 TIME: 12 PAUSE: 3 STOPBGM: 0\n//SEPV: 28 PLAYER: -1 CPU: BACKNO: 2 VIDEO: VegetaSsj2.mp4 TIME: 12 PAUSE: 3 STOPBGM: 1"));
    Utility_createFileIfNotExists(dir, "Palette.dac", "usePalette=true\nloadPaletteOfAll=false\nBACK00: back00\nCHAR00: char00");
    Utility_createFileIfNotExists(dir, "AltPalette.dac", "BACK00: Evening\nBACK00: Night\n\nCHAR00: test\nCHAR00: test2\n CHAR09 //Not having a definition allows transformations to load the palette of the previous character.");
    Utility_createFileIfNotExists(dir, "ChrBgEffectAno.dac", "13=357\nIcon:13=233\nRender:13=234");
    Utility_createFileIfNotExists(dir, "Xml.dac", "CHAR13 ANO:61 XML:char13.xml DFXML: LIFE:");
    Utility_useTitleSound();
    Utility_getFolder("Back");
    Utility_getFolder("frames");
    Utility_getFolder("Music");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((!File_exists(File_new2(mainDir, "loading.gif")))) {
                {
                Utility_writeDataFile__0(Utility_activ, "loading.gif", Utility_getBytes(AssetManager_openIS(Context_getAssets(Utility_activ), "loading.gif")), false);
                }
            }
            const char * * str = J2C_ARRLIT(const char *, 3, "music", "color", "stage");
            for (int32_t i = 0; (i < J2C_ALEN(str)); (i++)) {
                {
                const char * volatile str2 = J2C_concat(J2C_concat("select_", str[i]), ".ogg");
                if ((!File_exists(File_new2(mainDir, str2)))) {
                    {
                    Utility_writeDataFile__0(Utility_activ, str2, Utility_getBytes(AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat("Audios/", str2))), false);
                    }
                }
                }
            }
            const char * volatile str2 = "TapBattle.mp3";
            if ((!File_exists(File_new2(mainDir, str2)))) {
                {
                Utility_writeDataFile__0(Utility_activ, str2, Utility_getBytes(AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat("Audios/", str2))), false);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    /* Bloco independente: ball.png/dialog.png/effects nao devem depender do sucesso dos passos anteriores. */
    {
        J2CExFrame j2c_tf2;
        static const int32_t j2c_tc2[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
        if (setjmp(j2c_tf2.jb) == 0) {
            const char * volatile str2 = "effects.xml";
            const char * effect = "effects/BackXX";
            (str2 = "effects.xml");
            if ((!File_exists(File_new2(Utility_getFolder(effect), str2)))) {
                {
                Utility_writeDataFile__0(Utility_activ, J2C_concat(J2C_concat(effect, "/"), str2), Utility_getBytes(AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat("Extra/", str2))), false);
                }
            }
            for (int32_t i = 0; (i <= 5); (i++)) {
                {
                (str2 = J2C_concat(J2C_concat("frame", Str_valueOfI((int32_t)(i))), ".png"));
                if ((!File_exists(File_new2(Utility_getFolder(effect), str2)))) {
                    {
                    Utility_writeDataFile__0(Utility_activ, J2C_concat(J2C_concat(effect, "/"), str2), Utility_getBytes(AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat("Extra/", str2))), false);
                    }
                }
                }
            }
            (str2 = "dialog.png");
            if ((!File_exists(File_new2(Utility_getFolder("Config/Story"), str2)))) {
                {
                Utility_writeDataFile__0(Utility_activ, J2C_concat("Config/Story/", str2), Utility_getBytes(AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat("Extra/", str2))), false);
                }
            }
            (str2 = "ball.png");
            if ((!File_exists(File_new2(dir, str2)))) {
                {
                Utility_writeDataFile__0(Utility_activ, J2C_concat("Config/", str2), Utility_getBytes(AssetManager_openIS(Context_getAssets(Utility_activ), J2C_concat("Extra/", str2))), false);
                }
            }
            J2C_ex_pop(&j2c_tf2);
        } else {
            void *j2c_te2 = j2c_tf2.exc;
            (void)j2c_te2;
        }
    }
}

/* completo: 0 TODO */
void Utility_writeFromAssets(const char * str) {
    Utility_copyAsset(Utility_activ, str);
}

int32_t Utility_getChrRdEffectAno(int32_t i, int32_t i2) {
    if ((i < 0)) {
        return (-2);
    } else if ((i >= J2C_ALEN(Utility_checkInt3))) {
        (Utility_checkInt3 = (int32_t *)J2C_arrcopyOf(Utility_checkInt3, (i + 1), sizeof(int32_t)));
    }
    if ((Utility_checkInt3[i] != (-1))) {
        return Utility_checkInt3[i];
    }
    (Utility_checkInt3[i] = (-2));
    File * saveFile = Utility_getFile("Config/ChrBgEffectAno.dac");
    if ((!File_exists(saveFile))) {
        {
        return (-2);
        }
    }
    const char * str = ((i2 == 178) ? "Render:" : NULL);
    if ((str == NULL)) {
        return (-2);
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (((Str_startsWith(line, J2C_concat(str, Str_valueOfI((int32_t)(i)))) || Str_startsWith(line, J2C_concat(J2C_concat(str, " "), Str_valueOfI((int32_t)(i))))) && Str_contains(line, "="))) {
                {
                (Utility_checkInt3[i] = ((int32_t)(strtol((const char *)(Str_split(line, "=")[1]), NULL, (int)(10)))));
                int32_t j2c_return_1 = Utility_checkInt3[i];
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            } else {
                continue;
            }
            }
        }
        int32_t j2c_return_2 = (-2);
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

int32_t Utility_getChrIcEffectAno(int32_t i, int32_t i2) {
    if ((i < 0)) {
        return (-2);
    } else if ((i >= J2C_ALEN(Utility_checkInt2))) {
        (Utility_checkInt2 = (int32_t *)J2C_arrcopyOf(Utility_checkInt2, (i + 1), sizeof(int32_t)));
    }
    if ((Utility_checkInt2[i] != (-1))) {
        return Utility_checkInt2[i];
    }
    (Utility_checkInt2[i] = (-2));
    File * saveFile = Utility_getFile("Config/ChrBgEffectAno.dac");
    if ((!File_exists(saveFile))) {
        {
        return (-2);
        }
    }
    const char * str = ((i2 == 77) ? "Icon:" : NULL);
    if ((str == NULL)) {
        return (-2);
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (((Str_startsWith(line, J2C_concat(str, Str_valueOfI((int32_t)(i)))) || Str_startsWith(line, J2C_concat(J2C_concat(str, " "), Str_valueOfI((int32_t)(i))))) && Str_contains(line, "="))) {
                {
                (Utility_checkInt2[i] = ((int32_t)(strtol((const char *)(Str_split(line, "=")[1]), NULL, (int)(10)))));
                int32_t j2c_return_1 = Utility_checkInt2[i];
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            } else {
                continue;
            }
            }
        }
        int32_t j2c_return_2 = (-2);
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

int32_t Utility_getChrBgEffectAno(int32_t i) {
    if ((i < 0)) {
        return (-2);
    } else if ((i >= J2C_ALEN(Utility_checkInt))) {
        (Utility_checkInt = (int32_t *)J2C_arrcopyOf(Utility_checkInt, (i + 1), sizeof(int32_t)));
    }
    if ((Utility_checkInt[i] != (-1))) {
        return Utility_checkInt[i];
    }
    (Utility_checkInt[i] = (-2));
    File * saveFile = Utility_getFile("Config/ChrBgEffectAno.dac");
    if ((!File_exists(saveFile))) {
        {
        return (-2);
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if ((Str_startsWith(line, J2C_TODO("metodo de objeto sem tipo", "valueOf")) && Str_contains(line, "="))) {
                {
                (Utility_checkInt[i] = ((int32_t)(strtol((const char *)(Str_split(line, "=")[1]), NULL, (int)(10)))));
                int32_t j2c_return_1 = Utility_checkInt[i];
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            } else {
                continue;
            }
            }
        }
        int32_t j2c_return_2 = (-2);
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
J2CList * Utility_cachedLines(const char * rel) {
    int64_t nowMs = J2C_millis();
    void * * hit0 = ((void * *)(J2CMap_get(Utility_LINE_CACHE, ((const void *)(rel)))));
    if (((((hit0 != NULL) && (J2C_ALEN(hit0) > 3)) && (nowMs >= J2C_unbox_l(((void *)(hit0[3]))))) && ((nowMs - J2C_unbox_l(((void *)(hit0[3])))) < 1000LL))) {
        {
        J2CList * fast = ((J2CList *)(hit0[2]));
        return fast;
        }
    }
    File * f = Utility_getFile(rel);
    if ((!File_exists(f))) {
        {
        J2CMap_putK(Utility_LINE_CACHE, ((const void *)((void *)(J2C_strkeep(rel)))), (void *)((void *)(J2C_ARRLIT(void *, 4, J2C_boxl((-1LL)), J2C_boxl((-1LL)), NULL, J2C_boxl(nowMs)))), J2C_K_STR);
        return NULL;
        }
    }
    int64_t m = File_lastModified(f);
    int64_t len = File_length(f);
    void * * hit = ((void * *)(J2CMap_get(Utility_LINE_CACHE, ((const void *)(rel)))));
    if (((((hit != NULL) && (J2C_unbox_l(((void *)(hit[0]))) == m)) && (J2C_unbox_l(((void *)(hit[1]))) == len)) && (hit[2] != NULL))) {
        {
        (hit[3] = J2C_boxl(nowMs));
        J2CList * cached = ((J2CList *)(hit[2]));
        return cached;
        }
    }
    J2CList * out = J2CList_new();
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(f));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                J2CList_add(out, (void *)(J2C_strkeep(line)));
            }
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return NULL;
            }
        }
    }
    J2CMap_putK(Utility_LINE_CACHE, ((const void *)((void *)(J2C_strkeep(rel)))), (void *)((void *)(J2C_ARRLIT(void *, 4, J2C_boxl(m), J2C_boxl(len), out, J2C_boxl(nowMs)))), J2C_K_STR);
    return out;
}

/* completo: 0 TODO */
const char * Utility_dacField(const char * line, const char * key) {
    Matcher * m = Pattern_matcher(Pattern_compile(J2C_concat(J2C_concat("(?<![A-Za-z])", key), ":[ \\t]*((?!\\w+:)\\S*)")), line);
    return (Matcher_find(m) ? Matcher_group(m, 1) : NULL);
}

/* completo: 0 TODO */
void Utility_dacIndexRebuild(J2CList * lines) {
    int32_t n = J2CList_size(lines);
    int32_t * chrs = J2C_NEWARR(int32_t, n);
    int32_t * anos = J2C_NEWARR(int32_t, n);
    const char * * * vals = J2C_NEWARR2(const char * *, n, 0);
    int32_t cnt = 0;
    for (int32_t li = 0; (li < n); (li++)) {
        {
        const char * line = ((const char *)(J2CList_get(lines, li)));
        Matcher * m = Pattern_matcher(Utility_CHAR_RE, Str_trim(line));
        if ((!Matcher_find(m))) {
            continue;
        }
        int32_t c = ((int32_t)(J2C_parseIntRadix((const char *)(Matcher_group(m, 1)), (int32_t)(10))));
        int32_t volatile a;
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                (a = ((int32_t)(J2C_parseIntRadix((const char *)(Utility_dacField(line, "ANO")), (int32_t)(10)))));
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                    void * e = j2c_te1;
                    (void)e;
                    continue;
                }
            }
        }
        bool dup = false;
        for (int32_t k = 0; (k < cnt); (k++)) {
            if (((chrs[k] == c) && (anos[k] == a))) {
                {
                (dup = true);
                break;
                }
            }
        }
        if (dup) {
            continue;
        }
        (chrs[cnt] = c);
        (anos[cnt] = a);
        (vals[cnt] = J2C_ARRLIT(const char *, 3, J2C_strkeep(Utility_dacField(line, "XML")), J2C_strkeep(Utility_dacField(line, "DFXML")), J2C_strkeep(Utility_dacField(line, "LIFE"))));
        (cnt++);
        }
    }
    (Utility_dacChr = chrs);
    (Utility_dacAno = anos);
    (Utility_dacVal = vals);
    (Utility_dacLen = cnt);
}

/* completo: 0 TODO */
const char * * Utility_dacEntry(int32_t chr, int32_t ano) {
    int64_t now = J2C_millis();
    if ((((now - Utility_dacChecked) > 1000LL) || (now < Utility_dacChecked))) {
        {
        (Utility_dacChecked = now);
        J2CList * lines = Utility_cachedLines("Config/Xml.dac");
        if ((lines == NULL)) {
            {
            (Utility_dacSrc = NULL);
            (Utility_dacLen = 0);
            }
        } else if ((lines != Utility_dacSrc)) {
            {
            (Utility_dacSrc = lines);
            Utility_dacIndexRebuild(lines);
            }
        }
        }
    }
    for (int32_t k = 0; (k < Utility_dacLen); (k++)) {
        if (((Utility_dacChr[k] == chr) && (Utility_dacAno[k] == ano))) {
            return Utility_dacVal[k];
        }
    }
    return NULL;
}

/* completo: 0 TODO */
const char * Utility_getAnim(int32_t chr, int32_t ano) {
    const char * * e = Utility_dacEntry(chr, ano);
    const char * v = ((e == NULL) ? NULL : e[0]);
    return (((v == NULL) || Str_isEmpty(v)) ? NULL : v);
}

/* completo: 0 TODO */
const char * Utility_getFinalAnim(int32_t chr, int32_t ano) {
    const char * * e = Utility_dacEntry(chr, ano);
    return ((e == NULL) ? NULL : e[1]);
}

/* completo: 0 TODO */
const char * Utility_getFinalLifeAnim(int32_t chr, int32_t ano) {
    const char * * e = Utility_dacEntry(chr, ano);
    return ((e == NULL) ? NULL : e[2]);
}

/* completo: 0 TODO */
bool Utility_isAirBack(int32_t i) {
    if ((i < 0)) {
        return false;
    }
    J2CList * lines = Utility_cachedLines("Config/BackShadow.dac");
    if ((lines == NULL)) {
        return false;
    }
    if ((lines != Utility_airSrc)) {
        {
        (Utility_airSrc = lines);
        int32_t n = J2CList_size(lines);
        int32_t * volatile ids = J2C_NEWARR(int32_t, n);
        int32_t volatile c = 0;
        for (int32_t li = 0; (li < n); (li++)) {
            {
            const char * line = ((const char *)(J2CList_get(lines, li)));
            if (Str_endsWith(line, "=false")) {
                {
                {
                    J2CExFrame j2c_tf1;
                    static const int32_t j2c_tc1[] = { J2C_EX_RuntimeException };
                    J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                    if (setjmp(j2c_tf1.jb) == 0) {
                        (ids[c] = ((int32_t)(J2C_parseIntRadix((const char *)(Str_sub2(line, 0, (Str_len(line) - 6))), (int32_t)(10)))));
                        (c++);
                        J2C_ex_pop(&j2c_tf1);
                    } else {
                        void *j2c_te1 = j2c_tf1.exc;
                        if (J2C_ex_is(j2c_te1, J2C_EX_RuntimeException)) {
                            void * e = j2c_te1;
                            (void)e;
                        }
                    }
                }
                }
            }
            }
        }
        (Utility_airIds = ids);
        (Utility_airCnt = c);
        }
    }
    for (int32_t k = 0; (k < Utility_airCnt); (k++)) {
        if ((Utility_airIds[k] == i)) {
            return true;
        }
    }
    return false;
}

/* completo: 0 TODO */
bool Utility_useShadow(void) {
    if (Utility_firstRead[14]) {
        return Utility_check[14];
    }
    (Utility_firstRead[14] = true);
    File * saveFile = Utility_getFile("Config/NewShadow.dac");
    if ((!File_exists(saveFile))) {
        {
        return (Utility_check[14] = false);
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_eq(line, "useShadow=true")) {
                    {
                    (Utility_check[14] = true);
                    bool j2c_return_2 = Utility_check[14];
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                } else {
                    continue;
                }
                }
            }
            bool j2c_return_3 = (Utility_check[14] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[14] = false);
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_loadPalette__0(void) {
    if (Utility_firstRead[4]) {
        return Utility_check[4];
    }
    (Utility_firstRead[4] = true);
    File * saveFile = Utility_getFile("Config/Palette.dac");
    if ((!File_exists(saveFile))) {
        {
        return (Utility_check[4] = false);
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_eq(line, "usePalette=true")) {
                    {
                    (Utility_check[4] = true);
                    bool j2c_return_2 = Utility_check[4];
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                } else {
                    continue;
                }
                }
            }
            bool j2c_return_3 = (Utility_check[4] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[4] = false);
            }
        }
    }
}

/* completo: 0 TODO */
const char * Utility_loadPalette__1(const char * str2, int32_t i, int32_t volatile i2) {
    File * saveFile = Utility_getFile("Config/Palette.dac");
    if ((!File_exists(saveFile))) {
        {
        return NULL;
        }
    }
    if ((str2 == NULL)) {
        (str2 = "");
    } else if ((!Str_isEmpty(str2))) {
        (str2 = J2C_concat(str2, "/"));
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            const char * * volatile str = J2C_NEWARR(const char *, 31);
            for (int32_t i3 = 0; (i3 < J2C_ALEN(str)); (i3++)) {
                (str[i3] = "");
            }
            const char * b = "BACK";
            const char * c = "CHAR";
            if ((i == 2)) {
                (i2 -= 1);
            }
            (str[0] = J2C_strkeep(b));
            (str[1] = J2C_strkeep(b));
            (str[2] = J2C_strkeep(b));
            (str[3] = J2C_strkeep(c));
            (str[4] = J2C_strkeep(c));
            (str[6] = J2C_strkeep(c));
            (str[7] = J2C_strkeep(c));
            if ((i == 1)) {
                (i2 -= 1);
            }
            const char * n = Utility_InttoString(2, i2);
            if ((!Utility_checkAltPalette(J2C_concat(str[i], n)))) {
                const char * j2c_return_2 = NULL;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (((!Str_isEmpty(str[i])) && (!Str_isEmpty(str2)))) {
                    {
                    if (Str_startsWith(line, J2C_concat(str[i], n))) {
                        const char * j2c_return_3 = J2C_concat(str2, Str_valueOfI((int32_t)(Str_replaceAll(Str_trim(Str_split(line, J2C_concat(J2C_concat(str[i], n), ":"))[1]), "\\s+", ""))));
                        BufferedReader_close(reader);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_3;
                    } else {
                        continue;
                    }
                    }
                }
                if (Str_eq(line, "loadPaletteOfAll=true")) {
                    const char * j2c_return_4 = "";
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_4;
                }
                }
            }
            const char * j2c_return_5 = NULL;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_5;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_checkAltPalette(const char * str) {
    File * saveFile = Utility_getFile("Config/AltPalette.dac");
    if ((!File_exists(saveFile))) {
        {
        return false;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, str)) {
                    bool j2c_return_2 = true;
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                } else {
                    continue;
                }
                }
            }
            bool j2c_return_3 = false;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
void Utility_loadGamepadConfig(void) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(Utility_getFile("Config/gamepad.cfg")));
            const char * volatile line = NULL;
            const char * volatile section = "";
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                (line = Str_trim(line));
                if ((Str_isEmpty(line) || Str_startsWith(line, "#"))) {
                    continue;
                }
                if ((Str_startsWith(line, "[") && Str_endsWith(line, "]"))) {
                    {
                    (section = Str_sub2(line, 1, (Str_len(line) - 1)));
                    continue;
                    }
                }
                const char * * p = Str_split(line, "=");
                if ((J2C_ALEN(p) != 2)) {
                    continue;
                }
                const char * key = Str_trim(p[0]);
                const char * val = Str_trim(p[1]);
                if (Str_eq(section, "LEFT_STICK")) {
                    {
                    if ((Utility_leftStick == NULL)) {
                        (Utility_leftStick = StickCfg_new());
                    }
                    if (Str_eq(key, "CENTER_X")) {
                        (Utility_leftStick->cx = ((int32_t)(((((int32_t)(J2C_parseIntRadix((const char *)(val), (int32_t)(10)))) / 2.1) * Utility_getAspectRatio()))));
                    } else if (Str_eq(key, "CENTER_Y")) {
                        (Utility_leftStick->cy = ((int32_t)(J2C_parseIntRadix((const char *)(val), (int32_t)(10)))));
                    } else if (Str_eq(key, "RADIUS")) {
                        (Utility_leftStick->radius = ((int32_t)(J2C_parseIntRadix((const char *)(val), (int32_t)(10)))));
                    } else if (Str_eq(key, "DEADZONE")) {
                        (Utility_leftStick->deadzone = ((float)(J2C_parseFloat((const char *)(val)))));
                    } else if (Str_eq(key, "ID")) {
                        (Utility_leftStick->id = ((int32_t)(J2C_parseIntRadix((const char *)(val), (int32_t)(10)))));
                    }
                    continue;
                    }
                }
                if (Str_eq(section, "DPAD")) {
                    {
                    if ((Utility_dpad == NULL)) {
                        (Utility_dpad = DpadCfg_new());
                    }
                    if (Str_eq(key, "ID")) {
                        {
                        (Utility_dpad->id = ((int32_t)(J2C_parseIntRadix((const char *)(val), (int32_t)(10)))));
                        continue;
                        }
                    }
                    const char * * xy = Str_split(val, ",");
                    int32_t dx = ((int32_t)(((((int32_t)(J2C_parseIntRadix((const char *)(xy[0]), (int32_t)(10)))) / 2.1) * Utility_getAspectRatio())));
                    int32_t dy = ((int32_t)(J2C_parseIntRadix((const char *)(xy[1]), (int32_t)(10))));
                    if (Str_eq(key, "UP")) {
                        {
                        (Utility_dpad->upX = dx);
                        (Utility_dpad->upY = dy);
                        }
                    } else if (Str_eq(key, "DOWN")) {
                        {
                        (Utility_dpad->downX = dx);
                        (Utility_dpad->downY = dy);
                        }
                    } else if (Str_eq(key, "LEFT")) {
                        {
                        (Utility_dpad->leftX = dx);
                        (Utility_dpad->leftY = dy);
                        }
                    } else if (Str_eq(key, "RIGHT")) {
                        {
                        (Utility_dpad->rightX = dx);
                        (Utility_dpad->rightY = dy);
                        }
                    } else if (Str_eq(key, "LEFTDOWN")) {
                        {
                        (Utility_dpad->ldownX = dx);
                        (Utility_dpad->downY = dy);
                        }
                    } else if (Str_eq(key, "LEFTUP")) {
                        {
                        (Utility_dpad->lupX = dx);
                        (Utility_dpad->lupY = dy);
                        }
                    } else if (Str_eq(key, "RIGHTDOWN")) {
                        {
                        (Utility_dpad->rdownX = dx);
                        (Utility_dpad->rdownY = dy);
                        }
                    } else if (Str_eq(key, "RIGHTUP")) {
                        {
                        (Utility_dpad->rupX = dx);
                        (Utility_dpad->rupY = dy);
                        }
                    }
                    continue;
                    }
                }
                ButtonCfg * volatile btn = ((ButtonCfg *)(J2CMap_get(Utility_buttons, ((const void *)(section)))));
                if ((btn == NULL)) {
                    {
                    (btn = ButtonCfg_new());
                    (btn->name = J2C_strkeep(section));
                    J2CMap_putK(Utility_buttons, ((const void *)((void *)(J2C_strkeep(section)))), (void *)((void *)(btn)), J2C_K_STR);
                    }
                }
                if (Str_eq(key, "X")) {
                    (btn->x = ((int32_t)(((((int32_t)(J2C_parseIntRadix((const char *)(val), (int32_t)(10)))) / 2.1) * Utility_getAspectRatio()))));
                } else if (Str_eq(key, "Y")) {
                    (btn->y = ((int32_t)(J2C_parseIntRadix((const char *)(val), (int32_t)(10)))));
                } else if (Str_eq(key, "ID")) {
                    (btn->id = ((int32_t)(J2C_parseIntRadix((const char *)(val), (int32_t)(10)))));
                }
                }
            }
            BufferedReader_close(br);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* completo: 0 TODO */
int32_t Utility_getAspectRatio(void) {
    GlobalWork * gw = Utility_GetGlobalWork();
    return ((gw->iScreenBaseHeight == 0) ? 1 : (gw->iScreenBaseWidth / gw->iScreenBaseHeight));
}

/* completo: 0 TODO */
void Utility_injectGamepad(KeyData * kd, GamepadInput * gp) {
    Utility_trackPanelButtons(gp);
    if (((Utility_useM || TCBManajer_bPause) || (TCBManajer_iMarkVisible == 1))) {
        {
        if ((Utility_whiteBall != NULL)) {
            WhiteBallController_step(Utility_whiteBall, Utility_GetGlobalWork(), gp, kd);
        }
        }
    } else if ((Utility_whiteBall != NULL)) {
        {
        WhiteBallController_release(Utility_whiteBall, kd);
        }
    }
}

/* PSP (sem toque): iMarkVisible == 1 e o estado em que o jogo tira os botoes do gamepad da tela (choque de poderes, cenas da luta). */
/* PSP (sem toque): iMarkVisible == 1 e o estado em que o jogo tira os botoes do gamepad da tela (choque de poderes, cenas da luta). */
/* PSP (sem toque): iMarkVisible == 1 e o estado em que o jogo tira os botoes do gamepad da tela (choque de poderes, cenas da luta). */
bool Utility_battleCursor(void) {
    return !ap_plat_has_touch() && TCBManajer_bGameStart && (TCBManajer_iMarkVisible == 1);
}

/* completo: 0 TODO */
void Utility_trackPanelButtons(GamepadInput * gp) {
    int32_t now = 0;
    if (GamepadInput_held(gp, KeyEvent_KEYCODE_BUTTON_A)) {
        (now |= 1);
    }
    if (GamepadInput_held(gp, KeyEvent_KEYCODE_BUTTON_B)) {
        (now |= 2);
    }
    if (GamepadInput_held(gp, KeyEvent_KEYCODE_BUTTON_X)) {
        (now |= 4);
    }
    if (GamepadInput_held(gp, KeyEvent_KEYCODE_BUTTON_Y)) {
        (now |= 8);
    }
    int32_t edge = (now & (~Utility_panelHeld));
    (Utility_panelHeld = now);
    if ((edge != 0)) {
        {
        (Utility_panelPend |= edge);
        (Utility_panelAge = 6);
        }
    } else if ((Utility_panelAge > 0)) {
        {
        (--Utility_panelAge);
        if ((Utility_panelAge == 0)) {
            (Utility_panelPend = 0);
        }
        }
    }
}

/* completo: 0 TODO */
bool Utility_panelHit(int32_t kind) {
    if ((Utility_panelPend == 0)) {
        return false;
    }
    int32_t m = (Utility_panelPend & ((kind == 0) ? 5 : 10));
    if ((m == 0)) {
        {
        for (TCB * t = TCBManajer_tcbHead->next; (t != NULL); (t = t->next)) {
            {
            if (((t->md == 625) && (t->_work[7] != kind))) {
                return false;
            }
            }
        }
        (m = Utility_panelPend);
        }
    }
    (Utility_panelPend &= (~(m & (-m))));
    return true;
}

/* completo: 0 TODO */
bool Utility_panelTap(void) {
    if ((Utility_panelPend == 0)) {
        return false;
    }
    (Utility_panelPend &= (Utility_panelPend - 1));
    return true;
}

/* completo: 0 TODO */
void Utility_onRealPointerUsed(void) {
    if ((Utility_whiteBall != NULL)) {
        (Utility_whiteBall->use = false);
    }
}

/* completo: 0 TODO */
void Utility_createGPoint(void) {
    if ((Utility_whiteBall == NULL)) {
        {
        (Utility_whiteBall = WhiteBallController_new());
        WhiteBallController_createTexture(Utility_whiteBall);
        }
    }
}

/* completo: 0 TODO */
int32_t Utility_mapSectionToAndroidKey(const char * name) {
    {
        const char *j2c_switch_string_1 = name;
        int32_t j2c_switch_index_1 = -1;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "A") == 0) j2c_switch_index_1 = 0;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "B") == 0) j2c_switch_index_1 = 1;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "X") == 0) j2c_switch_index_1 = 2;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "Y") == 0) j2c_switch_index_1 = 3;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "R1") == 0) j2c_switch_index_1 = 4;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "L1") == 0) j2c_switch_index_1 = 5;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "R2") == 0) j2c_switch_index_1 = 6;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "L2") == 0) j2c_switch_index_1 = 7;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "START") == 0) j2c_switch_index_1 = 8;
        if (j2c_switch_string_1 && strcmp(j2c_switch_string_1, "SELECT") == 0) j2c_switch_index_1 = 9;
        switch (j2c_switch_index_1) {
        case 0:
            return KeyEvent_KEYCODE_BUTTON_A;
        case 1:
            return KeyEvent_KEYCODE_BUTTON_B;
        case 2:
            return KeyEvent_KEYCODE_BUTTON_X;
        case 3:
            return KeyEvent_KEYCODE_BUTTON_Y;
        case 4:
            return KeyEvent_KEYCODE_BUTTON_R1;
        case 5:
            return KeyEvent_KEYCODE_BUTTON_L1;
        case 6:
            return KeyEvent_KEYCODE_BUTTON_R2;
        case 7:
            return KeyEvent_KEYCODE_BUTTON_L2;
        case 8:
            return KeyEvent_KEYCODE_BUTTON_START;
        case 9:
            return KeyEvent_KEYCODE_BUTTON_SELECT;
        }
    }
    return (-1);
}

/* completo: 0 TODO */
int32_t * Utility_setZoomIn(void) {
    if ((Utility_ZoomIn != NULL)) {
        return Utility_ZoomIn;
    }
    File * saveFile = Utility_getFile("Config/CameraZoom.dac");
    if ((!File_exists(saveFile))) {
        {
        (Utility_ZoomIn = J2C_ARRLIT(int32_t, 6, 0, 0, 0, 100, 100, 100));
        return Utility_ZoomIn;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            int32_t volatile i2 = 0;
            bool volatile z = false;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (((i2 == 0) && (!Str_eq(line, "useCustomZoom=true")))) {
                    break;
                } else if ((i2 != 1)) {
                    (i2++);
                }
                if (Str_startsWith(line, "ZoomIn")) {
                    {
                    (z = true);
                    continue;
                    }
                } else if ((!z)) {
                    continue;
                }
                const char * * stringArray = Str_split(line, "\\|");
                int32_t * volatile intArray = J2C_NEWARR(int32_t, J2C_ALEN(stringArray));
                for (int32_t i3 = 0; (i3 < J2C_ALEN(stringArray)); (i3++)) {
                    {
                    (intArray[i3] = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(stringArray[i3]), "\\s+", "")), (int32_t)(10)))));
                    }
                }
                (Utility_ZoomIn = intArray);
                int32_t * j2c_return_2 = Utility_ZoomIn;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            (Utility_ZoomIn = J2C_ARRLIT(int32_t, 6, 0, 0, 0, 100, 100, 100));
            int32_t * j2c_return_3 = Utility_ZoomIn;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                (Utility_ZoomIn = J2C_ARRLIT(int32_t, 6, 0, 0, 0, 100, 100, 100));
                return Utility_ZoomIn;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t * Utility_setZoomOut(void) {
    if ((Utility_ZoomOut != NULL)) {
        return Utility_ZoomOut;
    }
    File * saveFile = Utility_getFile("Config/CameraZoom.dac");
    if ((!File_exists(saveFile))) {
        {
        (Utility_ZoomOut = J2C_ARRLIT(int32_t, 6, 0, 0, 0, 90, 90, 90));
        return Utility_ZoomOut;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            int32_t volatile i2 = 0;
            bool volatile z = false;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (((i2 == 0) && (!Str_eq(line, "useCustomZoom=true")))) {
                    break;
                } else if ((i2 != 1)) {
                    (i2++);
                }
                if (Str_startsWith(line, "ZoomOut")) {
                    {
                    (z = true);
                    continue;
                    }
                } else if ((!z)) {
                    continue;
                }
                const char * * stringArray = Str_split(line, "\\|");
                int32_t * volatile intArray = J2C_NEWARR(int32_t, J2C_ALEN(stringArray));
                for (int32_t i3 = 0; (i3 < J2C_ALEN(stringArray)); (i3++)) {
                    {
                    (intArray[i3] = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(stringArray[i3]), "\\s+", "")), (int32_t)(10)))));
                    }
                }
                (Utility_ZoomOut = intArray);
                int32_t * j2c_return_2 = Utility_ZoomOut;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            (Utility_ZoomOut = J2C_ARRLIT(int32_t, 6, 0, 0, 0, 90, 90, 90));
            int32_t * j2c_return_3 = Utility_ZoomIn;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                (Utility_ZoomOut = J2C_ARRLIT(int32_t, 6, 0, 0, 0, 90, 90, 90));
                return Utility_ZoomOut;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t * Utility_getGdtBGM(int32_t i) {
    File * saveFile = Utility_getFile("Config/BattleBgm.dac");
    if ((!File_exists(saveFile))) {
        {
        return J2C_ARRLIT(int32_t, 2, 3, 1);
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            int32_t volatile i2 = (-1);
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (((Str_startsWith(line, "Final") || Str_startsWith(line, "useBattleBGM")) || (i < 0))) {
                    continue;
                }
                (i2++);
                if ((i != i2)) {
                    continue;
                }
                const char * * stringArray = Str_split(line, "=");
                int32_t * volatile intArray = J2C_NEWARR(int32_t, J2C_ALEN(stringArray));
                for (int32_t i3 = 0; (i3 < J2C_ALEN(stringArray)); (i3++)) {
                    {
                    (intArray[i3] = ((int32_t)(J2C_parseIntRadix((const char *)(Str_replaceAll(Str_trim(stringArray[i3]), "\\s+", "")), (int32_t)(10)))));
                    }
                }
                int32_t * j2c_return_2 = intArray;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            int32_t * j2c_return_3 = J2C_ARRLIT(int32_t, 2, 3, 1);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return J2C_ARRLIT(int32_t, 2, 3, 1);
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_HideGamepad(void) {
    if (Utility_firstRead[13]) {
        return Utility_check[13];
    }
    (Utility_firstRead[13] = true);
    File * saveFile = Utility_getFile("Config/HideGamepad.ini");
    if ((!File_exists(saveFile))) {
        {
        return (Utility_check[13] = false);
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                (Utility_check[13] = Str_eq(line, "HideGamepad=true"));
                bool j2c_return_2 = Utility_check[13];
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            bool j2c_return_3 = (Utility_check[13] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[13] = false);
            }
        }
    }
}

int32_t * Utility_getFinalGdtBGM(void) {
    File * saveFile = Utility_getFile("Config/BattleBgm.dac");
    if ((!File_exists(saveFile))) {
        {
        return J2C_ARRLIT(int32_t, 2, 3, 1);
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (Str_startsWith(line, "Final:")) {
                {
                const char * * stringArray = Str_split(Str_sub(line, "Final:"), "=");
                int32_t * intArray = J2C_NEWARR(int32_t, J2C_ALEN(stringArray));
                for (int32_t i = 0; (i < J2C_ALEN(stringArray)); (i++)) {
                    {
                    (intArray[i] = ((int32_t)(strtol((const char *)(J2C_TODO("String.replaceAll")), NULL, (int)(10)))));
                    }
                }
                int32_t * j2c_return_1 = intArray;
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            }
            }
        }
        int32_t * j2c_return_2 = J2C_ARRLIT(int32_t, 2, 3, 1);
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
int32_t Utility_getGdtBGMSize(void) {
    File * saveFile = Utility_getFile("Config/BattleBgm.dac");
    if ((!File_exists(saveFile))) {
        {
        return 7;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            int32_t volatile i = 0;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, "useBattleBGM")) {
                    continue;
                }
                (i++);
                }
            }
            int32_t j2c_return_2 = i;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return 7;
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_useCutout(void) {
    File * saveFile = Utility_getFile("Config/Cutout.dac");
    if ((!File_exists(saveFile))) {
        {
        Utility_createFileIfNotExists(saveFile, "", "useCutout=true");
        return true;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                bool j2c_return_2 = Str_eq(line, "useCutout=true");
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            bool j2c_return_3 = true;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return true;
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_useNewGdtBGM(void) {
    if (Utility_firstRead[11]) {
        return Utility_check[11];
    }
    (Utility_firstRead[11] = true);
    File * saveFile = Utility_getFile("Config/BattleBgm.dac");
    if ((!File_exists(saveFile))) {
        {
        return (Utility_check[11] = false);
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                (Utility_check[11] = Str_eq(line, "useBattleBGM=true"));
                bool j2c_return_2 = Utility_check[11];
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            bool j2c_return_3 = (Utility_check[11] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[11] = false);
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_useStory(void) {
    if (Utility_firstRead[9]) {
        return Utility_check[9];
    }
    (Utility_firstRead[9] = true);
    File * saveFile = Utility_getFile("Config/StoryMode.ini");
    if ((!File_exists(saveFile))) {
        {
        return (Utility_check[9] = false);
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                (Utility_check[9] = Str_eq(line, "UseStory=true"));
                bool j2c_return_2 = Utility_check[9];
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            bool j2c_return_3 = (Utility_check[9] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[9] = false);
            }
        }
    }
}

int32_t Utility_storyTextPadding(int32_t i) {
    int32_t * defaultPadding = J2C_ARRLIT(int32_t, 4, 40, 60, 40, 60);
    File * saveFile = Utility_getFile("Config/StoryMode.ini");
    if ((!File_exists(saveFile))) {
        {
        return defaultPadding[i];
        }
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if ((!Str_startsWith(line, "textpadding="))) {
                continue;
            }
            const char * * values = Str_split(Str_sub(line, "textpadding="), ",");
            if ((((i >= 0) && (i < J2C_ALEN(values))) && Utility_isNumber(J2C_TODO("String.replaceAll")))) {
                {
                int32_t j2c_return_1 = ((int32_t)(strtol((const char *)(J2C_TODO("String.replaceAll")), NULL, (int)(10))));
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            } else {
                {
                int32_t j2c_return_2 = defaultPadding[i];
                BufferedReader_close(reader);
                return j2c_return_2;
                }
            }
            }
        }
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
    return defaultPadding[i];
}

/* completo: 0 TODO */
bool Utility_backScroll(void) {
    if (Utility_firstRead[10]) {
        return Utility_check[10];
    }
    (Utility_firstRead[10] = true);
    File * saveFile = Utility_getFile("Config/BackScroll.sav");
    if ((!File_exists(saveFile))) {
        {
        return (Utility_check[10] = true);
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                (Utility_check[10] = Str_eq(line, "BackScroll=true"));
                bool j2c_return_2 = Utility_check[10];
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            bool j2c_return_3 = (Utility_check[10] = true);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[10] = true);
            }
        }
    }
}

/* completo: 0 TODO */
void Utility_Base64toFile(File * file, const char * str) {
    if (File_exists(file)) {
        return;
    }
    int8_t * dados = Base64_decode(str, 0, NULL);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        FileOutputStream * fos = FileOutputStream_new(file);
        OutputStream_writeArray(((OutputStream *)(fos)), dados);
        FileOutputStream_close(fos);
    }
}

/* completo: 0 TODO */
void Utility_createFileIfNotExists(File * folder, const char * fileName, const char * content) {
    File * file = File_new2(folder, fileName);
    if ((!File_exists(file))) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                FileOutputStream * fos = FileOutputStream_new(file);
                OutputStream_writeArray(((OutputStream *)(fos)), Str_getBytes(content));
                OutputStream_flush(((OutputStream *)(fos)));
                FileOutputStream_close(fos);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                }
            }
        }
        }
    }
}

/* completo: 0 TODO */
File * Utility_getFolder(const char * str) {
    File * folder = AndroidData_getFile(Utility_activ, str);
    if ((!File_exists(folder))) {
        File_mkdirs(folder);
    }
    return folder;
}

/* completo: 0 TODO */
File * Utility_getFile(const char * str) {
    File * file = AndroidData_getFile(Utility_activ, str);
    return file;
}

/* completo: 0 TODO */
bool Utility_m_check(const char * str) {
    if ((str == NULL)) {
        return false;
    }
    if ((Utility_cards == (-1))) {
        (Utility_cards = Utility_checkCountFiles("card", 11));
    }
    if ((Utility_backs == (-1))) {
        (Utility_backs = Utility_checkCountFiles("back", 10));
    }
    const char * numPart = Str_replaceAll(str, "[^0-9]", "");
    if ((!Str_isEmpty(numPart))) {
        {
        int32_t volatile i;
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                (i = ((int32_t)(J2C_parseIntRadix((const char *)(numPart), (int32_t)(10)))));
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                    void * e = j2c_te1;
                    (void)e;
                    return false;
                }
            }
        }
        if (Str_startsWith(str, "char")) {
            return (touhouflowerstap_totalchars >= (i + 1));
        } else if (Str_startsWith(str, "card")) {
            return (Utility_cards >= (i + 1));
        } else if (Str_startsWith(str, "back")) {
            return (Utility_backs >= (i + 1));
        }
        }
    }
    return true;
}

/* parcial: 3 TODO */
bool Utility_checkVersion(const char * str) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    PackageInfo * info = J2C_TODO("metodo de objeto sem tipo", "getPackageInfo");
    const char * versionName = J2C_TODO("campo de objeto externo", "PackageInfo.versionName");
    return Str_eq(str, versionName);
}

/* completo: 0 TODO */
bool Utility_checkCountPac(int32_t i, int32_t i2) {
    return (i == i2);
}

/* completo: 0 TODO */
bool Utility_compareBinary(int8_t * data1, int8_t * data2) {
    if (((data1 == NULL) || (data2 == NULL))) {
        return false;
    }
    if ((J2C_ALEN(data1) != J2C_ALEN(data2))) {
        return false;
    }
    for (int32_t i = 0; (i < J2C_ALEN(data1)); (i++)) {
        {
        if ((data1[i] != data2[i])) {
            return false;
        }
        }
    }
    return true;
}

/* parcial: 4 TODO */
bool Utility_compareBinaryMD5(int8_t * data1, int8_t * data2) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            MessageDigest * md = J2C_TODO("metodo de objeto sem tipo", "getInstance");
            int8_t * hash1 = J2C_TODO("metodo de objeto externo", "MessageDigest.digest");
            int8_t * hash2 = J2C_TODO("metodo de objeto externo", "MessageDigest.digest");
            if ((J2C_ALEN(hash1) != J2C_ALEN(hash2))) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            for (int32_t i = 0; (i < J2C_ALEN(hash1)); (i++)) {
                {
                if ((hash1[i] != hash2[i])) {
                    bool j2c_return_3 = false;
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_3;
                }
                }
            }
            bool j2c_return_4 = true;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_fileExists(const char * str) {
    return File_exists(AndroidData_getFile(Utility_activ, str));
}

/* completo: 0 TODO */
FileInputStream * Utility_getFileIn__0(const char * str) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            FileInputStream * j2c_return_2 = FileInputStream_new(AndroidData_getFile(Utility_activ, str));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
FileInputStream * Utility_getFileIn__1(File * file) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            FileInputStream * j2c_return_2 = FileInputStream_new(file);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
File * * Utility_listDataFiles(Context * context) {
    File * dir = AndroidData_getFile(context, "");
    File * * own = ((dir == NULL) ? NULL : File_listFiles(dir));
    if ((ModLoader_dir == NULL)) {
        return own;
    }
    File * * base = File_listFiles(AndroidData_getBaseFile(context, ""));
    if ((base == NULL)) {
        return own;
    }
    if ((own == NULL)) {
        return base;
    }
    J2CList * all = J2CList_new();
    for (int32_t i = 0; (i < J2C_ALEN(own)); (i++)) {
        J2CList_add(all, (void *)(own[i]));
    }
    for (int32_t i = 0; (i < J2C_ALEN(base)); (i++)) {
        {
        bool dup = false;
        for (int32_t j = 0; (j < J2C_ALEN(own)); (j++)) {
            {
            if (Str_eq(File_getName(own[j]), File_getName(base[i]))) {
                {
                (dup = true);
                break;
                }
            }
            }
        }
        if ((!dup)) {
            J2CList_add(all, (void *)(base[i]));
        }
        }
    }
    File * * out = J2C_NEWARR(File *, J2CList_size(all));
    for (int32_t i = 0; (i < J2C_ALEN(out)); (i++)) {
        (out[i] = ((File *)(J2CList_get(all, i))));
    }
    return out;
}

/* completo: 0 TODO */
int32_t Utility_checkCountFiles(const char * str, int32_t i) {
    int32_t count = 0;
    File * dir = AndroidData_getFile(Utility_activ, "");
    if (((dir != NULL) && File_isDirectory(dir))) {
        {
        File * * files = Utility_listDataFiles(Utility_activ);
        if ((files != NULL)) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * file = files[j2c_iNone];
                {
                if ((Str_startsWith(File_getName(file), str) && (Str_len(File_getName(file)) == i))) {
                    {
                    (count++);
                    }
                }
                }
            }
            }
        }
        }
    }
    return count;
}

/* completo: 0 TODO */
int32_t Utility_firstSE(int32_t i) {
    File * dir = AndroidData_getFile(Utility_activ, "");
    if (((dir != NULL) && File_isDirectory(dir))) {
        {
        File * * files = Utility_listDataFiles(Utility_activ);
        if ((files != NULL)) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * file = files[j2c_iNone];
                {
                if ((Str_startsWith(File_getName(file), "se_") && (Str_len(Str_split(Str_split(File_getName(file), "se_")[1], "\\.")[0]) == i))) {
                    {
                    {
                        J2CExFrame j2c_tf1;
                        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
                        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                        if (setjmp(j2c_tf1.jb) == 0) {
                            int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(Str_split(Str_split(File_getName(file), "se_")[1], "\\.")[0]), (int32_t)(10))));
                            J2C_ex_pop(&j2c_tf1);
                            return j2c_return_2;
                            J2C_ex_pop(&j2c_tf1);
                        } else {
                            void *j2c_te1 = j2c_tf1.exc;
                            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                                void * e = j2c_te1;
                                (void)e;
                                return (-1);
                            }
                        }
                    }
                    }
                }
                }
            }
            }
        }
        }
    }
    return (-1);
}

/* completo: 0 TODO */
int32_t Utility_countSE(int32_t i) {
    int32_t count = 0;
    File * dir = AndroidData_getFile(Utility_activ, "");
    if (((dir != NULL) && File_isDirectory(dir))) {
        {
        File * * files = Utility_listDataFiles(Utility_activ);
        if ((files != NULL)) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * file = files[j2c_iNone];
                {
                if ((Str_startsWith(File_getName(file), "se_") && (Str_len(Str_split(Str_split(File_getName(file), "se_")[1], "\\.")[0]) > 3))) {
                    {
                    (count++);
                    }
                }
                }
            }
            }
        }
        }
    }
    return count;
}

/* completo: 0 TODO */
int32_t Utility_InitSENumber(void) {
    int32_t volatile min = Integer_MAX_VALUE;
    File * dir = AndroidData_getFile(Utility_activ, "");
    if (((dir != NULL) && File_isDirectory(dir))) {
        {
        File * * files = Utility_listDataFiles(Utility_activ);
        if ((files != NULL)) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * file = files[j2c_iNone];
                {
                const char * name = File_getName(file);
                if (Str_startsWith(name, "se_")) {
                    {
                    {
                        J2CExFrame j2c_tf1;
                        static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
                        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                        if (setjmp(j2c_tf1.jb) == 0) {
                            const char * numberPart = Str_trim(Str_split(Str_split(name, "se_")[1], "\\.")[0]);
                            int32_t value = ((int32_t)(J2C_parseIntRadix((const char *)(numberPart), (int32_t)(10))));
                            if ((value < min)) {
                                {
                                (min = value);
                                }
                            }
                            J2C_ex_pop(&j2c_tf1);
                        } else {
                            void *j2c_te1 = j2c_tf1.exc;
                            if (J2C_ex_is(j2c_te1, J2C_EX_NumberFormatException)) {
                                void * ignored = j2c_te1;
                                (void)ignored;
                            }
                        }
                    }
                    }
                }
                }
            }
            }
        }
        }
    }
    return ((min == Integer_MAX_VALUE) ? 0 : min);
}

/* completo: 0 TODO */
int32_t Utility_loadCharUnlockedState__0(int32_t i) {
    File * saveFile = Utility_getFile("Config/CharUnlocked.sav");
    if ((!File_exists(saveFile))) {
        {
        return 0;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                const char * * parts = Str_split(line, ":");
                if ((J2C_ALEN(parts) < 2)) {
                    continue;
                }
                int32_t charID = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(parts[(J2C_ALEN(parts) - 2)])), (int32_t)(10))));
                int32_t unlocked = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(parts[(J2C_ALEN(parts) - 1)])), (int32_t)(10))));
                if (((charID == i) && (unlocked == 1))) {
                    {
                    int32_t j2c_return_2 = 1;
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            int32_t j2c_return_3 = 0;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_loadCharUnlockedState__1(const char * i) {
    File * saveFile = Utility_getFile("Config/CharUnlocked.sav");
    if ((!File_exists(saveFile))) {
        {
        return false;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_eq(line, i)) {
                    {
                    bool j2c_return_2 = true;
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                } else if ((Str_contains(line, i) && (!Str_contains(line, "//")))) {
                    {
                    bool j2c_return_3 = true;
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_3;
                    }
                }
                }
            }
            bool j2c_return_4 = false;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
void Utility_saveCharUnlockedState(int32_t i, int32_t i2, const char * str, bool z) {
    File * saveFile = Utility_getFile("Config/CharUnlocked.sav");
    if ((File_exists(saveFile) && (z || Utility_loadCharUnlockedState__1("ALL")))) {
        return;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(saveFile, true));
            if (Utility_loadCharUnlockedState__1("//ALL")) {
                BufferedWriter_newLine(writer);
            }
            if ((i2 == 0)) {
                {
                BufferedWriter_write(writer, J2C_concat(str, Str_valueOfI((int32_t)(i))));
                }
            } else if ((i2 == 1)) {
                {
                BufferedWriter_write(writer, J2C_concat(J2C_concat(str, Str_valueOfI((int32_t)(i))), ":1"));
                }
            }
            BufferedWriter_newLine(writer);
            if ((i2 == 0)) {
                {
                Utility_reorderZChars();
                Utility_reorderZChars();
                }
            }
            BufferedWriter_close(writer);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* completo: 0 TODO */
void Utility_reorderZChars(void) {
    File * file = Utility_getFile("Config/CharUnlocked.sav");
    if ((!File_exists(file))) {
        return;
    }
    J2CList * linhasFixas = J2CList_new();
    J2CList * zchars = J2CList_new();
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(file));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                (line = Str_trim(line));
                if (Str_startsWith(line, "ZCHAR:")) {
                    {
                    {
                        J2CExFrame j2c_tf2;
                        static const int32_t j2c_tc2[] = { J2C_EX_NumberFormatException };
                        J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                        if (setjmp(j2c_tf2.jb) == 0) {
                            int32_t valor = ((int32_t)(J2C_parseIntRadix((const char *)(Str_sub(line, 6)), (int32_t)(10))));
                            J2CList_add(zchars, J2C_box(valor));
                            J2C_ex_pop(&j2c_tf2);
                        } else {
                            void *j2c_te2 = j2c_tf2.exc;
                            if (J2C_ex_is(j2c_te2, J2C_EX_NumberFormatException)) {
                                void * ignored = j2c_te2;
                                (void)ignored;
                            }
                        }
                    }
                    }
                } else {
                    {
                    J2CList_add(linhasFixas, (void *)(J2C_strkeep(line)));
                    }
                }
                }
            }
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return;
            }
        }
    }
    J2CList_sortCmp(zchars, NULL, (void *)NULL, J2C_K_INT);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_new(file));
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(linhasFixas); j2c_iNone++) {
            const char * l = (const char *)J2CList_get(linhasFixas, j2c_iNone);
            {
            if ((!Str_isEmpty(l))) {
                {
                BufferedWriter_write(writer, l);
                BufferedWriter_newLine(writer);
                }
            }
            }
        }
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(zchars); j2c_iNone++) {
            int32_t z = (int32_t)J2CList_get(zchars, j2c_iNone);
            {
            BufferedWriter_write(writer, J2C_concat("ZCHAR:", Str_valueOfI((int32_t)(z))));
            BufferedWriter_newLine(writer);
            }
        }
        BufferedWriter_close(writer);
    }
}

/* completo: 0 TODO */
int32_t Utility_loadCardUnlockedState(int32_t i) {
    File * saveFile = Utility_getFile("Config/CardUnlocked.sav");
    if ((!File_exists(saveFile))) {
        {
        return 0;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                const char * str = Str_split(line, ":")[2];
                bool z = (((str != NULL) && (!Str_isEmpty(str))) && Utility_isNumber(str));
                int32_t i2 = (z ? ((int32_t)(J2C_parseIntRadix((const char *)(str), (int32_t)(10)))) : 0);
                if ((((Str_startsWith(line, "ZCARD:") && Str_contains(line, J2C_concat(Str_valueOfI((int32_t)(i)), ":"))) && (i2 > 0)) && (i2 <= 11))) {
                    {
                    int32_t j2c_return_2 = i2;
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            int32_t j2c_return_3 = 0;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
void Utility_saveCardUnlockedState(int32_t i, int32_t i2, const char * str) {
    File * saveFile = Utility_getFile("Config/CardUnlocked.sav");
    const char * prefix = J2C_concat(J2C_concat(str, Str_valueOfI((int32_t)(i))), ":");
    J2CList * z = Utility_replaceLine(saveFile, prefix, J2C_concat(prefix, Str_valueOfI((int32_t)(i2))));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(saveFile, false));
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(z); j2c_iNone++) {
            const char * line = (const char *)J2CList_get(z, j2c_iNone);
            {
            BufferedWriter_write(writer, line);
            BufferedWriter_newLine(writer);
            }
        }
        BufferedWriter_close(writer);
    }
}

/* completo: 0 TODO */
J2CList * Utility_replaceLine(File * file, const char * prefix, const char * str) {
    J2CList * lines = J2CList_new();
    bool volatile found = false;
    if (File_exists(file)) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(file));
                const char * volatile line = NULL;
                while (((line = BufferedReader_readLine(reader)) != NULL)) {
                    {
                    if (Str_startsWith(line, prefix)) {
                        {
                        J2CList_add(lines, (void *)(J2C_strkeep(str)));
                        (found = true);
                        }
                    } else {
                        {
                        J2CList_add(lines, (void *)(J2C_strkeep(line)));
                        }
                    }
                    }
                }
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                }
            }
        }
        }
    }
    if ((!found)) {
        {
        J2CList_add(lines, (void *)(J2C_strkeep(str)));
        }
    }
    return lines;
}

/* completo: 0 TODO */
bool Utility_isNumber(const char * str) {
    return ((str != NULL) && Str_matches(str, "\\d+"));
}

/* completo: 0 TODO */
void Utility_saveOnlineChar(int32_t id, const char * str, const char * str2) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Utility_writeLineById(Utility_getFile("Store/CharDescription.txt"), id, str);
            Utility_writeLineById(Utility_getFile("Store/CharValues.txt"), id, Str_trim(str2));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* completo: 0 TODO */
void Utility_writeLineById(File * file, int32_t id, const char * value) {
    J2CList * lines = J2CList_new();
    if (File_exists(file)) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        {
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(file));
            const char * line = NULL;
            while (((line = BufferedReader_readLine(br)) != NULL)) {
                {
                J2CList_add(lines, (void *)(J2C_strkeep(line)));
                }
            }
            BufferedReader_close(br);
        }
        }
    }
    while ((J2CList_size(lines) <= id)) {
        {
        J2CList_add(lines, (void *)(""));
        }
    }
    J2CList_set(lines, id, (void *)((void *)(J2C_strkeep(value))));
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        BufferedWriter * bw = BufferedWriter_newFileWriter(FileWriter_newAppend(file, false));
        for (int32_t i = 0; (i < J2CList_size(lines)); (i++)) {
            {
            BufferedWriter_write(bw, ((const char *)(J2CList_get(lines, i))));
            if ((i < (J2CList_size(lines) - 1))) {
                {
                BufferedWriter_newLine(bw);
                }
            }
            }
        }
        BufferedWriter_close(bw);
    }
}

/* completo: 0 TODO */
bool Utility_Dump(void) {
    File * saveFile = Utility_getFile("Config/Dump.sav");
    if ((!File_exists(saveFile))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        {
            BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(saveFile, true));
            BufferedWriter_write(writer, "Dump=false");
            BufferedWriter_close(writer);
        }
        return false;
        }
    } else {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
                const char * volatile line = NULL;
                while (((line = BufferedReader_readLine(reader)) != NULL)) {
                    {
                    if (Str_eq(line, "Dump=true")) {
                        {
                        bool j2c_return_2 = true;
                        BufferedReader_close(reader);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_2;
                        }
                    }
                    }
                }
                bool j2c_return_3 = false;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    return false;
                }
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool Utility_OldLoading(void) {
    File * saveFile = Utility_getFile("Config/Loading.sav");
    if ((!File_exists(saveFile))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        {
            BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(saveFile, true));
            BufferedWriter_write(writer, "OldLoading=false\nAnimatedLoading=true|loading.gif");
            BufferedWriter_close(writer);
        }
        return false;
        }
    } else {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
                const char * volatile line = NULL;
                while (((line = BufferedReader_readLine(reader)) != NULL)) {
                    {
                    if (Str_eq(line, "OldLoading=true")) {
                        {
                        bool j2c_return_2 = true;
                        BufferedReader_close(reader);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_2;
                        }
                    }
                    }
                }
                bool j2c_return_3 = false;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    return false;
                }
            }
        }
        }
    }
}

/* completo: 0 TODO */
int8_t * Utility_readLoadingFile(Context * context, const char * name) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * f = File_new2(AndroidData_getFile(context, ""), name);
            if ((File_exists(f) && File_isFile(f))) {
                {
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = {  };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 0);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        FileInputStream * in = FileInputStream_new(f);
                        int8_t * j2c_return_3 = Utility_getBytes(in);
                        FileInputStream_close(in);
                        J2C_ex_pop(&j2c_tf2);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_3;
                        FileInputStream_close(in);
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
    {
        J2CExFrame j2c_tf4;
        static const int32_t j2c_tc4[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf4, j2c_tc4, 1);
        if (setjmp(j2c_tf4.jb) == 0) {
            int8_t * j2c_return_5 = Utility_readDataRaw(context, name);
            J2C_ex_pop(&j2c_tf4);
            return j2c_return_5;
            J2C_ex_pop(&j2c_tf4);
        } else {
            void *j2c_te4 = j2c_tf4.exc;
            if (J2C_ex_is(j2c_te4, J2C_EX_Exception)) {
                void * e = j2c_te4;
                (void)e;
                return NULL;
            }
        }
    }
}

const char * Utility_AnimatedLoading(void) {
    File * saveFile = Utility_getFile("Config/Loading.sav");
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (Str_startsWith(line, "AnimatedLoading=true|")) {
                {
                const char * j2c_return_1 = Str_trim(Str_sub(line, "AnimatedLoading=true|"));
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            }
            }
        }
        const char * j2c_return_2 = "";
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
bool Utility_useZeni(void) {
    if (Utility_firstRead[8]) {
        return Utility_check[8];
    }
    (Utility_firstRead[8] = true);
    File * saveFile = Utility_getFile("Config/Zeni.sav");
    if ((!File_exists(saveFile))) {
        {
        Utility_saveZeni(0);
        return (Utility_check[8] = true);
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                (Utility_check[8] = Str_eq(line, "UseZeni=true"));
                bool j2c_return_2 = Utility_check[8];
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            bool j2c_return_3 = (Utility_check[8] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[8] = false);
            }
        }
    }
}

/* completo: 0 TODO */
void Utility_loadZeni(void) {
    File * saveFile = Utility_getFile("Config/Zeni.sav");
    if ((!File_exists(saveFile))) {
        {
        Utility_saveZeni(0);
        return;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, "Zenis:")) {
                    {
                    (TCBManajer_Zeni = ((float)(J2C_parseFloat((const char *)(Str_trim(Str_sub(line, 6)))))));
                    }
                }
                }
            }
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* completo: 0 TODO */
void Utility_saveZeni(double i) {
    File * saveFile = Utility_getFile("Config/Zeni.sav");
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(saveFile, false));
        if ((i == 0)) {
            {
            BufferedWriter_write(writer, "UseZeni=true\n");
            BufferedWriter_write(writer, J2C_concat("Zenis: ", Str_valueOfD((double)(i))));
            }
        } else {
            {
            BufferedWriter_write(writer, J2C_concat(J2C_concat("UseZeni=", Str_valueOfB((bool)(Utility_check[8]))), "\n"));
            BufferedWriter_write(writer, J2C_concat("Zenis: ", Str_valueOfD((double)(i))));
            }
        }
        BufferedWriter_close(writer);
    }
}

/* completo: 0 TODO */
bool Utility_CheckCharUnlByZeni(const char * str) {
    File * saveFile = Utility_getFile("Config/CharUnlocked.sav");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_eq(line, str)) {
                    bool j2c_return_2 = true;
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                }
                }
            }
            bool j2c_return_3 = false;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return false;
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_useTitleSound(void) {
    if (Utility_firstRead[7]) {
        return Utility_check[7];
    }
    (Utility_firstRead[7] = true);
    File * saveFile = Utility_getFile("Config/TitleSound.sav");
    if ((!File_exists(saveFile))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        {
            BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(saveFile, true));
            BufferedWriter_write(writer, "TitleSound=true");
            BufferedWriter_close(writer);
        }
        return (Utility_check[7] = true);
        }
    } else {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
                const char * volatile line = NULL;
                while (((line = BufferedReader_readLine(reader)) != NULL)) {
                    {
                    if (Str_eq(line, "TitleSound=true")) {
                        {
                        (Utility_check[7] = true);
                        bool j2c_return_2 = (Utility_check[7] = true);
                        BufferedReader_close(reader);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_2;
                        }
                    }
                    }
                }
                bool j2c_return_3 = (Utility_check[7] = false);
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    return (Utility_check[7] = false);
                }
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool Utility_DebugMode(void) {
    File * saveFile = Utility_getFile("Config/DebugMode.sav");
    if ((!File_exists(saveFile))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        {
            BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(saveFile, true));
            BufferedWriter_write(writer, "DebugMode=false");
            BufferedWriter_write(writer, "\nDebugMode2=false");
            BufferedWriter_write(writer, "\nShowCase=false");
            BufferedWriter_write(writer, "\nShowTouchPos=false");
            BufferedWriter_close(writer);
        }
        return false;
        }
    } else {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
                const char * volatile line = NULL;
                while (((line = BufferedReader_readLine(reader)) != NULL)) {
                    {
                    if (Str_eq(line, "DebugMode=true")) {
                        {
                        bool j2c_return_2 = true;
                        BufferedReader_close(reader);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_2;
                        }
                    }
                    }
                }
                bool j2c_return_3 = false;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    return false;
                }
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool Utility_DebugMode2(void) {
    if (Utility_firstRead[5]) {
        return Utility_check[5];
    }
    (Utility_firstRead[5] = true);
    File * saveFile = Utility_getFile("Config/DebugMode.sav");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_eq(line, "DebugMode2=true")) {
                    {
                    (Utility_check[5] = true);
                    (VideoLog_DEBUG = true);
                    bool j2c_return_2 = (Utility_check[5] = true);
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            bool j2c_return_3 = (Utility_check[5] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[5] = false);
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_DebugProfile(void) {
    if (Utility_firstRead[16]) {
        return Utility_check[16];
    }
    (Utility_firstRead[16] = true);
    File * saveFile = Utility_getFile("Config/DebugMode.sav");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_eq(line, "Profile=true")) {
                    {
                    (Utility_check[16] = true);
                    bool j2c_return_2 = (Utility_check[16] = true);
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            bool j2c_return_3 = (Utility_check[16] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[16] = false);
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_ShowCase(void) {
    if (Utility_firstRead[0]) {
        return Utility_check[0];
    }
    (Utility_firstRead[0] = true);
    File * saveFile = Utility_getFile("Config/DebugMode.sav");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_eq(line, "ShowCase=true")) {
                    {
                    (Utility_check[0] = true);
                    bool j2c_return_2 = (Utility_check[0] = true);
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            bool j2c_return_3 = (Utility_check[0] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[0] = false);
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_ShowTouchPos(void) {
    if (Utility_firstRead[12]) {
        return Utility_check[12];
    }
    (Utility_firstRead[12] = true);
    File * saveFile = Utility_getFile("Config/DebugMode.sav");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_eq(line, "ShowTouchPos=true")) {
                    {
                    (Utility_check[12] = true);
                    bool j2c_return_2 = (Utility_check[12] = true);
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            bool j2c_return_3 = (Utility_check[12] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[12] = false);
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_ZipMode(void) {
    if (Utility_firstRead[1]) {
        return Utility_check[1];
    }
    (Utility_firstRead[1] = true);
    File * saveFile = Utility_getFile("Config/ZipMode.sav");
    if ((!File_exists(saveFile))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        {
            BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(saveFile, true));
            BufferedWriter_write(writer, "ZipMode=false");
            BufferedWriter_write(writer, "\nZipMode=false");
            BufferedWriter_close(writer);
        }
        return (Utility_check[1] = false);
        }
    } else {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
                const char * volatile line = NULL;
                while (((line = BufferedReader_readLine(reader)) != NULL)) {
                    {
                    if (Str_eq(line, "ZipMode=true")) {
                        {
                        (Utility_check[1] = true);
                        bool j2c_return_2 = (Utility_check[1] = true);
                        BufferedReader_close(reader);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_2;
                        }
                    }
                    }
                }
                bool j2c_return_3 = (Utility_check[1] = false);
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    return (Utility_check[1] = false);
                }
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool Utility_UseIconsMenu(void) {
    if (Utility_firstRead[6]) {
        return Utility_check[6];
    }
    (Utility_firstRead[6] = true);
    File * saveFile = Utility_getFile("Config/Icons.dac");
    if ((!File_exists(saveFile))) {
        return (Utility_check[6] = false);
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_eq(line, "UseMenu=true")) {
                    {
                    (Utility_check[6] = true);
                    bool j2c_return_2 = (Utility_check[6] = true);
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            bool j2c_return_3 = (Utility_check[6] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[6] = false);
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_PersistentMenu(void) {
    if (Utility_firstRead[3]) {
        return Utility_check[3];
    }
    (Utility_firstRead[3] = true);
    File * saveFile = Utility_getFile("Config/Icons.dac");
    if ((!File_exists(saveFile))) {
        return (Utility_check[3] = false);
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_contains(line, "PersistentMenu=true")) {
                    {
                    (Utility_check[3] = true);
                    bool j2c_return_2 = (Utility_check[3] = true);
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            bool j2c_return_3 = (Utility_check[3] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[3] = false);
            }
        }
    }
}

int32_t Utility_getIcon(void) {
    File * saveFile = Utility_getFile("Config/Icons.dac");
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if ((Str_startsWith(line, "ICON:") && (!Str_contains(line, "ANOSEL")))) {
                {
                int32_t j2c_return_1 = ((int32_t)(strtol((const char *)(Str_trim(Str_split(Str_sub(line, "ICON:"), "ANO")[0])), NULL, (int)(10))));
                BufferedReader_close(reader);
                return j2c_return_1;
                }
            } else if ((Str_startsWith(line, "ICON:") && Str_contains(line, "ANOSEL"))) {
                {
                int32_t j2c_return_2 = ((int32_t)(strtol((const char *)(Str_trim(Str_split(Str_sub(line, "ICON:"), "ANOSEL")[0])), NULL, (int)(10))));
                BufferedReader_close(reader);
                return j2c_return_2;
                }
            }
            }
        }
        int32_t j2c_return_3 = 6;
        BufferedReader_close(reader);
        return j2c_return_3;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
int32_t Utility_getIconAno(bool z) {
    File * saveFile = Utility_getFile("Config/Icons.dac");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (((!Str_contains(line, "ANOSEL")) && z)) {
                    continue;
                }
                if (Str_startsWith(line, "ICON:")) {
                    {
                    if ((!z)) {
                        int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_split(line, "ANO:")[1])), (int32_t)(10))));
                        BufferedReader_close(reader);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_2;
                    } else {
                        int32_t j2c_return_3 = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_split(line, "ANOSEL:")[1])), (int32_t)(10))));
                        BufferedReader_close(reader);
                        J2C_ex_pop(&j2c_tf1);
                        return j2c_return_3;
                    }
                    }
                }
                }
            }
            int32_t j2c_return_4 = 1;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_4;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return 1;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t Utility_getIconValues(int32_t i) {
    File * saveFile = Utility_getFile("Config/Icons.dac");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            const char * * str = J2C_ARRLIT(const char *, 4, "AREAX:", "AREAY:", "AREAW:", "AREAH:");
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, str[i])) {
                    {
                    int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_split(line, str[i])[1])), (int32_t)(10))));
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            int32_t j2c_return_3 = 5;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return 5;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t Utility_getColumns(void) {
    File * saveFile = Utility_getFile("Config/Icons.dac");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, "COLS:")) {
                    {
                    int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_split(line, "COLS:")[1])), (int32_t)(10))));
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            int32_t j2c_return_3 = 5;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return 5;
            }
        }
    }
}

/* completo: 0 TODO */
int32_t Utility_getRows(void) {
    File * saveFile = Utility_getFile("Config/Icons.dac");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, "ROWS:")) {
                    {
                    int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_split(line, "ROWS:")[1])), (int32_t)(10))));
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            int32_t j2c_return_3 = 1;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return 1;
            }
        }
    }
}

/* completo: 0 TODO */
void Utility_showToast__0(const char * str, bool z) {
    Handler * handler = Handler_new(Looper_getMainLooper());
    Handler_post(handler, (Runnable)Utility_anon1_run, Utility_anon1_new(str));
    if (z) {
        LogUtil_log2(str);
    }
}

/* completo: 0 TODO */
void Utility_showToast__1(const char * str) {
    Handler * handler = Handler_new(Looper_getMainLooper());
    Handler_post(handler, (Runnable)Utility_anon2_run, Utility_anon2_new(str));
}

/* completo: 0 TODO */
int32_t Utility_FontValues(int32_t i, int32_t i2) {
    File * saveFile = Utility_getFile("Config/Font.sav");
    if ((!File_exists(saveFile))) {
        {
        return 12;
        }
    } else {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                BufferedReader * reader = BufferedReader_new(InputStreamReader_new(FileInputStream_new(saveFile), "UTF-8"));
                const char * volatile line = NULL;
                const char * * lines = J2C_ARRLIT(const char *, 3, "W:", "H:", "C:");
                int32_t volatile check = 0;
                while (((line = BufferedReader_readLine(reader)) != NULL)) {
                    {
                    if (Str_startsWith(line, lines[i])) {
                        {
                        if ((check == i2)) {
                            int32_t j2c_return_2 = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(Str_sub(line, Str_len(lines[i])))), (int32_t)(10))));
                            BufferedReader_close(reader);
                            J2C_ex_pop(&j2c_tf1);
                            return j2c_return_2;
                        } else {
                            (check++);
                        }
                        }
                    }
                    }
                }
                int32_t j2c_return_3 = 12;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    return 12;
                }
            }
        }
        }
    }
}

/* completo: 0 TODO */
const char * Utility_getStringFromFile(const char * fileStr, const char * str, int32_t i) {
    File * saveFile = AndroidData_getFile(Utility_activ, fileStr);
    if ((!File_exists(saveFile))) {
        {
        return "";
        }
    } else {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IOException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                BufferedReader * reader = BufferedReader_new(InputStreamReader_new(FileInputStream_new(saveFile), "UTF-8"));
                const char * volatile line = NULL;
                int32_t volatile i2 = 0;
                while (((line = BufferedReader_readLine(reader)) != NULL)) {
                    {
                    if (Str_startsWith(line, str)) {
                        {
                        if ((i2 == i)) {
                            const char * j2c_return_2 = Str_trim(Str_sub(line, Str_len(str)));
                            BufferedReader_close(reader);
                            J2C_ex_pop(&j2c_tf1);
                            return j2c_return_2;
                        } else {
                            (i2++);
                        }
                        }
                    }
                    }
                }
                const char * j2c_return_3 = "";
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    return "";
                }
            }
        }
        }
    }
}

int32_t Utility_Font__0(void) {
    File * saveFile = Utility_getFile("Config/Font.sav");
    if ((!File_exists(saveFile))) {
        return 0;
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader"));
        const char * line = NULL;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (Str_startsWith(line, "FONT:")) {
                int32_t j2c_return_1 = ((int32_t)(strtol((const char *)(Str_trim(Str_sub(line, "FONT:"))), NULL, (int)(10))));
                BufferedReader_close(reader);
                return j2c_return_1;
            }
            }
        }
        int32_t j2c_return_2 = 0;
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

const char * Utility_Font__1(int32_t i) {
    File * saveFile = Utility_getFile("Config/Font.sav");
    if ((!File_exists(saveFile))) {
        return "";
    }
    /* J2C_REVIEW: try/catch aproximado */
    {
        BufferedReader * reader = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader"));
        const char * line = NULL;
        int32_t i2 = 0;
        while (((line = BufferedReader_readLine(reader)) != NULL)) {
            {
            if (Str_startsWith(line, "FILE:")) {
                {
                if ((i2 == i)) {
                    const char * j2c_return_1 = Str_trim(Str_sub(line, "FILE:"));
                    BufferedReader_close(reader);
                    return j2c_return_1;
                } else {
                    (i2++);
                }
                }
            }
            }
        }
        const char * j2c_return_2 = "";
        BufferedReader_close(reader);
        return j2c_return_2;
        BufferedReader_close(reader);
    }
    J2C_TODO("try/catch não traduzido", "Throwable");
}

/* completo: 0 TODO */
int32_t Utility_getFonts(void) {
    File * saveFile = Utility_getFile("Config/Font.sav");
    if ((!File_exists(saveFile))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        {
            BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(saveFile, true));
            BufferedWriter_write(writer, "//Custom Font: 0=Default, 1=Custom Font, 2=Bitmap Font, 3=MONOSPACE Font, 4=Original Font\n");
            BufferedWriter_write(writer, "FONT:0\nFILE:font/font0.png\nW:12\nH:12\nC:22\n");
            BufferedWriter_write(writer, "CHARACTERS:!“”#$%&’()*+¸-./…~•`°♪—◇◆⬜⎡⎦[¥]ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz^çÁáÃãÀàÂâÊêÉéÈèÌìÎîÍíÒòÔôÕÓóÚúÙùÛûÇ");
            BufferedWriter_write(writer, "\nFILE:font/font1.png\nW:12\nH:12\nC:22\n");
            BufferedWriter_write(writer, "CHARACTERS:!\"#$%&'()*+,-./0123456789:;<=>?@⎡⎦[¥]ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz^ÁáÃãÀàÂâÊêÉéÈèÌìÎîÍíÒòÔôÕÓóÚúÙùÛû");
            BufferedWriter_close(writer);
        }
        return 2;
        }
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            int32_t volatile i = 0;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, "FILE:")) {
                    (i++);
                }
                }
            }
            int32_t j2c_return_2 = i;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_isCustomZoom(void) {
    if (Utility_firstRead[2]) {
        return Utility_check[2];
    }
    (Utility_firstRead[2] = true);
    File * saveFile = Utility_getFile("Config/CameraZoom.dac");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(saveFile));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, "CAMERAZOOM:")) {
                    {
                    (Utility_check[2] = true);
                    bool j2c_return_2 = (Utility_check[2] = true);
                    BufferedReader_close(reader);
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            bool j2c_return_3 = (Utility_check[2] = false);
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_3;
            BufferedReader_close(reader);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return (Utility_check[2] = false);
            }
        }
    }
}

/* completo: 0 TODO */
AndroidGLModelWithTransform * Utility_createModel__0(const char * objPath, const char * mtlPath, float x, float y, float z, float rotX, float rotY, float rotZ, float scale) {
    AndroidGLModelWithTransform * volatile model = NULL;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            InputStream * objStream = FileInputStream_new(AndroidData_getFile(Utility_activ, objPath));
            InputStream * mtlStream = FileInputStream_new(AndroidData_getFile(Utility_activ, mtlPath));
            J2CMap * textures = MTLParser_loadMTL(Utility_activ, mtlStream);
            (model = AndroidGLModelWithTransform_new__1(objStream, textures));
            AndroidGLModelWithTransform_setPosition(model, x, y, z);
            AndroidGLModelWithTransform_setRotation(model, rotX, rotY, rotZ);
            AndroidGLModelWithTransform_setScale(model, scale);
            InputStream_close(mtlStream);
            InputStream_close(objStream);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
            }
        }
    }
    return model;
}

/* completo: 0 TODO */
AndroidGLModelWithTransform * Utility_createModel__1(int8_t * objData, int8_t * mtlData, float x, float y, float z, float rotX, float rotY, float rotZ, float scale) {
    AndroidGLModelWithTransform * model = NULL;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    {
        InputStream * objStream = ByteArrayInputStream_new(objData);
        InputStream * mtlStream = ByteArrayInputStream_new(mtlData);
        J2CMap * textures = MTLParser_loadMTL(Utility_activ, mtlStream);
        (model = AndroidGLModelWithTransform_new__1(objStream, textures));
        AndroidGLModelWithTransform_setPosition(model, x, y, z);
        AndroidGLModelWithTransform_setRotation(model, rotX, rotY, rotZ);
        AndroidGLModelWithTransform_setScale(model, scale);
        InputStream_close(mtlStream);
        InputStream_close(objStream);
    }
    return model;
}

/* parcial: 2 TODO */
int32_t Utility_getIntFromO(void) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(0); j2c_iNone++) {
                int32_t field = (int32_t)J2CList_get(0, j2c_iNone);
                {
                if ((J2C_TODO("metodo inexistente", "Field.getType") == 0)) {
                    {
                    int32_t j2c_return_2 = J2C_TODO("metodo inexistente", "Field.getInt");
                    J2C_ex_pop(&j2c_tf1);
                    return j2c_return_2;
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
    return 0;
}

/* parcial: 1 TODO */
const char * * Utility_getStringArrayFromO(void) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(0); j2c_iNone++) {
        int32_t field = (int32_t)J2CList_get(0, j2c_iNone);
        {
        if ((J2C_TODO("metodo inexistente", "Field.getType") == 0)) {
            {
            return ((const char * *)(j2c_virt_get_1((void *)(field), NULL)));
            }
        }
        }
    }
    return NULL;
}

/* parcial: 4 TODO */
int32_t Utility_GetXAR(int32_t var1) {
    Context * context = Utility_activ;
    float baseAspect = (16.0f / 9.0f);
    int32_t screenWidth = 0;
    int32_t screenHeight = 0;
    DisplayMetrics * metrics = DisplayMetrics_new();
    WindowManager * wm = ((WindowManager *)(Context_getSystemService(context, Context_WINDOW_SERVICE)));
    if ((30 >= 17)) {
        {
        J2C_TODO("metodo de objeto sem tipo", "getRealMetrics");
        }
    } else {
        {
        J2C_TODO("metodo de objeto sem tipo", "getMetrics");
        }
    }
    (screenWidth = metrics->widthPixels);
    (screenHeight = metrics->heightPixels);
    float screenAspect = (((float)(screenWidth)) / screenHeight);
    if ((screenAspect > baseAspect)) {
        {
        if ((var1 == 90)) {
            (var1 = 36);
        }
        int32_t x = ((int32_t)(((var1 / baseAspect) * screenAspect)));
        (var1 = ((int32_t)((x - ((x - var1) / baseAspect)))));
        }
    }
    return var1;
}

/* completo: 0 TODO */
GlobalWork * Utility_GetGlobalWork(void) {
    return Utility_gw;
}

/* completo: 0 TODO */
uint16_t Utility_readChar(int16_t * sArr, int32_t i, int32_t * iArr, int32_t i2) {
    int32_t i3 = (iArr[0] + i);
    int32_t i4 = (i2 - iArr[0]);
    if ((((i4 > 1) && ((sArr[i3] & 224) == 192)) && ((sArr[(i3 + 1)] & 192) == 128))) {
        {
        (iArr[0] = (iArr[0] + 2));
        return ((uint16_t)(((sArr[(i3 + 1)] & 63) | ((sArr[i3] & 31) << 6))));
        }
    }
    if (((((i4 > 2) && ((sArr[i3] & 240) == 224)) && ((sArr[(i3 + 1)] & 192) == 128)) && ((sArr[(i3 + 2)] & 192) == 128))) {
        {
        (iArr[0] = (iArr[0] + 3));
        return ((uint16_t)((((sArr[(i3 + 2)] & 63) | ((sArr[i3] & 15) << 12)) | ((sArr[(i3 + 1)] & 63) << 6))));
        }
    }
    if ((((((i4 > 3) && ((sArr[i3] & 248) == 240)) && ((sArr[(i3 + 1)] & 192) == 128)) && ((sArr[(i3 + 2)] & 192) == 128)) && ((sArr[(i3 + 3)] & 192) == 128))) {
        {
        (iArr[0] = (iArr[0] + 4));
        return ((uint16_t)(((((sArr[(i3 + 3)] & 63) | ((sArr[i3] & 7) << 18)) | ((sArr[(i3 + 1)] & 63) << 12)) | ((sArr[(i3 + 2)] & 63) << 6))));
        }
    }
    if ((i4 > 0)) {
        {
        (iArr[0] = (iArr[0] + 1));
        if (((sArr[i3] & 128) == 0)) {
            {
            return ((uint16_t)((sArr[i3] & 127)));
            }
        }
        return ((uint16_t)(65533));
        }
    }
    return ((uint16_t)(65535));
}

const char * Utility_InttoString(int32_t i, int32_t i2) {
    /* Java: String.format("%0" + i + "d", abs(i2)) com "-" na frente se negativo. Ignorar a largura gerava
     * "se_0"/"bgm_0" em vez de "se_000"/"bgm_00": os .ogg nao eram achados. */
    char *d = J2C_strslot(); int64_t a = i2 < 0 ? -(int64_t)i2 : (int64_t)i2;
    if (i < 1) i = 1; if (i > 40) i = 40;
    snprintf(d, J2C_STR_CAP, "%s%0*lld", i2 < 0 ? "-" : "", (int)i, (long long)a);
    return d;
}

/* completo: 0 TODO */
void Utility_SetGlobalWork(GlobalWork * globalWork) {
    (Utility_gw = globalWork);
}

/* completo: 0 TODO */
void Utility_SetVibrator(Context * context, int32_t i) {
    if ((i <= 0)) {
        {
        return;
        }
    }
    if ((Utility_vibrator == NULL)) {
        {
        (Utility_vibrator = ((Vibrator *)(Context_getSystemService(((Activity *)(context)), "vibrator"))));
        }
    }
    Vibrator_vibrateObj(Utility_vibrator, i);
}

/* completo: 0 TODO */
bool Utility_deleteFile(Context * context, const char * str) {
    Log_e("delete", str);
    if (Str_eq(Environment_getExternalStorageState(), "mounted")) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        Context_deleteFile(context, J2C_concat(J2C_concat(Environment_getExternalStorageDirectory(), "/"), str));
        }
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return Context_deleteFile(context, str);
}

void Utility_freeArray(void * array) {
    /* Java: no-op (GC). Port C: devolve na hora um array temporario de J2C_arrnew (J2C_mem_free ignora ponteiro alheio). */
    J2C_arrfree(array);
}

int8_t * Utility_getBytes(InputStream * inputStream) {
    if (inputStream == NULL) return NULL;   /* entrada ausente (Java: excecao -> null) */
    if (Utility_bo == NULL) Utility_bo = ByteArrayOutputStream_new();   /* robustez: sem depender do clinit */
    if (Utility_arr == NULL) Utility_arr = J2C_NEWARR(int8_t, 1024);
    /* PSP: arquivo comum -> le direto num array do tamanho exato. O caminho Java (buffer global que
     * dobra de tamanho + copia final) usava ~4x o tamanho do arquivo em pico e esgotava a RAM da PSP
     * ao carregar .pac de 2 MB (malloc NULL -> escrita em NULL+offset). */
    if (inputStream->fd < 0 && inputStream->fp != NULL) {
        FILE *fp = inputStream->fp;
        long cur = ftell(fp);
        if (cur >= 0 && fseek(fp, 0, SEEK_END) == 0) {
            long end = ftell(fp);
            fseek(fp, cur, SEEK_SET);
            if (end >= cur) {
                int32_t n = (int32_t)(end - cur);
                int8_t *out = J2C_NEWARR(int8_t, n);
                if (out == NULL) { Log_ef("Utility", "getBytes: sem memoria para %d bytes", n); InputStream_close(inputStream); return NULL; }
                size_t got = n > 0 ? fread(out, 1, (size_t)n, fp) : 0;
                InputStream_close(inputStream);
                if ((int32_t)got != n) { Log_ef("Utility", "getBytes: lidos %d de %d bytes", (int)got, n); ((J2CArrHdr *)out)[-1].len = got; }
                return out;
            }
        }
    }
    ByteArrayOutputStream_reset(Utility_bo);
    while (true) {
        {
        int32_t read = InputStream_readArray(inputStream, Utility_arr);
        (Utility_ac = read);
        if ((read == (-1))) {
            {
            InputStream_close(inputStream);
            int8_t *res = ByteArrayOutputStream_toByteArray(Utility_bo);
            /* nao manter um buffer global grande vivo entre leituras */
            if (Utility_bo->cap > (256 << 10)) { free(Utility_bo->buf); Utility_bo->buf = (uint8_t *)calloc(1, 256); Utility_bo->cap = 256; Utility_bo->n = 0; }
            return res;
            }
        }
        ByteArrayOutputStream_write(Utility_bo, Utility_arr, 0, Utility_ac);
        }
    }
}

/* completo: 0 TODO */
int8_t * Utility_getPackBinary(int8_t * bArr, int32_t i) {
    if ((bArr == NULL)) {
        {
        return NULL;
        }
    }
    int32_t i2 = ((i << 3) + 2);
    int32_t i3 = ((bArr[0] & 255) + ((bArr[1] & 255) << 8));
    int32_t i4 = ((((bArr[i2] & 255) + ((bArr[(i2 + 1)] & 255) << 8)) + ((bArr[(i2 + 2)] & 255) << 16)) + ((bArr[(i2 + 3)] & 255) << 24));
    int32_t i5 = ((((bArr[(i2 + 4)] & 255) + ((bArr[(i2 + 5)] & 255) << 8)) + ((bArr[(i2 + 6)] & 255) << 16)) + ((bArr[(i2 + 7)] & 255) << 24));
    int8_t * bArr2 = J2C_NEWARR(int8_t, i5);
    J2C_arraycopy(bArr, ((i4 + (i3 << 3)) + 2), bArr2, 0, i5, sizeof(*(bArr2)));
    return bArr2;
}

/* completo: 0 TODO */
int32_t Utility_getPackCount(int8_t * bArr, int32_t i) {
    return ((bArr[i] & 255) + ((bArr[(i + 1)] & 255) << 8));
}

/* completo: 0 TODO */
int32_t Utility_getPackPos(int8_t * bArr, int32_t i, int32_t i2) {
    int32_t i3 = ((i2 + (i << 3)) + 2);
    return (((((((bArr[i3] & 255) + ((bArr[(i3 + 1)] & 255) << 8)) + ((bArr[(i3 + 2)] & 255) << 16)) + ((bArr[(i3 + 3)] & 255) << 24)) + (((bArr[i2] & 255) + ((bArr[(i2 + 1)] & 255) << 8)) << 3)) + 2) + i2);
}

/* completo: 0 TODO */
int32_t Utility_getPackSize(int8_t * bArr, int32_t i, int32_t i2) {
    int32_t i3 = ((i2 + 2) + (i << 3));
    return ((((bArr[(i3 + 4)] & 255) + ((bArr[(i3 + 5)] & 255) << 8)) + ((bArr[(i3 + 6)] & 255) << 16)) + ((bArr[(i3 + 7)] & 255) << 24));
}

/* completo: 0 TODO */
int8_t * Utility_http2data(const char * str) {
    return J2C_ARRLIT(int8_t, 1, 49);
}

/* parcial: 2 TODO */
const char * Utility_loadSharedPreferences(Context * context, const char * str, const char * str2) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    return J2C_TODO("metodo de objeto sem tipo", "getString");
}

/* completo: 0 TODO */
int8_t * Utility_getFileBytes(const char * str) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            int8_t * j2c_return_2 = Utility_getBytes(Utility_getFileIn__0(str));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
File * Utility_modDataFile(const char * str) {
    File * d = ModLoader_dir;
    if ((((d == NULL) || (str == NULL)) || Str_eq(str, "save.bin"))) {
        return NULL;
    }
    File * f = File_new2(d, str);
    return (File_isFile(f) ? f : NULL);
}

int8_t * Utility_readDataFile__0(Context * context, const char * str) {
    Log_e("Era 3", str);
    /* Mod ativo: dados essenciais (gamedata.pac, text00.pac, mk.bin...) vindos da pasta de dados do mod (java: Utility.modDataFile). */
    {
        File * modFile = Utility_modDataFile(str);
        if (modFile != NULL) {
            int8_t * modRes = Utility_getBytes(FileInputStream_new(modFile));
            free(modFile);
            if (modRes != NULL) return modRes;
        }
    }
    bool z = false;
    File * dataF = File_new(Context_getFilesDir(context));
    File * GameF = AndroidData_getFile(context, "");
    File * folder = (z ? dataF : GameF);
    File * target = File_new2(folder, str);
    int8_t * res = NULL;
    if (Str_eq(str, "save.bin")) {
        /* Java: if (!new File(folder, str).exists() && !copyFile(...)) writeDataFile(asset) */
        if (!File_exists(target)) {
            File * alt = File_new2((z ? GameF : dataF), str);
            if (!Utility_copyFile(alt, target)) {
                int8_t * def = Utility_getBytes(AssetManager_openIS(Context_getAssets(context), str));
                if (def != NULL) Utility_writeDataFile__0(context, str, def, z);
            }
            free(alt);
        }
        res = Utility_getBytes(FileInputStream_new(target));
    } else {
        bool fileType = (Str_endsWith(str, ".png") || Str_endsWith(str, ".bin"));
        if (((((!AndroidData_privatem) && (!AndroidData_assets)) || ((!Str_isEmpty(TCBManajer_slotprefix)) && Str_contains(str, TCBManajer_slotprefix))) || fileType)) {
            if ((!File_exists(target)) && fileType) {
                int8_t * def = Utility_getBytes(AssetManager_openIS(Context_getAssets(context), str));
                if (def != NULL) Utility_writeDataFile__0(context, str, def, z);
            }
            res = Utility_getBytes(FileInputStream_new(target));
        } else {
            res = Utility_getBytes(AssetManager_openIS(Context_getAssets(context), str));
        }
    }
    free(target); free(dataF); free(GameF);
    return res;
}

/* completo: 0 TODO */
int8_t * Utility_readDataFile__1(Context * context, const char * str, int32_t i, int32_t i2) {
    Log_e("Era 2", str);
    int8_t * volatile bArr = ((int8_t *)(NULL));
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (bArr = J2C_NEWARR(int8_t, i2));
            File * modFile = Utility_modDataFile(str);
            InputStream * open = ((modFile != NULL) ? FileInputStream_new(modFile) : AssetManager_openIS(Context_getAssets(context), str));
            InputStream_skip(open, i);
            InputStream_readBuf(open, bArr, 0, i2);
            InputStream_close(open);
            int8_t * j2c_return_2 = bArr;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return bArr;
            }
        }
    }
}

/* completo: 0 TODO */
bool Utility_copyFile(File * origem, File * destino) {
    if ((!File_exists(origem))) {
        return false;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            InputStream * in = FileInputStream_new(origem);
            OutputStream * out = FileOutputStream_new(destino);
            int8_t * buffer = J2C_NEWARR(int8_t, 4096);
            int32_t volatile bytesLidos;
            while (((bytesLidos = InputStream_readArray(in, buffer)) != (-1))) {
                {
                OutputStream_write(out, buffer, 0, bytesLidos);
                }
            }
            OutputStream_close(out);
            InputStream_close(in);
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                return false;
            }
        }
    }
    return true;
}

/* completo: 0 TODO */
int8_t * Utility_readDataRaw(Context * context, const char * str) {
    Log_e("Era 1", str);
    return Utility_readDataFile__0(context, str);
}

/* parcial: 4 TODO */
void Utility_saveSharedPreferences(Context * context, const char * str, const char * str2, const char * str3) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    Editor * edit = J2C_TODO("metodo de objeto sem tipo", "edit");
    J2C_TODO("metodo de objeto externo", "Editor.putString");
    J2C_TODO("metodo de objeto externo", "Editor.commit");
}

/* parcial: 2 TODO */
void Utility_startBrowser(Context * context, const char * str) {
    J2C_TODO("metodo de objeto externo", "Activity.startActivityForResult");
}

bool Utility_writeDataFile__0(Context * context, const char * str, int8_t * bArr, bool z) {
    Log_e("write ls", str);
    /* Nao abrir (e truncar) o arquivo se nao ha dados: antes o FileOutputStream_new zerava o destino. */
    if (bArr == NULL) return false;
    File * dir = (z ? File_new(Context_getFilesDir(context)) : AndroidData_getFile(context, ""));
    File * f = File_new2(dir, str);
    File * parent = File_getParentFile(f);
    if (!File_exists(parent)) File_mkdirs(parent);
    FileOutputStream * fos = FileOutputStream_new(f);
    bool ok = (fos != NULL && fos->out.fp != NULL);
    if (ok) {
        OutputStream_write(&fos->out, (const uint8_t *)bArr, 0, (int32_t)J2C_ALEN(bArr));
        OutputStream_flush(&fos->out);
        FileOutputStream_close(fos);
    } else {
        Log_ef("Utility", "writeDataFile: nao abriu %s", f->path);
    }
    free(fos); free(parent); free(f); free(dir);
    return ok;
}

bool Utility_writeDataFile__1(Context * context, File * file, int8_t * data) {
    (void)context;
    if (file == NULL || data == NULL) return false;      /* nao truncar sem dados */
    File * parent = File_getParentFile(file);
    if (!File_exists(parent)) File_mkdirs(parent);
    free(parent);
    FileOutputStream * fos = FileOutputStream_new(file);
    if (fos == NULL || fos->out.fp == NULL) { free(fos); return false; }
    OutputStream_write(&fos->out, (const uint8_t *)data, 0, (int32_t)J2C_ALEN(data));
    OutputStream_flush(&fos->out);
    FileOutputStream_close(fos);
    free(fos);
    return true;
}

bool Utility_writeDataFile__2(const char * str, int8_t * bArr, int32_t i, int32_t i2, int32_t i3, bool z) {
    (void)z;
    if (bArr == NULL) return false;
    if ((i + i2) > J2C_ALEN(bArr)) i2 = (J2C_ALEN(bArr) - i);
    if (i2 <= 0) return false;
    char path[512];
    snprintf(path, sizeof path, "%s/%s", Context_getFilesDir(Utility_activ), str);
    File * f = File_new(path);
    File * parent = File_getParentFile(f);
    if (!File_exists(parent)) File_mkdirs(parent);
    /* "rw" do Java: abre sem truncar (cria se nao existir), vai ao offset i3 e grava so o trecho. */
    RandomAccessFile * raf = RandomAccessFile_new(f, "rw");
    bool ok = (raf != NULL && raf->fp != NULL);
    if (ok) {
        RandomAccessFile_seek(raf, i3);
        RandomAccessFile_write(raf, (const uint8_t *)bArr, i, i2);
        RandomAccessFile_close(raf);
    }
    free(raf); free(parent); free(f);
    return ok;
}

/* completo: 0 TODO */
void Utility_copyAsset(Context * context, const char * assetF) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * * assets = AssetManager_listJ(Context_getAssets(context), assetF);
            if ((J2C_ALEN(assets) == 0)) {
                {
                File * file = Utility_getFile(assetF);
                if (File_exists(file)) {
                    J2C_ex_pop(&j2c_tf1);
                    return;
                }
                Utility_writeDataFile__1(context, file, Utility_getBytes(AssetManager_openIS(Context_getAssets(context), assetF)));
                }
            } else {
                {
                File * folder = Utility_getFolder(assetF);
                for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(assets); j2c_iNone++) {
                    const char * asset = assets[j2c_iNone];
                    {
                    const char * path = (Str_isEmpty(assetF) ? asset : J2C_concat(J2C_concat(assetF, "/"), asset));
                    Utility_copyAsset(context, path);
                    }
                }
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_IOException)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
            }
        }
    }
}

/* completo: 0 TODO */
int32_t Utility_checkBgm(void) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    Context * context = Utility_activ;
    File * baseDir = AndroidData_getFile(context, "");
    File * * files = Utility_listDataFiles(context);
    int32_t count = 0;
    if ((files != NULL)) {
        {
        for (int32_t i = 0; (i < J2C_ALEN(files)); (i++)) {
            {
            const char * name = File_getName(files[i]);
            if ((Str_startsWith(name, "bgm_") && Str_endsWith(name, ".ogg"))) {
                {
                (count++);
                }
            }
            }
        }
        }
    }
    return count;
}

bool Utility_checkFile(Context * context, const char * str) {
    if (AndroidData_privatem) {
        return Utility_assetExists(context, str);
    }
    if (File_exists(AndroidData_getFile(context, str))) {
        return true;
    }
    /* mesma convencao de GameData_readPacBytes: com AndroidData_assets os .pac podem estar so nos assets (PSP/PC).
     * Sem isso CheckCharctorFiles dava falso para todos os personagens, cstatusCount ficava 0 e a selecao
     * de personagem dividia por zero (% cstatusCount). */
    return AndroidData_assets && Utility_assetExists(context, str);
}

void Utility__clinit(void) {
    Utility_TAG = "Utility";
    Utility_gw = NULL;
    Utility_vibrator = NULL;
    Utility_bo = ByteArrayOutputStream_new();
    Utility_arr = J2C_NEWARR(int8_t, 1024);
    Utility_cards = (-1);
    Utility_backs = (-1);
    Utility_cm = ConnectionManajer_new();
    Utility_GIFtex = J2CList_new();
    Utility_firstRead = J2C_NEWARR(bool, 17);
    Utility_check = J2C_NEWARR(bool, J2C_ALEN(Utility_firstRead));
    Utility_checkInt = J2C_NEWARR(int32_t, 500);
    Utility_checkInt2 = J2C_NEWARR(int32_t, 500);
    Utility_checkInt3 = J2C_NEWARR(int32_t, 500);
    Utility_story = false;
    Utility_gamepad = GamepadInput_new();
    Utility_activeThisFrame = J2CList_new();
    Utility_activeLastFrame = J2CList_new();
    Utility_useM = false;
    Utility_buttons = J2CMap_new();
    Utility_LINE_CACHE = J2CMap_new();
    Utility_CHAR_RE = Pattern_compile("^CHAR(\\d+)\\b");
    Utility_dacChr = J2C_NEWARR(int32_t, 0);
    Utility_dacAno = J2C_NEWARR(int32_t, 0);
    Utility_dacVal = J2C_NEWARR2(const char * *, 0, 0);
    Utility_dacSrc = NULL;
    Utility_dacChecked = (-100000LL);
    Utility_dacLen = 0;
    Utility_airSrc = NULL;
    Utility_airIds = J2C_NEWARR(int32_t, 0);
    Utility_airCnt = 0;
}

