/* j2c v4: PortMenu */
#include "j2c_all.h"
/* ScrollView(ctx): o ScrollView_new do C recebe "horizontal" */
#define ScrollView_new(ctx_) ScrollView_new(false)

int32_t PortMenu_FILL;
int32_t PortMenu_WRAP;
int32_t PortMenu_pageId;
J2CList * PortMenu_pictures;
View * PortMenu_playing;
View * PortMenu_room;
SeekBar * PortMenu_seek;
Handler * PortMenu_seekHandler;
Runnable * PortMenu_seekTick;
int32_t PortMenu_seekPage;
double PortMenu_DAILY_BONUS;
int32_t PortMenu_FIRST_CARD;
int32_t PortMenu_WINDOW_SLOTS;
Bitmap * * PortMenu_windowParts;
const char * * PortMenu_WINDOW_FILES;
void PortMenu___init(PortMenu *self) {
    if (!self) return;
}

PortMenu *PortMenu_new(void) {
    PortMenu *self = (PortMenu *)J2C_OBJECT_CALLOC(1, sizeof(PortMenu));
    if (!self) return NULL;
    self->__cls = PortMenu_CLSID;
    PortMenu___init(self);
    return self;
}

/* completo: 0 TODO */
Bitmap * PortMenu_keep(Bitmap * b) {
    if ((b != NULL)) {
        J2CList_add(PortMenu_pictures, (void *)(b));
    }
    return b;
}

/* completo: 0 TODO */
J2CList * PortMenu_newPage(void) {
    J2CList * old = PortMenu_pictures;
    (PortMenu_pictures = J2CList_new());
    (PortMenu_windowParts = J2C_NEWARR(Bitmap *, (PortMenu_WINDOW_SLOTS * 3)));
    (PortMenu_pageId++);
    return old;
}

/* completo: 0 TODO */
void PortMenu_showPage(Context * ctx, View * content, J2CList * old, Runnable * back) {
    (ExtraModes_backAction = back);
    ExtraModes_setContent(ctx, content);
    for (int32_t i = 0; (i < J2CList_size(old)); (i++)) {
        Bitmap_recycle(((Bitmap *)(J2CList_get(old, i))));
    }
}

/* completo: 0 TODO */
LayoutParams * PortMenu_box(Context * ctx, int32_t w, int32_t h, int32_t left, int32_t right) {
    LayoutParams * p = LayoutParams_newA(((w > 0) ? ExtraModes_dp(ctx, w) : w), ((h > 0) ? ExtraModes_dp(ctx, h) : h));
    LayoutParams_setMargins(p, ExtraModes_dp(ctx, left), 0, ExtraModes_dp(ctx, right), 0);
    return p;
}

/* completo: 0 TODO */
LinearLayout * PortMenu_linear(Context * ctx, bool vertical) {
    LinearLayout * l = LinearLayout_new(ctx);
    LinearLayout_setOrientation(l, (vertical ? 1 : 0));
    return l;
}

/* parcial: 1 TODO */
void PortMenu_picture(Context * ctx, View * v, const char * path, int32_t color) {
    Bitmap * b = PortMenu_keep(ExtraModes_loadBitmap(path));
    if ((b != NULL)) {
        View_setBackground(v, BitmapDrawable_newResources(J2C_TODO("API externa sem esse metodo", "Context.getResources"), b));
    } else {
        View_setBackgroundColor(v, color);
    }
}

/* completo: 0 TODO */
void PortMenu_musicRoom(void) {
    Context * ctx = Utility_activ;
    J2CList * old = PortMenu_newPage();
    (PortMenu_playing = NULL);
    LinearLayout * row = PortMenu_linear(ctx, false);
    View_setPadding(row, ExtraModes_dp(ctx, 8), ExtraModes_dp(ctx, 8), ExtraModes_dp(ctx, 8), ExtraModes_dp(ctx, 8));
    PortMenu_picture(ctx, row, "Config/MusicRoom/back2.jpg", 0xFF3A1E10);
    (PortMenu_room = row);
    for (int32_t i = 0; (i <= 4); (i++)) {
        PortMenu_addSong(ctx, row, i);
    }
    LinearLayout * left = PortMenu_linear(ctx, true);
    PortMenu_addSong(ctx, left, 5);
    for (int32_t i = 13; (i <= 16); (i++)) {
        PortMenu_addSong(ctx, left, i);
    }
    ViewGroup_addView(left, PortMenu_plainButton(ctx, "Next", PortMenu_anon1_new()), PortMenu_box(ctx, PortMenu_WRAP, PortMenu_WRAP, 0, 0));
    ViewGroup_addView(row, left, PortMenu_box(ctx, PortMenu_WRAP, PortMenu_FILL, 8, 8));
    LinearLayout * right = PortMenu_linear(ctx, true);
    for (int32_t i = 6; (i <= 11); (i++)) {
        PortMenu_addSong(ctx, right, i);
    }
    PortMenu_addSeekBar(ctx, right);
    ViewGroup_addView(right, PortMenu_plainButton(ctx, "Exit", PortMenu_anon2_new()), PortMenu_box(ctx, PortMenu_WRAP, PortMenu_WRAP, 0, 0));
    LayoutParams * rp = LayoutParams_newW(0, PortMenu_FILL, 1.0f);
    ViewGroup_addView(row, right, rp);
    PortMenu_showPage(ctx, row, old, PortMenu_anon3_new());
}

/* completo: 0 TODO */
Button * PortMenu_plainButton(Context * ctx, const char * text, Runnable * action) {
    Button * b = Button_new(ctx);
    TextView_setText(b, text);
    TextView_setTextSize(b, 12.0f);
    TextView_setTextColor(b, 4278190080);
    View_setPadding(b, ExtraModes_dp(ctx, 8), ExtraModes_dp(ctx, 8), ExtraModes_dp(ctx, 8), ExtraModes_dp(ctx, 8));
    View_setOnClickListener(b, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(PortMenu_anon4_new(action)));
    return b;
}

/* completo: 0 TODO */
void PortMenu_addSong(Context * ctx, LinearLayout * to, int32_t number) {
    const char * name = J2C_concat("bgm_", Utility_InttoString(2, number));
    Button * * self = J2C_NEWARR(Button *, 1);
    (self[0] = PortMenu_plainButton(ctx, name, PortMenu_anon5_new(ctx, name, self)));
    View_setAlpha(self[0], 0.75f);
    ViewGroup_addView(to, self[0], PortMenu_box(ctx, PortMenu_WRAP, PortMenu_WRAP, 0, 0));
}

/* completo: 0 TODO */
void PortMenu_addSeekBar(Context * ctx, LinearLayout * to) {
    (PortMenu_seek = SeekBar_new());
    SeekBar_setOnSeekBarChangeListener(PortMenu_seek, (OnSeekBarChangeCb)j2c_tramp_OnSeekBarChangeCb_onProgressChanged_3, (void *)(PortMenu_anon6_new()));
    ViewGroup_addView(to, PortMenu_seek, PortMenu_box(ctx, PortMenu_FILL, PortMenu_WRAP, 0, 0));
}

/* completo: 0 TODO */
void PortMenu_playSong(Context * ctx, const char * name, View * item) {
    if ((!Utility_checkFile(ctx, J2C_concat(name, ".ogg")))) {
        return;
    }
    if ((PortMenu_playing == item)) {
        {
        SoundEffect_stopBgm(SoundEffect_getInstance());
        (PortMenu_playing = NULL);
        return;
        }
    }
    float vol = ((((float)((TCBManajer_ConfigData[2] & 255))) / 100.0f) * 0.7f);
    SoundEffect_playBgm2(SoundEffect_getInstance(), ctx, name, vol, true);
    (PortMenu_playing = item);
    SeekBar_setMax(PortMenu_seek, MediaPlayer_getDuration(SoundEffect_getInstance()->mp));
    if ((PortMenu_room != NULL)) {
        {
        J2CList * old = PortMenu_pictures;
        (PortMenu_pictures = J2CList_new());
        PortMenu_picture(ctx, PortMenu_room, J2C_concat(J2C_concat("Config/MusicRoom/", name), ".jpg"), 0xFF3A1E10);
        for (int32_t i = 0; (i < J2CList_size(old)); (i++)) {
            Bitmap_recycle(((Bitmap *)(J2CList_get(old, i))));
        }
        }
    }
    PortMenu_followSong(PortMenu_pageId);
}

/* completo: 0 TODO */
void PortMenu_followSong(int32_t page) {
    (PortMenu_seekPage = page);
    if ((PortMenu_seekHandler == NULL)) {
        {
        (PortMenu_seekHandler = Handler_new(Looper_getMainLooper()));
        (PortMenu_seekTick = PortMenu_anon7_new());
        }
    }
    Handler_removeCallbacks(PortMenu_seekHandler, (Runnable)j2c_tramp_Runnable_run_0, PortMenu_seekTick);
    Handler_postDelayed(PortMenu_seekHandler, (Runnable)j2c_tramp_Runnable_run_0, PortMenu_seekTick, (int64_t)(250));
}

/* completo: 0 TODO */
void PortMenu_moveSeekBar(void) {
    if (((PortMenu_seekPage != PortMenu_pageId) || (PortMenu_playing == NULL))) {
        return;
    }
    SeekBar_setProgress(PortMenu_seek, MediaPlayer_getCurrentPosition(SoundEffect_getInstance()->mp));
    Handler_postDelayed(PortMenu_seekHandler, (Runnable)j2c_tramp_Runnable_run_0, PortMenu_seekTick, (int64_t)(250));
}

/* completo: 0 TODO */
void PortMenu_musicList(void) {
    Context * ctx = Utility_activ;
    J2CList * old = PortMenu_newPage();
    SoundEffect_stopBgm(SoundEffect_getInstance());
    (PortMenu_playing = NULL);
    (PortMenu_room = NULL);
    LinearLayout * root = PortMenu_linear(ctx, true);
    PortMenu_picture(ctx, root, "Store/ui_back.png", 0xFF0B2A4A);
    PortMenu_addSeekBar(ctx, root);
    LinearLayout * list = PortMenu_linear(ctx, true);
    View_setBackgroundColor(list, 0x80FFFFFF);
    for (int32_t i = 0; (i < 100); (i++)) {
        {
        const char * name = J2C_concat("bgm_", Utility_InttoString(2, i));
        if ((!Utility_checkFile(ctx, J2C_concat(name, ".ogg")))) {
            continue;
        }
        TextView * * self = J2C_NEWARR(TextView *, 1);
        (self[0] = ExtraModes_label(ctx, J2C_concat(name, ".ogg"), 16, 4278190080, false));
        TextView_setGravity(self[0], Gravity_LEFT);
        View_setPadding(self[0], ExtraModes_dp(ctx, 12), ExtraModes_dp(ctx, 10), ExtraModes_dp(ctx, 12), ExtraModes_dp(ctx, 10));
        View_setOnClickListener(self[0], (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(PortMenu_anon8_new(ctx, name, self)));
        ViewGroup_addView(list, self[0], PortMenu_box(ctx, PortMenu_FILL, PortMenu_WRAP, 0, 0));
        }
    }
    ScrollView * sv = ScrollView_new(ctx);
    ViewGroup_addView(sv, list, LayoutParams_newA(PortMenu_FILL, PortMenu_WRAP));
    ViewGroup_addView(root, sv, LayoutParams_newW(PortMenu_FILL, 0, 1.0f));
    ViewGroup_addView(root, PortMenu_plainButton(ctx, "Exit", PortMenu_anon9_new()), PortMenu_box(ctx, PortMenu_WRAP, PortMenu_WRAP, 0, 0));
    PortMenu_showPage(ctx, root, old, PortMenu_anon10_new());
}

/* completo: 0 TODO */
void PortMenu_leaveMusicList(void) {
    SoundEffect_stopBgm(SoundEffect_getInstance());
    PortMenu_musicRoom();
}

/* completo: 0 TODO */
LinearLayout * PortMenu_shopBar(Context * ctx) {
    LinearLayout * bar = PortMenu_linear(ctx, false);
    LinearLayout_setGravity(bar, Gravity_CENTER_VERTICAL);
    PortMenu_picture(ctx, bar, "Store/ui_bar.png", 0xFF0B2A4A);
    ViewGroup_addView(bar, ExtraModes_label(ctx, "SHOP", 16, 4294967295, false), PortMenu_box(ctx, PortMenu_WRAP, PortMenu_WRAP, 10, 0));
    ViewGroup_addView(bar, View_new(), LayoutParams_newW(0, 1, 1.0f));
    return bar;
}

/* completo: 0 TODO */
void PortMenu_addBarButton(Context * ctx, LinearLayout * bar, const char * text, int32_t width, Runnable * action) {
    TextView * b = ExtraModes_label(ctx, text, 16, 4294967295, false);
    PortMenu_picture(ctx, b, "Store/ui_button_base.png", 0xFF39506B);
    View_setOnClickListener(b, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(PortMenu_anon11_new(action)));
    ViewGroup_addView(bar, b, PortMenu_box(ctx, width, 36, 0, 10));
}

/* completo: 0 TODO */
void PortMenu_store(void) {
    Context * ctx = Utility_activ;
    Utility_loadZeni();
    J2CList * old = PortMenu_newPage();
    LinearLayout * root = PortMenu_linear(ctx, true);
    LinearLayout * bar = PortMenu_shopBar(ctx);
    if (NetFile_netAvailable()) {
        {
        PortMenu_addBarButton(ctx, bar, "Online Store", 110, PortMenu_anon12_new());
        }
    }
    PortMenu_addBarButton(ctx, bar, "Daily Bonus", 110, PortMenu_anon13_new());
    PortMenu_addBarButton(ctx, bar, "Exit", 55, PortMenu_anon14_new());
    ViewGroup_addView(bar, ExtraModes_label(ctx, PortMenu_zeni(TCBManajer_Zeni), 16, 4294967295, false), PortMenu_box(ctx, PortMenu_WRAP, PortMenu_WRAP, 0, 10));
    ViewGroup_addView(root, bar, PortMenu_box(ctx, PortMenu_FILL, 42, 0, 0));
    LinearLayout * list = PortMenu_linear(ctx, true);
    J2CList * text = ExtraModes_readLines("Store/CharDescription.txt");
    J2CList * value = ExtraModes_readLines("Store/CharValues.txt");
    for (int32_t i = 0; (i < touhouflowerstap_totalchars); (i++)) {
        {
        if (ExtraModes_charExists(i)) {
            PortMenu_addItem(ctx, list, false, i, PortMenu_line(text, i), PortMenu_price(value, i));
        }
        }
    }
    (text = ExtraModes_readLines("Store/CardDescription.txt"));
    (value = ExtraModes_readLines("Store/CardValues.txt"));
    for (int32_t i = 0; (i < J2CList_size(text)); (i++)) {
        {
        int32_t id = (PortMenu_FIRST_CARD + i);
        if (Utility_checkFile(ctx, J2C_concat(J2C_concat("card", Utility_InttoString(3, id)), ".pac"))) {
            PortMenu_addItem(ctx, list, true, id, PortMenu_line(text, i), PortMenu_price(value, i));
        }
        }
    }
    ScrollView * sv = ScrollView_new(ctx);
    PortMenu_picture(ctx, sv, "Store/ui_back.png", 0xFF0B2A4A);
    ViewGroup_addView(sv, list, LayoutParams_newA(PortMenu_FILL, PortMenu_WRAP));
    ViewGroup_addView(root, sv, LayoutParams_newW(PortMenu_FILL, 0, 1.0f));
    PortMenu_showPage(ctx, root, old, PortMenu_anon15_new());
}

/* completo: 0 TODO */
int32_t PortMenu_priceSlot(double price) {
    if ((price == 0)) {
        return 1;
    }
    if (((price >= 1) && (price <= 2))) {
        return 2;
    }
    if (((price >= 7) && (price <= 10))) {
        return 3;
    }
    if (((price >= 11) && (price <= 20))) {
        return 4;
    }
    if (((price >= 21) && (price <= 49))) {
        return 5;
    }
    if ((price >= 50)) {
        return 6;
    }
    return ((price < 0) ? 7 : 0);
}

/* completo: 0 TODO */
int32_t PortMenu_slotColor(int32_t slot) {
    if ((slot == 2)) {
        return 0xFF00FF00;
    }
    if ((slot == 3)) {
        return 0xFFFFFF00;
    }
    if ((slot == 4)) {
        return 0xFFFF8C00;
    }
    if ((slot == 5)) {
        return 0xFF8C001C;
    }
    if ((slot == 6)) {
        return 0xFF7700FF;
    }
    return ((slot == 7) ? 0xFFFF0000 : 0xFFFFFFFF);
}

/* completo: 0 TODO */
Bitmap * PortMenu_windowPart(int32_t slot, int32_t part) {
    int32_t at = ((slot * 3) + part);
    if ((PortMenu_windowParts[at] != NULL)) {
        return PortMenu_windowParts[at];
    }
    Bitmap * src = ExtraModes_loadBitmap(J2C_concat(J2C_concat("Store/window9_", PortMenu_WINDOW_FILES[part]), ".png"));
    if ((src == NULL)) {
        return NULL;
    }
    int32_t w = Bitmap_getWidth(src);
    int32_t h = Bitmap_getHeight(src);
    int32_t * px = J2C_NEWARR(int32_t, (w * h));
    Bitmap_getPixels(src, px, 0, w, 0, 0, w, h);
    Bitmap_recycle(src);
    float * hue = J2C_NEWARR(float, 3);
    float * hsv = J2C_NEWARR(float, 3);
    Color_colorToHSV(PortMenu_slotColor(slot), hue);
    for (int32_t i = 0; ((i < J2C_ALEN(px)) && (slot != 0)); (i++)) {
        {
        Color_colorToHSV(px[i], hsv);
        if ((slot == 8)) {
            (hsv[2] = (hsv[2] * 0.533f));
        } else {
            (hsv[0] = hue[0]);
        }
        (px[i] = Color_HSVToColor(((uint32_t)(intptr_t)(px[i]) >> (24)), hsv));
        }
    }
    Bitmap * out = Bitmap_createBitmap(w, h, Bitmap_Config_ARGB_8888);
    Bitmap_setPixels(out, px, 0, w, 0, 0, w, h);
    (PortMenu_windowParts[at] = PortMenu_keep(out));
    return out;
}

/* completo: 0 TODO */
FrameLayout * PortMenu_windowBox(Context * ctx, int32_t slot, View * content, int32_t height) {
    FrameLayout * f = FrameLayout_new();
    LinearLayout * back = PortMenu_linear(ctx, false);
    for (int32_t part = 0; (part < 3); (part++)) {
        {
        ImageView * iv = ImageView_new();
        ImageView_setScaleType(iv, 0);
        ImageView_setImageBitmap(iv, PortMenu_windowPart(slot, part));
        if ((part == 1)) {
            ViewGroup_addView(back, iv, LayoutParams_newW(0, PortMenu_FILL, 1.0f));
        } else {
            ViewGroup_addView(back, iv, PortMenu_box(ctx, 5, PortMenu_FILL, 0, 0));
        }
        }
    }
    ViewGroup_addView(f, back, LayoutParams_newA(PortMenu_FILL, ExtraModes_dp(ctx, height)));
    ViewGroup_addView(f, content, LayoutParams_newA(PortMenu_FILL, ExtraModes_dp(ctx, height)));
    return f;
}

/* completo: 0 TODO */
Bitmap * PortMenu_itemIcon(Context * ctx, const char * path) {
    Bitmap * art = ExtraModes_loadBitmap(path);
    if ((art == NULL)) {
        return NULL;
    }
    int32_t s = ExtraModes_dp(ctx, 40);
    Bitmap * out = Bitmap_createBitmap(s, s, Bitmap_Config_ARGB_8888);
    Canvas * c = Canvas_new(out);
    PortMenu_drawLayer(c, ExtraModes_loadBitmap("Store/icBg.png"), s);
    PortMenu_drawLayer(c, art, s);
    PortMenu_drawLayer(c, ExtraModes_loadBitmap("Store/icFg.png"), s);
    return PortMenu_keep(out);
}

/* completo: 0 TODO */
void PortMenu_drawLayer(Canvas * c, Bitmap * b, int32_t size) {
    if ((b == NULL)) {
        return;
    }
    Bitmap * scaled = Bitmap_createScaledBitmap(b, size, size, true);
    Canvas_drawBitmap(c, scaled, 0, 0, NULL);
    if ((scaled != b)) {
        Bitmap_recycle(scaled);
    }
    Bitmap_recycle(b);
}

/* completo: 0 TODO */
void PortMenu_addItem(Context * ctx, LinearLayout * list, bool card, int32_t id, const char * text, double cost) {
    int32_t bar = Str_indexOfC(text, '|');
    const char * title = ((bar >= 0) ? Str_sub2(text, 0, bar) : text);
    if ((Str_len(title) == 0)) {
        (title = J2C_concat((card ? "Card" : "Char"), Str_valueOfI((int32_t)(id))));
    }
    const char * name = title;
    const char * desc = ((bar >= 0) ? Str_sub(text, (bar + 1)) : title);
    bool owned = PortMenu_owned(card, id);
    LinearLayout * row = PortMenu_linear(ctx, false);
    LinearLayout_setGravity(row, Gravity_CENTER_VERTICAL);
    ImageView * icon = ImageView_new();
    Bitmap * art = PortMenu_itemIcon(ctx, J2C_concat(J2C_concat("Store/", (card ? J2C_concat("card", Utility_InttoString(3, id)) : J2C_concat("char", Utility_InttoString(2, id)))), ".png"));
    if ((art != NULL)) {
        ImageView_setImageBitmap(icon, art);
    }
    ViewGroup_addView(row, icon, PortMenu_box(ctx, 40, 40, 8, 4));
    TextView * t = ExtraModes_label(ctx, name, 14, 4294967295, false);
    TextView_setGravity(t, Gravity_LEFT);
    ViewGroup_addView(row, t, LayoutParams_newW(0, PortMenu_WRAP, 1.0f));
    ViewGroup_addView(row, ExtraModes_label(ctx, (owned ? "Unlocked" : PortMenu_zeni(cost)), 14, (owned ? 4278255360 : 4294967295), false), PortMenu_box(ctx, PortMenu_WRAP, PortMenu_WRAP, 4, 8));
    FrameLayout * f = PortMenu_windowBox(ctx, (owned ? 8 : PortMenu_priceSlot(cost)), row, 48);
    View_setOnClickListener(f, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(PortMenu_anon16_new(card, cost, ctx, desc, id, name)));
    LayoutParams * p = LayoutParams_newA(PortMenu_FILL, ExtraModes_dp(ctx, 48));
    LayoutParams_setMargins(p, ExtraModes_dp(ctx, 4), ExtraModes_dp(ctx, 3), ExtraModes_dp(ctx, 4), ExtraModes_dp(ctx, 3));
    ViewGroup_addView(list, f, p);
}

/* completo: 0 TODO */
void PortMenu_confirm(Context * ctx, bool card, int32_t id, const char * name, const char * desc, double cost) {
    bool owned = PortMenu_owned(card, id);
    AlertDialogBuilder * d = AlertDialogBuilder_new(NULL);
    AlertDialogBuilder_setTitle(d, name);
    AlertDialogBuilder_setMessage(d, J2C_concat(J2C_concat(J2C_concat(J2C_concat((owned ? "Unlocked" : "Blocked"), "\n\n"), desc), "\n"), PortMenu_zeni(cost)));
    if (((!owned) && (TCBManajer_Zeni >= cost))) {
        {
        AlertDialogBuilder_setPositiveButton(d, J2C_concat(J2C_concat("Unlock (", PortMenu_zeni(cost)), ")"), (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(PortMenu_anon17_new(card, cost, id)));
        }
    }
    AlertDialogBuilder_setNegativeButton(d, "Close", NULL, NULL);
    AlertDialogBuilder_show(d);
}

/* completo: 0 TODO */
bool PortMenu_owned(bool card, int32_t id) {
    TCBManajer * t = GlobalWork_getTCBM(Utility_GetGlobalWork());
    return (card ? TCBManajer_isCardUnlocked(t, id) : TCBManajer_isCharUnlocked(t, id));
}

/* completo: 0 TODO */
void PortMenu_buy(bool card, int32_t id, double cost) {
    if ((PortMenu_owned(card, id) || (TCBManajer_Zeni < cost))) {
        return;
    }
    PortMenu_addZeni((-cost));
    TCBManajer * t = GlobalWork_getTCBM(Utility_GetGlobalWork());
    if (card) {
        TCBManajer_UnlockCardFromZeni(t, id);
    } else {
        TCBManajer_UnlockCharFromZeni(t, id);
    }
}

/* completo: 0 TODO */
void PortMenu_addZeni(double v) {
    (TCBManajer_Zeni = (lround(((TCBManajer_Zeni + v) * 100.0)) / 100.0));
    Utility_saveZeni(TCBManajer_Zeni);
}

/* completo: 0 TODO */
const char * PortMenu_today(void) {
    return J2C_concat("", Str_valueOfI((int32_t)(((int32_t)((J2C_millis() / 8.64E7))))));
}

/* completo: 0 TODO */
bool PortMenu_bonusTaken(void) {
    J2CList * l = ExtraModes_readLines("Config/StoreBonus.sav");
    return ((J2CList_size(l) > 0) && Str_eq(Str_trim(((const char *)(J2CList_get(l, 0)))), PortMenu_today()));
}

/* completo: 0 TODO */
void PortMenu_takeBonus(void) {
    if (PortMenu_bonusTaken()) {
        return;
    }
    ExtraModes_writeText("Config/StoreBonus.sav", PortMenu_today());
    PortMenu_addZeni(PortMenu_DAILY_BONUS);
}

/* completo: 0 TODO */
const char * PortMenu_line(J2CList * l, int32_t i) {
    return ((i < J2CList_size(l)) ? Str_trim(((const char *)(J2CList_get(l, i)))) : "");
}

/* completo: 0 TODO */
double PortMenu_price(J2CList * l, int32_t i) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            double j2c_return_2 = ((double)(J2C_parseDouble((const char *)(PortMenu_line(l, i)))));
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
const char * PortMenu_zeni(double v) {
    int32_t cents = ((int32_t)(lround((v * 100.0))));
    const char * s = J2C_concat("", Str_valueOfI((int32_t)((cents / 100))));
    if (((cents % 100) != 0)) {
        (s = J2C_concat(s, J2C_concat(J2C_concat(".", Str_valueOfI((int32_t)(((cents / 10) % 10)))), (((cents % 10) != 0) ? J2C_concat("", Str_valueOfI((int32_t)((cents % 10)))) : ""))));
    }
    return J2C_concat(s, " Zeni");
}

/* completo: 0 TODO */
void PortMenu_leaveMenu(void) {
    J2CList * old = PortMenu_newPage();
    (PortMenu_playing = NULL);
    (PortMenu_room = NULL);
    (ExtraModes_backAction = NULL);
    ExtraModes_closeDialog();
    for (int32_t i = 0; (i < J2CList_size(old)); (i++)) {
        Bitmap_recycle(((Bitmap *)(J2CList_get(old, i))));
    }
    SoundEffect_stopBgm(SoundEffect_getInstance());
    (TCBManajer_iPlayBGMNo = (-1));
    AndroidGLView_SmapEnd(Utility_GetGlobalWork()->glview);
}

void PortMenu__clinit(void) {
    PortMenu_FILL = -1;
    PortMenu_WRAP = -2;
    PortMenu_pictures = J2CList_new();
    PortMenu_DAILY_BONUS = 0.2;
    PortMenu_FIRST_CARD = 46;
    PortMenu_WINDOW_SLOTS = 9;
    PortMenu_windowParts = J2C_NEWARR(Bitmap *, (PortMenu_WINDOW_SLOTS * 3));
    PortMenu_WINDOW_FILES = J2C_ARRLIT(const char *, 3, "left", "center", "right");
}

