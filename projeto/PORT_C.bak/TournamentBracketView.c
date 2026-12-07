/* j2c v4: TournamentBracketView */
#include "j2c_all.h"

void TournamentBracketView___init(TournamentBracketView *self, Context * c, int32_t rounds, int32_t * slots, int32_t * * aiWin, int32_t playerSlot, int32_t stage) {
    if (!self) return;
    0;
    (self->rounds = rounds);
    (self->size = (1 << rounds));
    (self->slots = slots);
    (self->aiWin = aiWin);
    (self->playerSlot = playerSlot);
    (self->stage = stage);
    (self->slotNormal = ExtraModes_loadBitmap("Config/Tournament/slot.png"));
    (self->slotPlayer = ExtraModes_loadBitmap("Config/Tournament/slot_player.png"));
    (self->slotCurrent = ExtraModes_loadBitmap("Config/Tournament/slot_current.png"));
    Paint_setStyle(self->line, Paint_Style_STROKE);
    Paint_setTextAlign(self->text, Paint_Align_CENTER);
    Paint_setColor(self->text, 4294967295);
    Paint_setFakeBoldText(self->text, true);
}

TournamentBracketView *TournamentBracketView_new(Context * c, int32_t rounds, int32_t * slots, int32_t * * aiWin, int32_t playerSlot, int32_t stage) {
    TournamentBracketView *self = (TournamentBracketView *)J2C_OBJECT_CALLOC(1, sizeof(TournamentBracketView));
    if (!self) return NULL;
    self->__cls = TournamentBracketView_CLSID;
    ui_custom_register(self, (UiCustomDraw)TournamentBracketView_onDraw);   /* extends View: View customizado */
    self->line = Paint_new(Paint_ANTI_ALIAS_FLAG);
    self->fill = Paint_new(Paint_ANTI_ALIAS_FLAG);
    self->text = Paint_new(Paint_ANTI_ALIAS_FLAG);
    self->icons = J2CMap_new();
    self->iconPx = 0;
    TournamentBracketView___init(self, c, rounds, slots, aiWin, playerSlot, stage);
    return self;
}

/* parcial: 3 TODO */
Bitmap * TournamentBracketView_icon(TournamentBracketView *self, int32_t id) {
    Bitmap * volatile b = ((Bitmap *)(J2CMap_get(self->icons, ((const void *)&(int32_t){(int32_t)(id)}))));
    if (((b != NULL) || J2CMap_has(self->icons, ((const void *)&(int32_t){(int32_t)(id)})))) {
        return b;
    }
    const char * name = J2C_concat(J2C_concat(J2C_concat("Store/char", ((id < 10) ? "0" : "")), Str_valueOfI((int32_t)(id))), ".png");
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Bitmap * volatile raw = NULL;
            File * f = Utility_getFile(name);
            if (File_exists(f)) {
                {
                (raw = BitmapFactory_decodeFile(File_getAbsolutePath(f), NULL));
                }
            } else {
                {
                InputStream * in = J2C_TODO("metodo de objeto sem tipo", "open");
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                (raw = BitmapFactory_decodeStream(in, NULL));
                InputStream_close(in);
                }
            }
            if (((raw != NULL) && (self->iconPx > 0))) {
                (b = Bitmap_createScaledBitmap(raw, self->iconPx, self->iconPx, true));
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * ignored = j2c_te1;
                (void)ignored;
                (b = NULL);
            }
        }
    }
    J2CMap_putK(self->icons, ((const void *)(J2C_box(id))), (void *)((void *)(b)), J2C_K_INT);
    return b;
}

/* completo: 0 TODO */
float TournamentBracketView_nodeX(TournamentBracketView *self, int32_t level, int32_t b, float w, float colW) {
    if ((level == self->rounds)) {
        return (w / 2.0f);
    }
    int32_t perLevel = (self->size >> level);
    bool left = (b < (perLevel / 2));
    return (left ? ((level + 0.5f) * colW) : (w - ((level + 0.5f) * colW)));
}

/* completo: 0 TODO */
float TournamentBracketView_nodeY(TournamentBracketView *self, int32_t level, int32_t b, float h) {
    if ((level == self->rounds)) {
        return (h / 2.0f);
    }
    int32_t perLevel = (self->size >> level);
    int32_t perSide = (perLevel / 2);
    int32_t bi = (b % perSide);
    return ((bi + 0.5f) * (h / perSide));
}

/* completo: 0 TODO */
void TournamentBracketView_onDraw(TournamentBracketView *self, Canvas * cv) {
    ((void)0);
    float w = View_getWidth(ui_custom_host(self), NULL);
    float h = View_getHeight(ui_custom_host(self), NULL);
    if (((w <= 0) || (h <= 0))) {
        return;
    }
    float colW = (w / ((2 * self->rounds) + 1));
    float rowH = (h / (self->size / 2.0f));
    float box = fminf((colW * 0.78f), (rowH * 0.88f));
    int32_t newPx = J2C_maxI(8, (((int32_t)(box)) - 4));
    if ((newPx != self->iconPx)) {
        {
        (self->iconPx = newPx);
        J2CMap_clear(self->icons);
        }
    }
    Paint_setTextSize(self->text, fmaxf(9.0f, (box * 0.34f)));
    float stroke = fmaxf(2.0f, (box * 0.07f));
    for (int32_t L = 0; (L < self->rounds); (L++)) {
        {
        int32_t n = (self->size >> L);
        for (int32_t b = 0; (b < n); (b++)) {
            {
            float x = TournamentBracketView_nodeX(self, L, b, w, colW);
            float y = TournamentBracketView_nodeY(self, L, b, h);
            int32_t pb = (b / 2);
            float px = TournamentBracketView_nodeX(self, (L + 1), pb, w, colW);
            float py = TournamentBracketView_nodeY(self, (L + 1), pb, h);
            float xm = ((x + px) / 2.0f);
            bool onPath = (((self->playerSlot >> L) == b) && (L < (self->stage + 1)));
            bool dim = ((L < self->stage) && ((self->playerSlot >> L) != b));
            Paint_setStrokeWidth(self->line, (onPath ? (stroke * 1.6f) : stroke));
            Paint_setColor(self->line, (onPath ? 0xFFFFD34D : (dim ? 0x4439C6FF : 0xAA39C6FF)));
            Canvas_drawLine(cv, x, y, xm, y, self->line);
            Canvas_drawLine(cv, xm, y, xm, py, self->line);
            Canvas_drawLine(cv, xm, py, px, py, self->line);
            }
        }
        }
    }
    for (int32_t L = 0; (L <= self->rounds); (L++)) {
        {
        int32_t n = (self->size >> L);
        for (int32_t b = 0; (b < n); (b++)) {
            {
            float x = TournamentBracketView_nodeX(self, L, b, w, colW);
            float y = TournamentBracketView_nodeY(self, L, b, h);
            bool mine = ((self->playerSlot >> L) == b);
            bool current = ((L == self->stage) && (mine || ((self->playerSlot >> L) == (b ^ 1))));
            bool beaten = (((L < self->stage) && (!mine)) && ((self->playerSlot >> L) == (b ^ 1)));
            bool known = ((L <= self->stage) || (L == 0));
            float half = (box / 2.0f);
            if ((L == self->rounds)) {
                (half *= 1.15f);
            }
            RectF * r = RectF_newv((x - half), (y - half), (x + half), (y + half));
            Bitmap * frame = ((mine && (self->slotPlayer != NULL)) ? self->slotPlayer : self->slotNormal);
            Paint_setStyle(self->fill, Paint_Style_FILL);
            Paint_setColor(self->fill, 0xFF0B2A4A);
            Paint_setAlpha(self->fill, (beaten ? 110 : 255));
            if ((frame != NULL)) {
                Canvas_drawBitmapRect(cv, frame, NULL, r, self->fill);
            } else {
                Canvas_drawRoundRect(cv, r, 6, 6, self->fill);
            }
            int32_t id = ((L == 0) ? self->slots[b] : self->aiWin[L][b]);
            if (known) {
                {
                Bitmap * ic = TournamentBracketView_icon(self, id);
                if ((ic != NULL)) {
                    {
                    Paint_setAlpha(self->fill, (beaten ? 110 : 255));
                    Canvas_drawBitmap(cv, ic, (x - (Bitmap_getWidth(ic) / 2.0f)), (y - (Bitmap_getHeight(ic) / 2.0f)), self->fill);
                    }
                } else {
                    {
                    Paint_setAlpha(self->text, (beaten ? 110 : 255));
                    Canvas_drawText(cv, Str_valueOfI(id), x, (y + (Paint_getTextSize(self->text) / 3.0f)), self->text);
                    }
                }
                }
            } else {
                {
                Paint_setAlpha(self->text, 160);
                Canvas_drawText(cv, "?", x, (y + (Paint_getTextSize(self->text) / 3.0f)), self->text);
                }
            }
            Paint_setAlpha(self->text, 255);
            if ((current && (self->slotCurrent != NULL))) {
                {
                float g = (box * 0.08f);
                Canvas_drawBitmapRect(cv, self->slotCurrent, NULL, RectF_newv((r->left - g), (r->top - g), (r->right + g), (r->bottom + g)), NULL);
                }
            } else if (((frame == NULL) || current)) {
                {
                Paint_setStrokeWidth(self->line, (current ? (stroke * 1.8f) : stroke));
                Paint_setColor(self->line, (current ? 0xFFFF4040 : (mine ? 0xFFFFD34D : 0x8839C6FF)));
                Canvas_drawRoundRect(cv, r, 6, 6, self->line);
                }
            }
            }
        }
        }
    }
}

