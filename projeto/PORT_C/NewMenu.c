/* j2c v4: NewMenu */
#include "j2c_all.h"

static bool NewMenu_anyZ(J2CMap * m);

/* for (Rec r : map.values()) if (r.p.pvisible && r.p.z != 0) -> true */
static bool NewMenu_anyZ(J2CMap * m) {
    if (m == NULL) {
        return false;
    }
    for (int32_t i = 0; i < m->cap; i++) {
        if (m->e[i].used && m->e[i].v != NULL) {
            Rec * r = (Rec *)m->e[i].v;
            if (r->p != NULL && r->p->pvisible && r->p->z != 0) {
                return true;
            }
        }
    }
    return false;
}


const char * NewMenu_CONFIG;
int64_t NewMenu_REFRESH_MS;
int32_t NewMenu_MAX_LOADS_PER_FRAME;
int64_t NewMenu_RETRY_MS;
bool NewMenu_useMenu;
bool NewMenu_persistent;
bool NewMenu_dump;
bool NewMenu_smooth;
const char * NewMenu_layoutName;
const char * NewMenu_baseName;
const char * NewMenu_selectedName;
const char * NewMenu_elementsName;
int32_t NewMenu_areaX;
int32_t NewMenu_areaY;
int32_t NewMenu_padding;
int32_t * * NewMenu_slots;
int32_t NewMenu_layoutW;
int32_t NewMenu_layoutH;
bool NewMenu_texturesDirty;
int64_t NewMenu_lastCheck;
int64_t NewMenu_cfgStamp;
int64_t NewMenu_iniStamp;
const char * NewMenu_iniKey;
bool NewMenu_behindSel;
int32_t NewMenu_BTN_NONE;
int32_t NewMenu_BTN_PREV;
int32_t NewMenu_BTN_NEXT;
int32_t NewMenu_BTN_BACK;
int32_t NewMenu_BTN_CONFIRM;
int32_t NewMenu_BTN_STORE;
int32_t NewMenu_Q;
Elem * * NewMenu_elems;
int32_t * NewMenu_hideGroups;
Elem * * NewMenu_panels;
Elem * * NewMenu_linkPanels;
bool NewMenu_optDefaultPads;
bool NewMenu_optDefaultBack;
bool NewMenu_optHideOnConfirm;
bool NewMenu_optFallbackDark;
bool NewMenu_optScanGroups;
bool NewMenu_hideNow;
int64_t NewMenu_elemStamp;
const char * NewMenu_elemKey;
J2CList * NewMenu_seenGroups;
int32_t NewMenu_btnPrevStatus;
bool NewMenu_confirmFlag;
TCB * NewMenu_tcb;
TCBManajer * NewMenu_mgr;
J2CList * NewMenu_graveyard;
J2CMap * NewMenu_icons;
Entry * NewMenu_base;
Entry * NewMenu_selected;
bool NewMenu_optScanGroupsNow;
int32_t NewMenu_NONE;
void * * * NewMenu_CATALOG;
J2CMap * NewMenu_recs;
J2CMap * NewMenu_hiddenRoots;
J2CMap * NewMenu_lrecs;
J2CMap * NewMenu_hiddenLinks;
ObjReq * * NewMenu_savedObj;
int32_t * NewMenu_savedX;
int32_t * NewMenu_savedY;
int32_t NewMenu_savedN;
ObjReq * * NewMenu_savedRoot;
int32_t * NewMenu_savedZx;
int32_t * NewMenu_savedZy;
int32_t NewMenu_savedRn;
J2CList * NewMenu_seenObjs;
int32_t * NewMenu_arrowPrev;
int32_t * NewMenu_arrowNext;
int32_t * NewMenu_storeRect;
Elem * * NewMenu_inlineEls;
int32_t * NewMenu_inlineKeys;
int32_t NewMenu_inlineNext;
bool NewMenu_inlineOn;
bool NewMenu_inlineHandled;
int32_t NewMenu_ANO_GROUP;
int32_t NewMenu_ANO_PRIO;
J2CList * NewMenu_staleAnos;
bool NewMenu_pacsDumped;
J2CList * NewMenu_seenDbg;
int64_t NewMenu_T0;
J2CMap * NewMenu_FACES;
void NewMenu___init(NewMenu *self) {
    if (!self) return;
}

NewMenu *NewMenu_new(void) {
    NewMenu *self = (NewMenu *)J2C_OBJECT_CALLOC(1, sizeof(NewMenu));
    if (!self) return NULL;
    self->__cls = NewMenu_CLSID;
    NewMenu___init(self);
    return self;
}

/* completo: 0 TODO */
void NewMenu_bind(TCB * t) {
    (NewMenu_tcb = t);
}

/* completo: 0 TODO */
void NewMenu_bindManager(TCBManajer * m) {
    (NewMenu_mgr = m);
}

/* completo: 0 TODO */
bool NewMenu_enabled(void) {
    NewMenu_refresh();
    return NewMenu_useMenu;
}

/* completo: 0 TODO */
bool NewMenu_m_persistent(void) {
    NewMenu_refresh();
    return NewMenu_persistent;
}

/* completo: 0 TODO */
int32_t NewMenu_hit(int32_t x, int32_t y) {
    if ((!NewMenu_enabled())) {
        return (-1);
    }
    int32_t * * sl = NewMenu_slots;
    if ((J2C_ALEN(sl) == 0)) {
        return (-1);
    }
    int32_t count = TCBManajer_cstatusCount;
    int32_t * map = NewMenu_buildMap(count);
    if ((map == NULL)) {
        return (-1);
    }
    int32_t page = NewMenu_currentPage(count, J2C_ALEN(sl));
    int32_t ox = NewMenu_originX();
    int32_t oy = NewMenu_originY();
    for (int32_t s = 0; (s < J2C_ALEN(sl)); (s++)) {
        {
        int32_t pos = ((page * J2C_ALEN(sl)) + s);
        if ((pos >= count)) {
            break;
        }
        int32_t id = map[pos];
        if ((id < 0)) {
            break;
        }
        int32_t * r = sl[s];
        int32_t sx = (ox + r[0]);
        int32_t sy = (oy + r[1]);
        if (((((x >= sx) && (x < (sx + r[2]))) && (y >= sy)) && (y < (sy + r[3])))) {
            return id;
        }
        }
    }
    return (-1);
}

/* completo: 0 TODO */
void NewMenu_draw(GlobalWork * gw) {
    if (((gw == NULL) || (gw->gl == NULL))) {
        return;
    }
    if ((!NewMenu_enabled())) {
        return;
    }
    NewMenu_trackTouch();
    NewMenu_drawSlots(gw);
    NewMenu_drawElements(gw, false);
}

/* completo: 0 TODO */
void NewMenu_drawBack(GlobalWork * gw) {
    if (((gw == NULL) || (gw->gl == NULL))) {
        return;
    }
    if ((!NewMenu_enabled())) {
        return;
    }
    NewMenu_drawElements(gw, true);
}

/* parcial: 1 TODO */
void NewMenu_drawSlots(GlobalWork * gw) {
    if ((!NewMenu_visible())) {
        return;
    }
    int32_t * * sl = NewMenu_slots;
    if ((J2C_ALEN(sl) == 0)) {
        return;
    }
    int32_t count = TCBManajer_cstatusCount;
    int32_t * map = NewMenu_buildMap(count);
    if ((map == NULL)) {
        return;
    }
    GL10 * gl = gw->gl;
    if (NewMenu_texturesDirty) {
        {
        (NewMenu_texturesDirty = false);
        NewMenu_clearTextures();
        }
    }
    NewMenu_drainGraveyard(gl);
    Graphics2D * g = Graphics2D_getInstance();
    int32_t cur = NewMenu_tcb->_work[0];
    int32_t page = NewMenu_currentPage(count, J2C_ALEN(sl));
    int32_t ox = (NewMenu_originX() + gw->iScreenDrawOffsetX);
    int32_t oy = (NewMenu_originY() + gw->iScreenDrawOffsetY);
    Graphics2D_clearMatrix(g, gl);
    Graphics2D_drawMode(g, gl, 0);
    Graphics2D_setColorGl(g, gl, 255, 255, 255, 255);
    int32_t * loads = J2C_ARRLIT(int32_t, 1, 0);
    int64_t now = J2C_millis();
    for (int32_t s = 0; (s < J2C_ALEN(sl)); (s++)) {
        {
        int32_t pos = ((page * J2C_ALEN(sl)) + s);
        if ((pos >= count)) {
            break;
        }
        int32_t id = map[pos];
        if ((id < 0)) {
            break;
        }
        int32_t * r = sl[s];
        int32_t x = (ox + r[0]);
        int32_t y = (oy + r[1]);
        int32_t w = r[2];
        int32_t h = r[3];
        int32_t baseId = NewMenu_textureOf(gl, NewMenu_base, J2C_concat(NewMenu_selectDir(), NewMenu_baseName), loads, now);
        if ((baseId != 0)) {
            {
            Graphics2D_drawTexture__0(g, gl, baseId, x, y, (w + 1), (h + 1), 0.0f, 0.0f, 1.0f, 1.0f);
            }
        } else if (J2C_TODO("campo inexistente", "Entry.missing")) {
            {
            if (NewMenu_optFallbackDark) {
                Graphics2D_setColor(g, gl, 0, 0, 0, 120);
            } else {
                Graphics2D_setColor(g, gl, 255, 255, 255, 90);
            }
            Graphics2D_drawFillRect(g, gl, x, y, w, h);
            Graphics2D_setColorGl(g, gl, 255, 255, 255, 255);
            }
        }
        if (NewMenu_behindSel) {
            NewMenu_drawSel(id, cur, gl, loads, now, x, y, (w + 1), (h + 1));
        }
        Entry * e = ((Entry *)(J2CMap_get(NewMenu_icons, ((const void *)(id)))));
        if ((e == NULL)) {
            {
            (e = Entry_2_new());
            J2CMap_put(NewMenu_icons, ((const void *)(id)), (void *)(e));
            }
        }
        int32_t iconId = NewMenu_textureOf(gl, e, J2C_concat(J2C_concat("Store/char", Utility_InttoString(2, id)), ".png"), loads, now);
        if ((iconId != 0)) {
            {
            Graphics2D_drawTexture__0(g, gl, iconId, (x + NewMenu_padding), (y + NewMenu_padding), fmax(1, (w - (NewMenu_padding * 2))), fmax(1, (h - (NewMenu_padding * 2))), 0.0f, 0.0f, 1.0f, 1.0f);
            }
        }
        if ((!NewMenu_behindSel)) {
            NewMenu_drawSel(id, cur, gl, loads, now, x, y, (w + 1), (h + 1));
        }
        }
    }
    Graphics2D_clearMatrix(g, gl);
    Graphics2D_drawMode(g, gl, 0);
}

/* parcial: 1 TODO */
void NewMenu_drawSel(int32_t id, int32_t cur, GL10 * gl, int32_t * loads, int64_t now, int32_t x, int32_t y, int32_t w, int32_t h) {
    Graphics2D * g = Graphics2D_getInstance();
    if ((id == cur)) {
        {
        int32_t selId = NewMenu_textureOf(gl, NewMenu_selected, J2C_concat(NewMenu_selectDir(), NewMenu_selectedName), loads, now);
        if ((selId != 0)) {
            {
            Graphics2D_drawTexture__0(g, gl, selId, x, y, w, h, 0.0f, 0.0f, 1.0f, 1.0f);
            }
        } else if (J2C_TODO("campo inexistente", "Entry.missing")) {
            {
            Graphics2D_setColor(g, gl, 255, 220, 40, 255);
            Graphics2D_drawFillRect(g, gl, x, y, w, 2);
            Graphics2D_drawFillRect(g, gl, x, ((y + h) - 2), w, 2);
            Graphics2D_drawFillRect(g, gl, x, y, 2, h);
            Graphics2D_drawFillRect(g, gl, ((x + w) - 2), y, 2, h);
            Graphics2D_setColorGl(g, gl, 255, 255, 255, 255);
            }
        }
        }
    }
}

/* completo: 0 TODO */
void NewMenu_release(GL10 * gl) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2CMap_values(NewMenu_icons)); j2c_iNone++) {
        Entry * e = (Entry *)J2CList_get(J2CMap_values(NewMenu_icons), j2c_iNone);
        j2c_virt_dispose_1((void *)(e), gl);
    }
    J2CMap_clear(NewMenu_icons);
    j2c_virt_dispose_1((void *)(NewMenu_base), gl);
    j2c_virt_dispose_1((void *)(NewMenu_selected), gl);
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(NewMenu_elems); j2c_iNone++) {
        Elem * e = NewMenu_elems[j2c_iNone];
        Elem_dispose(e, gl);
    }
}

/* completo: 0 TODO */
void NewMenu_retire(Elem * * old) {
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(old); j2c_iNone++) {
        Elem * e = old[j2c_iNone];
        Elem_collect(e, NewMenu_graveyard);
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(old); j2c_iNone++) {
        Elem * e = old[j2c_iNone];
        if ((e->anoTcb != NULL)) {
            J2CList_add(NewMenu_staleAnos, (void *)(e));
        }
    }
}

/* parcial: 1 TODO */
int32_t NewMenu_parseColor(const char * volatile v, int32_t def) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (v = Str_trim(v));
            if (Str_startsWith(v, "#")) {
                int32_t j2c_return_2 = Color_parseColor(v, NULL);
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            const char * * p = Str_split(v, ",");
            if ((J2C_ALEN(p) >= 3)) {
                {
                int32_t r = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(p[0])), (int32_t)(10))));
                int32_t g = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(p[1])), (int32_t)(10))));
                int32_t b = ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(p[2])), (int32_t)(10))));
                int32_t a = ((J2C_ALEN(p) >= 4) ? ((int32_t)(J2C_parseIntRadix((const char *)(Str_trim(p[3])), (int32_t)(10)))) : 255);
                int32_t j2c_return_3 = J2C_TODO("API externa sem stub", "Color.argb");
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * ignored = j2c_te1;
                (void)ignored;
            }
        }
    }
    return def;
}

/* completo: 0 TODO */
int32_t * NewMenu_parseGroups(const char * v) {
    J2CList * out = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(Str_split(v, ",")); j2c_iNone++) {
        const char * t = Str_split(v, ",")[j2c_iNone];
        {
        (t = Str_toLower(Str_trim(t)));
        if ((Str_len(t) == 0)) {
            continue;
        }
        if (((Str_eq(t, "bg") || Str_eq(t, "fundo")) || Str_eq(t, "background"))) {
            J2CList_add(out, J2C_box(24576));
        } else if ((Str_eq(t, "portrait") || Str_eq(t, "retrato"))) {
            {
            J2CList_add(out, J2C_box(24586));
            J2CList_add(out, J2C_box(24606));
            }
        } else if ((Str_eq(t, "stand") || Str_eq(t, "pose"))) {
            J2CList_add(out, J2C_box(24596));
        } else if ((Str_eq(t, "hud") || Str_eq(t, "info"))) {
            J2CList_add(out, J2C_box(24626));
        } else if ((Str_eq(t, "player") || Str_eq(t, "p1"))) {
            J2CList_add(out, J2C_box(24616));
        } else if ((Str_eq(t, "all") || Str_eq(t, "tudo"))) {
            {
            for (int32_t g = 24576; (g <= 24626); (g += 10)) {
                J2CList_add(out, J2C_box(g));
            }
            }
        } else {
            {
            {
                J2CExFrame j2c_tf1;
                static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
                J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
                if (setjmp(j2c_tf1.jb) == 0) {
                    J2CList_add(out, J2C_box(((int32_t)(J2C_parseIntRadix((const char *)(t), (int32_t)(10))))));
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
    int32_t * r = J2C_NEWARR(int32_t, J2CList_size(out));
    for (int32_t i = 0; (i < J2C_ALEN(r)); (i++)) {
        (r[i] = J2C_unboxi(J2CList_get(out, i)));
    }
    return r;
}

/* completo: 0 TODO */
void NewMenu_applyKey(Elem * e, const char * k, const char * v) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if (Str_eq(k, "type")) {
                (e->type = J2C_strkeep(Str_toLower(v)));
            } else if ((Str_eq(k, "file") || Str_eq(k, "image"))) {
                (e->file = J2C_strkeep(v));
            } else if ((Str_eq(k, "dir") || Str_eq(k, "folder"))) {
                (e->dir = J2C_strkeep(Str_replace(v, "\\", "/")));
            } else if (Str_eq(k, "text")) {
                (e->text = J2C_strkeep(v));
            } else if (Str_eq(k, "action")) {
                (e->action = J2C_strkeep(Str_toLower(v)));
            } else if (Str_eq(k, "layer")) {
                (e->layer = J2C_strkeep(Str_toLower(v)));
            } else if (Str_eq(k, "align")) {
                (e->align = J2C_strkeep(Str_toLower(v)));
            } else if (Str_eq(k, "valign")) {
                (e->valign = J2C_strkeep(Str_toLower(v)));
            } else if (Str_eq(k, "fit")) {
                (e->fit = J2C_strkeep(Str_toLower(v)));
            } else if (Str_eq(k, "font")) {
                (e->font = J2C_strkeep(v));
            } else if (Str_eq(k, "x")) {
                {
                (e->x = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                (e->hasX = true);
                }
            } else if (Str_eq(k, "y")) {
                {
                (e->y = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
                (e->hasY = true);
                }
            } else if (Str_eq(k, "ref")) {
                (e->ref = J2C_strkeep(Str_toLower(v)));
            } else if (Str_eq(k, "group")) {
                (e->group = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if (Str_eq(k, "actor")) {
                (e->actor = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if (Str_eq(k, "act")) {
                (e->act = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if (Str_eq(k, "atx")) {
                (e->atx = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if (Str_eq(k, "aty")) {
                (e->aty = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if ((Str_eq(k, "link") || Str_eq(k, "lnk"))) {
                (e->link = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if ((Str_eq(k, "lano") || Str_eq(k, "linkano"))) {
                (e->lano = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if (Str_eq(k, "prio")) {
                {
                (e->prioRaw = J2C_strkeep(Str_trim(v)));
                (e->hasPrio = true);
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_NumberFormatException };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        (e->z = ((int32_t)(J2C_parseIntRadix((const char *)(e->prioRaw), (int32_t)(10)))));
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
            } else if ((Str_eq(k, "z") || Str_eq(k, "order"))) {
                (e->z = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if ((Str_eq(k, "pac") || Str_eq(k, "anopac"))) {
                (e->actor = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if (Str_eq(k, "ano")) {
                (e->act = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if ((Str_eq(k, "repeat") || Str_eq(k, "tile"))) {
                {
                const char * t = Str_toLower(v);
                (e->repeat = J2C_strkeep((((Str_eq(t, "true") || Str_eq(t, "xy")) || Str_eq(t, "both")) ? "xy" : (Str_eq(t, "x") ? "x" : (Str_eq(t, "y") ? "y" : "")))));
                }
            } else if (Str_eq(k, "scrollx")) {
                (e->scrollx = ((float)(J2C_parseFloat((const char *)(v)))));
            } else if (Str_eq(k, "scrolly")) {
                (e->scrolly = ((float)(J2C_parseFloat((const char *)(v)))));
            } else if ((Str_eq(k, "parax") || Str_eq(k, "parallaxx"))) {
                (e->parax = ((float)(J2C_parseFloat((const char *)(v)))));
            } else if ((Str_eq(k, "paray") || Str_eq(k, "parallaxy"))) {
                (e->paray = ((float)(J2C_parseFloat((const char *)(v)))));
            } else if (Str_eq(k, "startx")) {
                (e->startx = ((float)(J2C_parseFloat((const char *)(v)))));
            } else if (Str_eq(k, "starty")) {
                (e->starty = ((float)(J2C_parseFloat((const char *)(v)))));
            } else if (Str_eq(k, "dx")) {
                (e->pdx = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if (Str_eq(k, "dy")) {
                (e->pdy = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if (Str_eq(k, "sx")) {
                (e->sx = fmax(1, fmin(1000, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))))));
            } else if (Str_eq(k, "sy")) {
                (e->sy = fmax(1, fmin(1000, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))))));
            } else if (Str_eq(k, "scale")) {
                (e->sx = (e->sy = fmax(1, fmin(1000, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))))));
            } else if (Str_eq(k, "visible")) {
                (e->pvisible = (!Str_eqIC(v, "false")));
            } else if ((Str_eq(k, "w") || Str_eq(k, "width"))) {
                (e->w = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if ((Str_eq(k, "h") || Str_eq(k, "height"))) {
                (e->h = ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))));
            } else if (Str_eq(k, "size")) {
                (e->size = fmax(4, fmin(120, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))))));
            } else if (Str_eq(k, "color")) {
                (e->color = NewMenu_parseColor(v, 0xFFFFFFFF));
            } else if (Str_eq(k, "outline")) {
                (e->outline = NewMenu_parseColor(v, 0xFF000000));
            } else if ((Str_eq(k, "outlinew") || Str_eq(k, "outlinewidth"))) {
                (e->outlineW = fmax(0, fmin(12, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))))));
            } else if (Str_eq(k, "alpha")) {
                (e->alpha = fmax(0, fmin(255, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10)))))));
            } else if (Str_eq(k, "pad")) {
                (e->pad = fmax(0, ((int32_t)(J2C_parseIntRadix((const char *)(v), (int32_t)(10))))));
            } else if (Str_eq(k, "bold")) {
                (e->bold = Str_eqIC(v, "true"));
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

void NewMenu_parseElements(const char * rel) {
    J2CList * list = J2CList_new();
    int32_t * hide = J2C_NEWARR(int32_t, 0);
    bool dp = true;
    bool db = true;
    bool hc = true;
    bool scan = false;
    bool fbDark = false;
    bool keepBase = false;
    const char * bgFile = "";
    const char * bgDir = "";
    J2CList * lines = Utility_cachedLines(rel);
    if ((lines != NULL)) {
        {
        Elem * cur = NULL;
        bool inOpt = false;
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
            const char * raw = (const char *)J2CList_get(lines, j2c_iNone);
            {
            const char * line = NewMenu_clean(raw);
            if ((Str_len(line) == 0)) {
                continue;
            }
            if ((Str_startsWith(line, "[") && Str_endsWith(line, "]"))) {
                {
                const char * n = Str_trim(Str_sub2(line, 1, (Str_len(line) - 1)));
                if (Str_eqIC(n, "options")) {
                    {
                    (inOpt = true);
                    (cur = NULL);
                    }
                } else {
                    {
                    (inOpt = false);
                    (cur = Elem_new());
                    (cur->name = n);
                    J2CList_add(list, (void *)(cur));
                    }
                }
                continue;
                }
            }
            int32_t eq = Str_indexOfC(line, '=');
            if ((eq < 0)) {
                continue;
            }
            const char * k = Str_toLower(Str_trim(Str_sub2(line, 0, eq)));
            const char * v = Str_trim(Str_sub(line, (eq + 1)));
            if (inOpt) {
                {
                if (Str_eq(k, "hide")) {
                    (hide = NewMenu_parseGroups(v));
                } else if (Str_eq(k, "defaultpads")) {
                    (dp = (!Str_eqIC(v, "false")));
                } else if (Str_eq(k, "defaultback")) {
                    (db = (!Str_eqIC(v, "false")));
                } else if (Str_eq(k, "confirmanim")) {
                    (hc = (!Str_eqIC(v, "show")));
                } else if (Str_eq(k, "scangroups")) {
                    (scan = Str_eqIC(v, "true"));
                } else if (Str_eq(k, "fallback")) {
                    (fbDark = (Str_eqIC(v, "dark") || Str_eqIC(v, "escuro")));
                } else if ((Str_eq(k, "background") || Str_eq(k, "bg"))) {
                    (bgFile = v);
                } else if ((Str_eq(k, "backgrounddir") || Str_eq(k, "bgdir"))) {
                    (bgDir = v);
                } else if ((Str_eq(k, "keepbase") || Str_eq(k, "keepbg"))) {
                    (keepBase = Str_eqIC(v, "true"));
                }
                }
            } else if ((cur != NULL)) {
                {
                NewMenu_applyKey(cur, k, v);
                }
            }
            }
        }
        }
    }
    if (((Str_len(bgFile) > 0) || (Str_len(bgDir) > 0))) {
        {
        J2CList * bg = J2CList_new();
        if ((!keepBase)) {
            {
            Elem * hideBase = Elem_new();
            (hideBase->name = "__bg_hide");
            (hideBase->type = "panel");
            (hideBase->ref = "bg.base");
            (hideBase->pvisible = false);
            J2CList_add(bg, (void *)(hideBase));
            }
        }
        if ((Str_len(bgFile) > 0)) {
            {
            Elem * img = Elem_new();
            (img->name = "__bg_image");
            (img->type = "image");
            (img->file = bgFile);
            (img->x = 0);
            (img->y = 0);
            (img->w = 480);
            (img->h = 320);
            (img->fit = "stretch");
            (img->layer = "back");
            J2CList_add(bg, (void *)(img));
            }
        }
        if ((Str_len(bgDir) > 0)) {
            {
            Elem * per = Elem_new();
            (per->name = "__bg_char");
            (per->type = "portrait");
            (per->dir = bgDir);
            (per->x = 0);
            (per->y = 0);
            (per->w = 480);
            (per->h = 320);
            (per->fit = "cover");
            (per->layer = "back");
            (per->noFallback = true);
            J2CList_add(bg, (void *)(per));
            }
        }
        J2CList_addAll(list, 0);
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        Elem * e = (Elem *)J2CList_get(list, j2c_iNone);
        {
        if (Str_eq(e->type, "button")) {
            {
            if ((Str_eq(e->action, "prev") || Str_eq(e->action, "left"))) {
                (e->action_code = NewMenu_BTN_PREV);
            } else if ((Str_eq(e->action, "next") || Str_eq(e->action, "right"))) {
                (e->action_code = NewMenu_BTN_NEXT);
            } else if ((Str_eq(e->action, "back") || Str_eq(e->action, "exit"))) {
                (e->action_code = NewMenu_BTN_BACK);
            } else if ((Str_eq(e->action, "confirm") || Str_eq(e->action, "ok"))) {
                (e->action_code = NewMenu_BTN_CONFIRM);
            }
            }
        }
        if ((Str_eq(e->type, "portrait") && Str_eq(e->fit, "stretch"))) {
            (e->fit = "contain");
        }
        }
    }
    J2CList * pl = J2CList_new();
    J2CList * ll = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        Elem * e = (Elem *)J2CList_get(list, j2c_iNone);
        {
        if ((!Str_eq(e->type, "panel"))) {
            continue;
        }
        if ((Str_len(e->ref) > 0)) {
            NewMenu_resolveRef(e);
        }
        if ((e->group < 0)) {
            continue;
        }
        if (((e->link >= 0) || (e->lano >= 0))) {
            J2CList_add(ll, (void *)(e));
        } else {
            J2CList_add(pl, (void *)(e));
        }
        }
    }
    (NewMenu_panels = (Elem * *)J2CList_toArray(pl));
    (NewMenu_linkPanels = (Elem * *)J2CList_toArray(ll));
    Elem * * old = NewMenu_elems;
    (NewMenu_elems = (Elem * *)J2CList_toArray(list));
    (NewMenu_hideGroups = hide);
    (NewMenu_optDefaultPads = dp);
    (NewMenu_optDefaultBack = db);
    (NewMenu_optHideOnConfirm = hc);
    (NewMenu_optScanGroups = scan);
    (NewMenu_optFallbackDark = fbDark);
    NewMenu_buildInline(list);
    NewMenu_retire(old);
}

/* completo: 0 TODO */
bool NewMenu_elemVisible(void) {
    TCB * t = NewMenu_tcb;
    if (((t == NULL) || (t->_work == NULL))) {
        return false;
    }
    int32_t md = t->md;
    return ((((md == 1014) || (md == 1016)) || (md == 1017)) || (md == 1018));
}

/* completo: 0 TODO */
bool NewMenu_hideState(void) {
    TCB * t = NewMenu_tcb;
    if (((t == NULL) || (t->_work == NULL))) {
        return false;
    }
    int32_t md = t->md;
    if ((md == 1016)) {
        return NewMenu_optHideOnConfirm;
    }
    return (((((md == 1012) || (md == 1013)) || (md == 1014)) || (md == 1017)) || (md == 1018));
}

/* completo: 0 TODO */
void NewMenu_resolveRef(Elem * e) {
    int32_t dot = Str_lastIndexOf(e->ref, ".l");
    if (((dot > 0) && ((dot + 2) < Str_len(e->ref)))) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_NumberFormatException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                int32_t n = ((int32_t)(J2C_parseIntRadix((const char *)(Str_sub(e->ref, (dot + 2))), (int32_t)(10))));
                if ((n >= 0)) {
                    {
                    if ((e->link < 0)) {
                        (e->link = n);
                    }
                    (e->ref = J2C_strkeep(Str_sub2(e->ref, 0, dot)));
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
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(NewMenu_CATALOG); j2c_iNone++) {
        void * * c = NewMenu_CATALOG[j2c_iNone];
        {
        if ((!((const char *)(c[0])))) {
            continue;
        }
        if ((e->group < 0)) {
            (e->group = ((int32_t)(J2C_unboxi(((void *)(c[1]))))));
        }
        if ((e->actor < 0)) {
            (e->actor = ((int32_t)(J2C_unboxi(((void *)(c[2]))))));
        }
        if ((e->act < 0)) {
            (e->act = ((int32_t)(J2C_unboxi(((void *)(c[3]))))));
        }
        if ((e->atx == NewMenu_NONE)) {
            (e->atx = ((int32_t)(J2C_unboxi(((void *)(c[4]))))));
        }
        return;
        }
    }
}

/* completo: 0 TODO */
int32_t NewMenu_groupOf(ObjReq * o) {
    ObjReq * r = ((o->parent != NULL) ? o->parent : o);
    return (r->iTaskPrio / 13);
}

Elem * NewMenu_matchPanel(ObjReq * root, int32_t group) {
    Elem * * pl = NewMenu_panels;
    for (int32_t i = (J2C_ALEN(pl) - 1); (i >= 0); (i--)) {
        {
        Elem * e = pl[i];
        if ((e->group != group)) {
            continue;
        }
        if (((e->actor >= 0) && (e->actor != root->acttype))) {
            continue;
        }
        if (((e->act >= 0) && (e->act != root->ano))) {
            continue;
        }
        if (((e->atx != NewMenu_NONE) && (e->atx != (((root->valueAnchorX != INT32_MIN) ? root->valueAnchorX : root->x) >> 16)))) {
            continue;
        }
        if (((e->aty != NewMenu_NONE) && (e->aty != (root->y >> 16)))) {
            continue;
        }
        return e;
        }
    }
    return NULL;
}

Elem * NewMenu_matchLink(ObjReq * o) {
    Elem * * lp = NewMenu_linkPanels;
    ObjReq * par = o->parent;
    if (((par == NULL) || (J2C_ALEN(lp) == 0))) {
        return NULL;
    }
    int32_t group = NewMenu_groupOf(o);
    int32_t idx = (-1);
    for (int32_t i = 0; ((i < par->iLinkNum) && (i < J2C_ALEN(par->lnk))); (i++)) {
        {
        if ((par->lnk[i] == o)) {
            {
            (idx = i);
            break;
            }
        }
        }
    }
    for (int32_t i = (J2C_ALEN(lp) - 1); (i >= 0); (i--)) {
        {
        Elem * e = lp[i];
        if ((e->group != group)) {
            continue;
        }
        if (((e->actor >= 0) && (e->actor != par->acttype))) {
            continue;
        }
        if (((e->act >= 0) && (e->act != par->ano))) {
            continue;
        }
        if (((e->atx != NewMenu_NONE) && (e->atx != (((par->valueAnchorX != INT32_MIN) ? par->valueAnchorX : par->x) >> 16)))) {
            continue;
        }
        if (((e->aty != NewMenu_NONE) && (e->aty != (par->y >> 16)))) {
            continue;
        }
        if (((e->link >= 0) && (e->link != idx))) {
            continue;
        }
        if (((e->lano >= 0) && (e->lano != o->ano))) {
            continue;
        }
        return e;
        }
    }
    return NULL;
}

Rec * NewMenu_linkRecOf(ObjReq * o) {
    if ((J2CMap_size(NewMenu_lrecs) == 0)) {
        return NULL;
    }
    ObjReq * q = o;
    for (int32_t i = 0; ((i < 4) && (q != NULL)); (i++), (q = q->parent)) {
        {
        Rec * r = (Rec *)J2CMap_get(NewMenu_lrecs, q);
        if ((r != NULL)) {
            return r;
        }
        }
    }
    return NULL;
}

bool NewMenu_linkHidden(ObjReq * o) {
    if ((J2CMap_size(NewMenu_hiddenLinks) == 0)) {
        return false;
    }
    ObjReq * q = o;
    for (int32_t i = 0; ((i < 4) && (q != NULL)); (i++), (q = q->parent)) {
        {
        if (J2CMap_has(NewMenu_hiddenLinks, q)) {
            return true;
        }
        }
    }
    return false;
}

/* completo: 0 TODO */
void NewMenu_beginObjects(ObjReq * * tab, int32_t n) {
    NewMenu_beginObjectsCore(tab, n);
    NewMenu_scanArrows(tab, n);
    NewMenu_prepareInline(tab, n);
}

void NewMenu_beginObjectsCore(ObjReq * * tab, int32_t n) {
    NewMenu_endObjects();
    (NewMenu_arrowPrev = NULL);
    (NewMenu_arrowNext = NULL);
    J2CMap_clear(NewMenu_hiddenRoots);
    J2CMap_clear(NewMenu_hiddenLinks);
    J2CMap_clear(NewMenu_lrecs);
    J2CMap_clear(NewMenu_recs);
    if ((!NewMenu_enabled())) {
        {
        (NewMenu_hideNow = false);
        (NewMenu_optScanGroupsNow = false);
        return;
        }
    }
    bool st = NewMenu_hideState();
    (NewMenu_hideNow = ((J2C_ALEN(NewMenu_hideGroups) > 0) && st));
    (NewMenu_optScanGroupsNow = (NewMenu_optScanGroups && st));
    Elem * * pl = NewMenu_panels;
    Elem * * lpl = NewMenu_linkPanels;
    if (((((J2C_ALEN(pl) == 0) && (J2C_ALEN(lpl) == 0)) || (!NewMenu_panelState())) || (tab == NULL))) {
        return;
    }
    if ((J2C_ALEN(lpl) > 0)) {
        {
        for (int32_t i = 0; (i < n); (i++)) {
            {
            ObjReq * o = tab[i];
            if ((((o == NULL) || (o->parent == NULL)) || J2CMap_has(NewMenu_lrecs, o))) {
                continue;
            }
            Elem * lp = NewMenu_matchLink(o);
            if ((lp == NULL)) {
                continue;
            }
            Rec * lr = Rec_new();
            (lr->p = lp);
            (lr->ax = o->x);
            (lr->ay = o->y);
            J2CMap_put(NewMenu_lrecs, o, lr);
            if ((!lp->pvisible)) {
                J2CMap_put(NewMenu_hiddenLinks, o, (void *)1);
            }
            }
        }
        }
    }
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if ((o == NULL)) {
            continue;
        }
        ObjReq * root = ((o->parent != NULL) ? o->parent : o);
        if (J2CMap_has(NewMenu_recs, root)) {
            continue;
        }
        Elem * p = NewMenu_matchPanel(root, NewMenu_groupOf(o));
        if ((p == NULL)) {
            continue;
        }
        Rec * r = Rec_new();
        (r->p = p);
        (r->ax = root->x);
        (r->ay = root->y);
        (r->zx = root->iXZoomObj);
        (r->zy = root->iYZoomObj);
        (r->zeroOff = ((root->valueAnchorX != INT32_MIN) ? (root->x - root->valueAnchorX) : 0));
        J2CMap_put(NewMenu_recs, root, r);
        if ((!p->pvisible)) {
            J2CMap_put(NewMenu_hiddenRoots, root, (void *)1);
        }
        }
    }
    if (((J2CMap_size(NewMenu_recs) == 0) && (J2CMap_size(NewMenu_lrecs) == 0))) {
        return;
    }
    NewMenu_applyZ(tab, n);
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if ((o == NULL)) {
            continue;
        }
        ObjReq * root = ((o->parent != NULL) ? o->parent : o);
        Rec * r = (Rec *)J2CMap_get(NewMenu_recs, root);
        if (((r != NULL) && (!r->p->pvisible))) {
            continue;
        }
        Rec * lr = NewMenu_linkRecOf(o);
        if (((lr != NULL) && (!lr->p->pvisible))) {
            continue;
        }
        if (((r == NULL) && (lr == NULL))) {
            continue;
        }
        if ((NewMenu_savedN == J2C_ALEN(NewMenu_savedObj))) {
            {
            (NewMenu_savedObj = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
            (NewMenu_savedX = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
            (NewMenu_savedY = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
            }
        }
        (NewMenu_savedObj[NewMenu_savedN] = o);
        (NewMenu_savedX[NewMenu_savedN] = o->x);
        (NewMenu_savedY[NewMenu_savedN] = o->y);
        (NewMenu_savedN++);
        if ((r != NULL)) {
            {
            Elem * p = r->p;
            int32_t nax = ((p->hasX ? ((p->x << 16) + r->zeroOff) : r->ax) + (p->pdx << 16));
            int32_t nay = ((p->hasY ? (p->y << 16) : r->ay) + (p->pdy << 16));
            (o->x = (nax + ((int32_t)(((((int64_t)((o->x - r->ax))) * p->sx) / 100LL)))));
            (o->y = (nay + ((int32_t)(((((int64_t)((o->y - r->ay))) * p->sy) / 100LL)))));
            if (((o == root) && ((p->sx != 100) || (p->sy != 100)))) {
                {
                if ((NewMenu_savedRn == J2C_ALEN(NewMenu_savedRoot))) {
                    {
                    (NewMenu_savedRoot = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
                    (NewMenu_savedZx = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
                    (NewMenu_savedZy = J2C_TODO("metodo de objeto sem tipo", "copyOf"));
                    }
                }
                (NewMenu_savedRoot[NewMenu_savedRn] = root);
                (NewMenu_savedZx[NewMenu_savedRn] = root->iXZoomObj);
                (NewMenu_savedZy[NewMenu_savedRn] = root->iYZoomObj);
                (NewMenu_savedRn++);
                int32_t zx = ((root->iXZoomObj > 0) ? root->iXZoomObj : 100);
                int32_t zy = ((root->iYZoomObj > 0) ? root->iYZoomObj : 100);
                (root->iXZoomObj = fmax(1, ((zx * p->sx) / 100)));
                (root->iYZoomObj = fmax(1, ((zy * p->sy) / 100)));
                }
            }
            }
        }
        if ((lr != NULL)) {
            {
            (o->x += (lr->p->pdx << 16));
            (o->y += (lr->p->pdy << 16));
            }
        }
        }
    }
}

void NewMenu_applyZ(ObjReq * * tab, int32_t n) {
    bool any = NewMenu_anyZ(NewMenu_recs) || NewMenu_anyZ(NewMenu_lrecs);
    if ((((!any) || (n < 2)) || (n > J2C_ALEN(tab)))) {
        return;
    }
    int32_t * key = J2C_NEWARR(int32_t, n);
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if ((o == NULL)) {
            return;
        }
        ObjReq * root = ((o->parent != NULL) ? o->parent : o);
        Rec * r = (Rec *)J2CMap_get(NewMenu_recs, root);
        Rec * lr = NewMenu_linkRecOf(o);
        int32_t z = 0;
        if (((r != NULL) && r->p->pvisible)) {
            (z += r->p->z);
        }
        if (((lr != NULL) && lr->p->pvisible)) {
            (z += lr->p->z);
        }
        (key[i] = ((o->prio - o->iActPrio) + z));
        }
    }
    for (int32_t i = 1; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        int32_t k = key[i];
        int32_t j = (i - 1);
        while (((j >= 0) && (key[j] > k))) {
            {
            (tab[(j + 1)] = tab[j]);
            (key[(j + 1)] = key[j]);
            (j--);
            }
        }
        (tab[(j + 1)] = o);
        (key[(j + 1)] = k);
        }
    }
}

/* completo: 0 TODO */
void NewMenu_endObjects(void) {
    for (int32_t i = 0; (i < NewMenu_savedN); (i++)) {
        {
        (NewMenu_savedObj[i]->x = NewMenu_savedX[i]);
        (NewMenu_savedObj[i]->y = NewMenu_savedY[i]);
        (NewMenu_savedObj[i] = NULL);
        }
    }
    (NewMenu_savedN = 0);
    for (int32_t i = 0; (i < NewMenu_savedRn); (i++)) {
        {
        (NewMenu_savedRoot[i]->iXZoomObj = NewMenu_savedZx[i]);
        (NewMenu_savedRoot[i]->iYZoomObj = NewMenu_savedZy[i]);
        (NewMenu_savedRoot[i] = NULL);
        }
    }
    (NewMenu_savedRn = 0);
}

/* completo: 0 TODO */
bool NewMenu_panelState(void) {
    TCB * t = NewMenu_tcb;
    if (((t == NULL) || (t->_work == NULL))) {
        return false;
    }
    int32_t md = t->md;
    return ((((((md == 1012) || (md == 1013)) || (md == 1014)) || (md == 1016)) || (md == 1017)) || (md == 1018));
}

bool NewMenu_hides(ObjReq * o) {
    if (((((!NewMenu_hideNow) && (!NewMenu_optScanGroupsNow)) && (J2CMap_size(NewMenu_hiddenRoots) == 0)) && (J2CMap_size(NewMenu_hiddenLinks) == 0))) {
        return false;
    }
    if (((!(J2CMap_size(NewMenu_hiddenRoots) == 0)) && J2CMap_has(NewMenu_hiddenRoots, ((o->parent != NULL) ? o->parent : o)))) {
        return true;
    }
    if (NewMenu_linkHidden(o)) {
        return true;
    }
    if (((!NewMenu_hideNow) && (!NewMenu_optScanGroupsNow))) {
        return false;
    }
    int32_t p = NewMenu_groupOf(o);
    if (NewMenu_optScanGroupsNow) {
        {
        NewMenu_noteGroup(p);
        NewMenu_noteObj(o, p);
        }
    }
    if ((!NewMenu_hideNow)) {
        return false;
    }
    int32_t * hg = NewMenu_hideGroups;
    for (int32_t i = 0; (i < J2C_ALEN(hg)); (i++)) {
        if ((hg[i] == p)) {
            return true;
        }
    }
    return false;
}

/* completo: 0 TODO */
void NewMenu_noteObj(ObjReq * o, int32_t group) {
    ObjReq * r = ((o->parent != NULL) ? o->parent : o);
    const char * key = J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(Str_valueOfI((int32_t)(group)), "/"), Str_valueOfI((int32_t)(r->acttype))), "/"), Str_valueOfI((int32_t)(r->ano))), "/"), Str_valueOfI((int32_t)((o->prio - o->iActPrio))));
    if ((!J2CList_add(NewMenu_seenObjs, (void *)(J2C_strkeep(key))))) {
        return;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    FileWriter * w = FileWriter_newAppend(File_new2(Utility_getFile("Config/select"), "groups.txt"), true);
    FileWriter_write(w, J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("obj group=", Str_valueOfI((int32_t)(group))), " pac="), Str_valueOfI((int32_t)(r->acttype))), " ano="), Str_valueOfI((int32_t)(r->ano))), " prio(chave)="), Str_valueOfI((int32_t)((o->prio - o->iActPrio)))), "\n"));
    FileWriter_close(w);
}

/* completo: 0 TODO */
void NewMenu_noteGroup(int32_t p) {
    if ((p < 0)) {
        return;
    }
    if ((!J2CList_add(NewMenu_seenGroups, J2C_box(p)))) {
        return;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    FileWriter * w = FileWriter_newAppend(File_new2(Utility_getFile("Config/select"), "groups.txt"), true);
    FileWriter_write(w, J2C_concat(J2C_concat("group ", Str_valueOfI((int32_t)(p))), " visto na tela de selecao\n"));
    FileWriter_close(w);
}

/* completo: 0 TODO */
bool NewMenu_arrowFollows(bool next) {
    return NewMenu_enabled();
}

void NewMenu_scanArrows(ObjReq * * tab, int32_t n) {
    (NewMenu_arrowPrev = NULL);
    (NewMenu_arrowNext = NULL);
    (NewMenu_storeRect = NULL);
    if ((((tab == NULL) || (!NewMenu_enabled())) || (!NewMenu_elemVisible()))) {
        return;
    }
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if (((((o == NULL) || (o->parent != NULL)) || (o->acttype != 0)) || (((o->ano != 27) && (o->ano != 29)) && (o->ano != 302)))) {
            continue;
        }
        if ((NewMenu_groupOf(o) != 24576)) {
            continue;
        }
        if (J2CMap_has(NewMenu_hiddenRoots, o)) {
            continue;
        }
        int32_t kind = ((o->ano == 302) ? 2 : ((o->ano == 29) ? 1 : 0));
        if (NewMenu_hideNow) {
            {
            bool hid = false;
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(NewMenu_hideGroups); j2c_iNone++) {
                int32_t g = NewMenu_hideGroups[j2c_iNone];
                if ((g == 24576)) {
                    (hid = true);
                }
            }
            if (hid) {
                continue;
            }
            }
        }
        Elem * p = NewMenu_matchPanel(o, 24576);
        NewMenu_noteArrow(o, ((p != NULL) ? p->pad : 0), kind);
        }
    }
}

/* completo: 0 TODO */
void NewMenu_noteArrow(ObjReq * root, int32_t pad, int32_t kind) {
    TCBManajer * m = NewMenu_mgr;
    if ((m == NULL)) {
        return;
    }
    int32_t zx = ((root->iXZoomObj > 0) ? root->iXZoomObj : 100);
    int32_t zy = ((root->iYZoomObj > 0) ? root->iYZoomObj : 100);
    int32_t * sz;
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (sz = TCBManajer_getPanelSizeExact__1(m, root, ((root->iXZoom * zx) / 100), ((root->iYZoom * zy) / 100)));
    if ((((sz == NULL) || (sz[0] <= 0)) || (sz[1] <= 0))) {
        return;
    }
    int32_t x = ((root->x >> 16) + ((root->ox * zx) / 100));
    int32_t y = ((root->y >> 16) + ((root->oy * zy) / 100));
    int32_t * r = J2C_ARRLIT(int32_t, 4, (x - pad), (y - pad), (sz[0] + (pad * 2)), (sz[1] + (pad * 2)));
    if ((kind == 2)) {
        (NewMenu_storeRect = r);
    } else if ((kind == 1)) {
        (NewMenu_arrowNext = r);
    } else {
        (NewMenu_arrowPrev = r);
    }
}

/* completo: 0 TODO */
bool NewMenu_customPads(void) {
    return (NewMenu_enabled() && (!NewMenu_optDefaultPads));
}

/* completo: 0 TODO */
bool NewMenu_noBackZone(void) {
    return (NewMenu_enabled() && (!NewMenu_optDefaultBack));
}

/* completo: 0 TODO */
bool NewMenu_consumeConfirm(void) {
    bool c = NewMenu_confirmFlag;
    (NewMenu_confirmFlag = false);
    return c;
}

/* completo: 0 TODO */
void NewMenu_trackTouch(void) {
    TCB * t = NewMenu_tcb;
    if (((t == NULL) || (t->md != 1014))) {
        (NewMenu_btnPrevStatus = TCBManajer_TouchesStatus[0]);
    }
}

/* parcial: 1 TODO */
bool NewMenu_inRect(Elem * e, int32_t x, int32_t y) {
    int32_t w = e->w;
    int32_t h = e->h;
    if (((w <= 0) || (h <= 0))) {
        {
        AndroidGLTexture * t = J2C_TODO("campo inexistente", "Entry.tex");
        if ((t != NULL)) {
            {
            if ((w <= 0)) {
                (w = AndroidGLTexture_GetWidth(t));
            }
            if ((h <= 0)) {
                (h = AndroidGLTexture_GetHeight(t));
            }
            }
        }
        }
    }
    if (((w <= 0) || (h <= 0))) {
        return false;
    }
    return ((((x >= (e->x - e->pad)) && (x < ((e->x + w) + e->pad))) && (y >= (e->y - e->pad))) && (y < ((e->y + h) + e->pad)));
}

/* completo: 0 TODO */
int32_t NewMenu_button(int32_t x, int32_t y, int32_t status, bool blocked) {
    (NewMenu_confirmFlag = false);
    int32_t prev = NewMenu_btnPrevStatus;
    (NewMenu_btnPrevStatus = status);
    if (((((!NewMenu_enabled()) || blocked) || (status == 0)) || (prev != 0))) {
        return NewMenu_BTN_NONE;
    }
    int32_t * ap = NewMenu_arrowPrev;
    int32_t * an = NewMenu_arrowNext;
    if ((((((ap != NULL) && (x >= ap[0])) && (x < (ap[0] + ap[2]))) && (y >= ap[1])) && (y < (ap[1] + ap[3])))) {
        return NewMenu_BTN_PREV;
    }
    if ((((((an != NULL) && (x >= an[0])) && (x < (an[0] + an[2]))) && (y >= an[1])) && (y < (an[1] + an[3])))) {
        return NewMenu_BTN_NEXT;
    }
    int32_t * sr = NewMenu_storeRect;
    if ((((((sr != NULL) && (x >= sr[0])) && (x < (sr[0] + sr[2]))) && (y >= sr[1])) && (y < (sr[1] + sr[3])))) {
        return NewMenu_BTN_STORE;
    }
    Elem * * el = NewMenu_elems;
    for (int32_t i = (J2C_ALEN(el) - 1); (i >= 0); (i--)) {
        {
        Elem * e = el[i];
        if (((e->action_code == NewMenu_BTN_NONE) || (!Str_eq(e->type, "button")))) {
            continue;
        }
        if (NewMenu_inRect(e, x, y)) {
            {
            if ((e->action_code == NewMenu_BTN_CONFIRM)) {
                (NewMenu_confirmFlag = true);
            }
            return e->action_code;
            }
        }
        }
    }
    return NewMenu_BTN_NONE;
}

/* completo: 0 TODO */
void NewMenu_drawElements(GlobalWork * gw, bool back) {
    Elem * * el = NewMenu_elems;
    if (((J2C_ALEN(el) == 0) || (!NewMenu_elemVisible()))) {
        return;
    }
    GL10 * gl = gw->gl;
    if (NewMenu_texturesDirty) {
        {
        (NewMenu_texturesDirty = false);
        NewMenu_clearTextures();
        }
    }
    NewMenu_drainGraveyard(gl);
    Graphics2D * g = Graphics2D_getInstance();
    int32_t ox = gw->iScreenDrawOffsetX;
    int32_t oy = gw->iScreenDrawOffsetY;
    int32_t * loads = J2C_ARRLIT(int32_t, 1, 0);
    int64_t now = J2C_millis();
    bool any = false;
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(el); j2c_iNone++) {
        Elem * e = el[j2c_iNone];
        {
        if (((Str_eq(e->type, "panel") || Str_eq(e->type, "ano")) || (Str_eq(e->layer, "back") != back))) {
            continue;
        }
        if ((e->hasPrio && NewMenu_inlineHandled)) {
            continue;
        }
        if ((!any)) {
            {
            Graphics2D_clearMatrix(g, gl);
            Graphics2D_drawMode(g, gl, 0);
            (any = true);
            }
        }
        NewMenu_drawOne(gw, gl, g, e, ox, oy, loads, now);
        }
    }
    if (any) {
        {
        Graphics2D_setColorGl(g, gl, 255, 255, 255, 255);
        Graphics2D_clearMatrix(g, gl);
        Graphics2D_drawMode(g, gl, 0);
        }
    }
    if ((!back)) {
        (NewMenu_inlineHandled = false);
    }
}

/* completo: 0 TODO */
void NewMenu_drawOne(GlobalWork * gw, GL10 * gl, Graphics2D * g, Elem * e, int32_t ox, int32_t oy, int32_t * loads, int64_t now) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            Graphics2D_setColorGl(g, gl, 255, 255, 255, e->alpha);
            if (Str_eq(e->type, "text")) {
                NewMenu_drawText(gl, g, e, ox, oy, loads, gw);
            } else if (Str_eq(e->type, "portrait")) {
                NewMenu_drawPortrait(gl, g, e, ox, oy, loads, now);
            } else {
                NewMenu_drawImage(gl, g, e, ox, oy, loads, now);
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                J2C_ex_printStackTrace(t);
            }
        }
    }
}

void NewMenu_buildInline(J2CList * list) {
    J2CList * il = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(list); j2c_iNone++) {
        Elem * e = (Elem *)J2CList_get(list, j2c_iNone);
        {
        if ((Str_eq(e->type, "panel") || (!e->hasPrio))) {
            continue;
        }
        /* J2C_REVIEW: try/catch aproximado */
        (e->prioKey = ((int32_t)(strtol((const char *)(Str_trim(e->prioRaw)), NULL, (int)(10)))));
        J2C_TODO("try/catch não traduzido", "Throwable");
        if ((!Str_eq(e->type, "ano"))) {
            J2CList_add(il, (void *)(e));
        }
        }
    }
    for (int32_t i = 1; (i < J2CList_size(il)); (i++)) {
        {
        Elem * e = ((Elem *)(J2CList_get(il, i)));
        int32_t j = (i - 1);
        while (((j >= 0) && (((Elem *)(J2CList_get(il, j)))->prioKey > e->prioKey))) {
            {
            J2CList_set(il, (j + 1), (void *)(((Elem *)(J2CList_get(il, j)))));
            (j--);
            }
        }
        J2CList_set(il, (j + 1), (void *)(e));
        }
    }
    (NewMenu_inlineEls = (Elem * *)J2CList_toArray(il));
}

void NewMenu_prepareInline(ObjReq * * tab, int32_t n) {
    (NewMenu_inlineOn = false);
    (NewMenu_inlineNext = 0);
    (NewMenu_inlineHandled = false);
    Elem * * il = NewMenu_inlineEls;
    if (((((((J2C_ALEN(il) == 0) || (tab == NULL)) || (n <= 0)) || (n > J2C_ALEN(tab))) || (!NewMenu_enabled())) || (!NewMenu_elemVisible()))) {
        return;
    }
    if ((J2C_ALEN(NewMenu_inlineKeys) < n)) {
        (NewMenu_inlineKeys = J2C_NEWARR(int32_t, (n + 64)));
    }
    int32_t last = INT32_MIN;
    for (int32_t i = 0; (i < n); (i++)) {
        {
        ObjReq * o = tab[i];
        if ((o != NULL)) {
            {
            ObjReq * root = ((o->parent != NULL) ? o->parent : o);
            Rec * r = (Rec *)J2CMap_get(NewMenu_recs, root);
            Rec * lr = NewMenu_linkRecOf(o);
            int32_t z = 0;
            if (((r != NULL) && r->p->pvisible)) {
                (z += r->p->z);
            }
            if (((lr != NULL) && lr->p->pvisible)) {
                (z += lr->p->z);
            }
            (last = ((o->prio - o->iActPrio) + z));
            }
        }
        (NewMenu_inlineKeys[i] = last);
        }
    }
    (NewMenu_inlineOn = true);
    (NewMenu_inlineHandled = true);
}

/* completo: 0 TODO */
void NewMenu_drawInline(GlobalWork * gw, int32_t idx) {
    if ((!NewMenu_inlineOn)) {
        return;
    }
    Elem * * il = NewMenu_inlineEls;
    if (((NewMenu_inlineNext >= J2C_ALEN(il)) || (il[NewMenu_inlineNext]->prioKey >= NewMenu_inlineKeys[idx]))) {
        return;
    }
    NewMenu_drawInlineRun(gw, NewMenu_inlineKeys[idx]);
}

/* completo: 0 TODO */
void NewMenu_drawInlineRest(GlobalWork * gw) {
    if ((!NewMenu_inlineOn)) {
        return;
    }
    NewMenu_drawInlineRun(gw, Integer_MAX_VALUE);
    (NewMenu_inlineOn = false);
}

/* completo: 0 TODO */
void NewMenu_drawInlineRun(GlobalWork * gw, int32_t key) {
    Elem * * il = NewMenu_inlineEls;
    if (((gw == NULL) || (gw->gl == NULL))) {
        return;
    }
    GL10 * gl = gw->gl;
    Graphics2D * g = Graphics2D_getInstance();
    int32_t ox = gw->iScreenDrawOffsetX;
    int32_t oy = gw->iScreenDrawOffsetY;
    int32_t * loads = J2C_ARRLIT(int32_t, 1, 0);
    int64_t now = J2C_millis();
    bool started = false;
    while (((NewMenu_inlineNext < J2C_ALEN(il)) && (il[NewMenu_inlineNext]->prioKey < key))) {
        {
        Elem * e = il[(NewMenu_inlineNext++)];
        if ((!started)) {
            {
            Graphics2D_clearMatrix(g, gl);
            Graphics2D_drawMode(g, gl, 0);
            (started = true);
            }
        }
        NewMenu_drawOne(gw, gl, g, e, ox, oy, loads, now);
        }
    }
    if (started) {
        {
        Graphics2D_setColorGl(g, gl, 255, 255, 255, 255);
        Graphics2D_clearMatrix(g, gl);
        Graphics2D_drawMode(g, gl, 0);
        }
    }
}

/* completo: 0 TODO */
const char * NewMenu_anoProblem(TCBManajer * m, int32_t pac, int32_t ano) {
    if ((((m->ChrGameData == NULL) || (pac < 0)) || (pac >= J2C_ALEN(m->ChrGameData)))) {
        return J2C_concat("pac fora de 0..", Str_valueOfI((int32_t)((((m->ChrGameData == NULL) ? 0 : J2C_ALEN(m->ChrGameData)) - 1))));
    }
    GameData * gd = m->ChrGameData[pac];
    if ((gd == NULL)) {
        return "pac nao carregado agora";
    }
    int8_t * d = GameData_getData(gd, 3);
    if (((d == NULL) || (J2C_ALEN(d) < 8))) {
        return "pac sem .dac";
    }
    int32_t cnt = ((int16_t)((((d[3] & 255) << 8) | (d[2] & 255))));
    if (((ano < 0) || (ano >= cnt))) {
        return J2C_concat("ano fora de 0..", Str_valueOfI((int32_t)((cnt - 1))));
    }
    int32_t off = ((int16_t)((((d[5] & 255) << 8) | (d[4] & 255))));
    int32_t idx = ((ano * 2) + off);
    if (((idx < 0) || ((idx + 1) >= J2C_ALEN(d)))) {
        return "ano fora do arquivo";
    }
    if ((((int16_t)((((d[(idx + 1)] & 255) << 8) | (d[idx] & 255)))) == (-1))) {
        return "ano vazio neste pac";
    }
    return NULL;
}

/* completo: 0 TODO */
bool NewMenu_anoValid(TCBManajer * m, int32_t pac, int32_t ano) {
    return (NewMenu_anoProblem(m, pac, ano) == NULL);
}

/* parcial: 5 TODO */
void NewMenu_dumpPacs(GlobalWork * gw, TCBManajer * m) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    J2CSB * sb = J2CSB_new();
    for (int32_t pac = 0; (pac < J2C_ALEN(m->ChrGameData)); (pac++)) {
        {
        GameData * gd = m->ChrGameData[pac];
        if (((gd == NULL) || (GameData_getData(gd, 3) == NULL))) {
            continue;
        }
        const char * nm = "";
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        (nm = j2c_virt_GetResName2_3((void *)(m), gw, pac, TCBManajer_LoadData[pac]));
        int8_t * d = GameData_getData(gd, 3);
        int32_t cnt = ((int16_t)((((d[3] & 255) << 8) | (d[2] & 255))));
        J2C_TODO("metodo de objeto sem tipo", "append");
        int32_t start = (-1);
        for (int32_t a = 0; (a <= cnt); (a++)) {
            {
            bool ok = ((a < cnt) && NewMenu_anoValid(m, pac, a));
            if ((ok && (start < 0))) {
                (start = a);
            }
            if (((!ok) && (start >= 0))) {
                {
                J2C_TODO("String.append");
                (start = (-1));
                }
            }
            }
        }
        J2CSB_append(sb, '\n');
        }
    }
    FileWriter * w = FileWriter_newAppend(File_new2(NewMenu_selectDirFile(), "pacs.txt"), false);
    FileWriter_write(w, J2CSB_str(sb));
    FileWriter_close(w);
}

/* completo: 0 TODO */
void NewMenu_dbg(const char * msg) {
    if ((!NewMenu_optScanGroups)) {
        return;
    }
    if ((!J2CList_add(NewMenu_seenDbg, (void *)(J2C_strkeep(msg))))) {
        return;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    FileWriter * w = FileWriter_newAppend(File_new2(NewMenu_selectDirFile(), "debug.txt"), true);
    FileWriter_write(w, J2C_concat(msg, "\n"));
    FileWriter_close(w);
}

/* completo: 0 TODO */
bool NewMenu_anoAlive(Elem * e) {
    TCB * t = e->anoTcb;
    if ((((t == NULL) || (!t->act)) || (t->prio != e->anoGroup))) {
        return false;
    }
    return ((t->obj == NULL) || ((t->obj->acttype == e->anoPac) && (t->obj->ano == e->anoAno)));
}

/* completo: 0 TODO */
void NewMenu_anoKill(GlobalWork * gw, Elem * e) {
    TCB * t = e->anoTcb;
    (e->anoTcb = NULL);
    TCBManajer * m = NewMenu_mgr;
    if (((t == NULL) || (m == NULL))) {
        return;
    }
    if ((t->act && (t->prio == e->anoGroup))) {
        {
        (t->act = false);
        if ((t->obj != NULL)) {
            {
            TCBManajer__KillObj(m, gw, t->obj);
            (t->obj = NULL);
            }
        }
        }
    }
}

/* completo: 0 TODO */
bool NewMenu_isBound(TCB * t) {
    return ((t != NULL) && (t == NewMenu_tcb));
}

/* completo: 0 TODO */
bool NewMenu_hasAnos(void) {
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(NewMenu_elems); j2c_iNone++) {
        Elem * e = NewMenu_elems[j2c_iNone];
        if (((e->anoTcb != NULL) && Str_eq(e->type, "ano"))) {
            return true;
        }
    }
    return (!(J2CList_size(NewMenu_staleAnos) == 0));
}

/* completo: 0 TODO */
void NewMenu_logic(GlobalWork * gw, int32_t md) {
    TCBManajer * m = NewMenu_mgr;
    if (((gw == NULL) || (m == NULL))) {
        return;
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(NewMenu_staleAnos); j2c_iNone++) {
        Elem * e = (Elem *)J2CList_get(NewMenu_staleAnos, j2c_iNone);
        NewMenu_anoKill(gw, e);
    }
    J2CList_clear(NewMenu_staleAnos);
    bool on = (NewMenu_enabled() && ((((md == 1014) || (md == 1016)) || (md == 1017)) || (md == 1018)));
    if ((!on)) {
        (NewMenu_pacsDumped = false);
    } else if (((NewMenu_optScanGroups && (!NewMenu_pacsDumped)) && (md == 1014))) {
        {
        (NewMenu_pacsDumped = true);
        NewMenu_dumpPacs(gw, m);
        }
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(NewMenu_elems); j2c_iNone++) {
        Elem * e = NewMenu_elems[j2c_iNone];
        {
        if ((!Str_eq(e->type, "ano"))) {
            continue;
        }
        if (((!on) || (!e->pvisible))) {
            {
            if ((e->anoTcb != NULL)) {
                NewMenu_anoKill(gw, e);
            }
            continue;
            }
        }
        if (NewMenu_anoAlive(e)) {
            {
            int32_t want = (e->hasPrio ? e->prioKey : NewMenu_ANO_PRIO);
            ObjReq * ao = e->anoTcb->obj;
            if ((ao != NULL)) {
                {
                if (((ao->prio - ao->iActPrio) != want)) {
                    {
                    NewMenu_dbg(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("[", e->name), "] prio da raiz divergiu: chave="), Str_valueOfI((int32_t)((ao->prio - ao->iActPrio)))), " esperado="), Str_valueOfI((int32_t)(want))), " (reaplicado)"));
                    j2c_virt_SetObj_3((void *)(m), gw, (want + ao->iActPrio), ao);
                    }
                }
                for (int32_t li = 0; ((li < ao->iLinkNum) && (li < J2C_ALEN(ao->lnk))); (li++)) {
                    {
                    ObjReq * ch = ao->lnk[li];
                    if (((ch != NULL) && (ch->prio != ao->prio))) {
                        {
                        NewMenu_dbg(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("[", e->name), "] filho "), Str_valueOfI((int32_t)(li))), " estava com prio "), Str_valueOfI((int32_t)(ch->prio))), " (raiz "), Str_valueOfI((int32_t)(ao->prio))), "), corrigido"));
                        (ch->prio = ao->prio);
                        }
                    }
                    }
                }
                }
            }
            continue;
            }
        }
        int32_t group = ((e->group >= 0) ? e->group : NewMenu_ANO_GROUP);
        int32_t pac = ((e->actor >= 0) ? e->actor : 0);
        int32_t ano = ((e->act >= 0) ? e->act : 0);
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        const char * why = NewMenu_anoProblem(m, pac, ano);
        if ((why != NULL)) {
            {
            NewMenu_dbg(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat("[", e->name), "] type=ano pac="), Str_valueOfI((int32_t)(pac))), " ano="), Str_valueOfI((int32_t)(ano))), " nao criado: "), why));
            continue;
            }
        }
        (e->anoGroup = group);
        (e->anoPac = pac);
        (e->anoAno = ano);
        (e->anoTcb = j2c_virt_CreatePanelSingle_8((void *)(m), gw, group, pac, ano, (e->hasPrio ? e->prioKey : NewMenu_ANO_PRIO), 0, e->x, e->y));
        }
    }
}

/* parcial: 2 TODO */
void NewMenu_drawImage(GL10 * gl, Graphics2D * g, Elem * e, int32_t ox, int32_t oy, int32_t * loads, int64_t now) {
    if ((Str_len(e->file) == 0)) {
        return;
    }
    int32_t id = NewMenu_textureOf(gl, e->img, J2C_concat(NewMenu_selectDir(), e->file), loads, now);
    if ((id == 0)) {
        {
        NewMenu_dbg(J2C_concat(J2C_concat(J2C_concat(J2C_concat("[", e->name), "] imagem sem textura (arquivo ausente/ainda carregando?): "), NewMenu_selectDir()), e->file));
        return;
        }
    }
    if ((((Str_eq(e->type, "button") && (e->action_code != NewMenu_BTN_NONE)) && (TCBManajer_TouchesStatus[0] != 0)) && NewMenu_inRect(e, TCBManajer_TouchesXPos[0], TCBManajer_TouchesYPos[0]))) {
        {
        Graphics2D_setColorGl(g, gl, 190, 190, 190, e->alpha);
        }
    }
    bool premultipliedImage = Str_eq(e->type, "image");
    if (premultipliedImage) {
        Graphics2D_drawMode(g, gl, Graphics2D_DRAW_MODE_NORMAL_ADD);
    }
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            if ((Str_eq(e->type, "image") && NewMenu_isTiled(e))) {
                NewMenu_drawTiled(gl, g, J2C_TODO("campo inexistente", "Entry.tex"), id, e, ox, oy, now);
            } else {
                NewMenu_drawFit(gl, g, J2C_TODO("campo inexistente", "Entry.tex"), id, e, ox, oy);
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            {
                if (premultipliedImage) {
                    Graphics2D_drawMode(g, gl, Graphics2D_DRAW_MODE_NORMAL);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if (premultipliedImage) {
                Graphics2D_drawMode(g, gl, Graphics2D_DRAW_MODE_NORMAL);
            }
        }
    }
}

/* completo: 0 TODO */
bool NewMenu_isTiled(Elem * e) {
    return (((((((Str_len(e->repeat) > 0) || (e->scrollx != 0.0f)) || (e->scrolly != 0.0f)) || (e->parax != 0.0f)) || (e->paray != 0.0f)) || (e->startx != 0.0f)) || (e->starty != 0.0f));
}

/* completo: 0 TODO */
float NewMenu_selPos(void) {
    TCB * t = NewMenu_tcb;
    if (((t == NULL) || (t->_work == NULL))) {
        return 0.0f;
    }
    int32_t cur = t->_work[0];
    if ((cur < 0)) {
        return 0.0f;
    }
    int32_t * order = TCBManajer_newMenuOrder;
    return ((((order != NULL) && (cur < J2C_ALEN(order))) && (order[cur] >= 0)) ? order[cur] : cur);
}

/* completo: 0 TODO */
void NewMenu_drawTiled(GL10 * gl, Graphics2D * g, AndroidGLTexture * t, int32_t id, Elem * e, int32_t ox, int32_t oy, int64_t now) {
    int32_t tw = ((t != NULL) ? AndroidGLTexture_GetWidth(t) : 0);
    int32_t th = ((t != NULL) ? AndroidGLTexture_GetHeight(t) : 0);
    if (((tw < 4) || (th < 4))) {
        {
        NewMenu_drawFit(gl, g, t, id, e, ox, oy);
        return;
        }
    }
    int32_t bw = ((e->w > 0) ? e->w : tw);
    int32_t bh = ((e->h > 0) ? e->h : th);
    bool ax = ((((Str_indexOfC(e->repeat, 'x') >= 0) || (e->scrollx != 0.0f)) || (e->parax != 0.0f)) || (e->startx != 0.0f));
    bool ay = ((((Str_indexOfC(e->repeat, 'y') >= 0) || (e->scrolly != 0.0f)) || (e->paray != 0.0f)) || (e->starty != 0.0f));
    double sec = (((now - NewMenu_T0) % 86400000LL) / 1000.0);
    double px = (e->startx + (e->scrollx * sec));
    double py = (e->starty + (e->scrolly * sec));
    if (((e->parax != 0.0f) || (e->paray != 0.0f))) {
        {
        float tgt = NewMenu_selPos();
        if ((!e->parInit)) {
            {
            (e->parCur = tgt);
            (e->parInit = true);
            }
        } else {
            {
            (e->parCur += ((tgt - e->parCur) * 0.18f));
            }
        }
        (px += (e->parCur * e->parax));
        (py += (e->parCur * e->paray));
        }
    }
    int32_t cx = fmin(64, ((bw / tw) + 3));
    int32_t cy = fmin(64, ((bh / th) + 3));
    int32_t * xa = J2C_NEWARR(int32_t, cx);
    int32_t * xb = J2C_NEWARR(int32_t, cx);
    int32_t * ya = J2C_NEWARR(int32_t, cy);
    int32_t * yb = J2C_NEWARR(int32_t, cy);
    float * xu = J2C_NEWARR(float, cx);
    float * xw = J2C_NEWARR(float, cx);
    float * yv = J2C_NEWARR(float, cy);
    float * yh = J2C_NEWARR(float, cy);
    int32_t nx = NewMenu_segs(ax, bw, tw, px, xa, xb, xu, xw);
    int32_t ny = NewMenu_segs(ay, bh, th, py, ya, yb, yv, yh);
    int32_t x0 = (ox + e->x);
    int32_t y0 = (oy + e->y);
    for (int32_t j = 0; (j < ny); (j++)) {
        {
        for (int32_t i = 0; (i < nx); (i++)) {
            {
            Graphics2D_drawTexture__0(g, gl, id, (x0 + xa[i]), (y0 + ya[j]), (xb[i] - xa[i]), (yb[j] - ya[j]), xu[i], yv[j], xw[i], yh[j]);
            }
        }
        }
    }
}

/* completo: 0 TODO */
int32_t NewMenu_segs(bool rep, int32_t len, int32_t tl, double ph, int32_t * a, int32_t * b, float * u, float * w) {
    if ((!rep)) {
        {
        (a[0] = 0);
        (b[0] = len);
        (u[0] = 0.0f);
        (w[0] = 1.0f);
        return 1;
        }
    }
    double sh = fmod((fmod(ph, tl) + tl), tl);
    int32_t n = 0;
    for (double tx = (sh - tl); ((tx < len) && (n < J2C_ALEN(a))); (tx += tl)) {
        {
        int32_t sa = ((int32_t)(lround(fmax(tx, 0))));
        int32_t sb = ((int32_t)(lround(fmin((tx + tl), len))));
        if ((sb <= sa)) {
            continue;
        }
        (a[n] = sa);
        (b[n] = sb);
        (u[n] = ((float)(((sa - tx) / tl))));
        (w[n] = ((float)(((sb - sa) / ((double)(tl))))));
        (n++);
        }
    }
    return n;
}

/* parcial: 9 TODO */
void NewMenu_drawPortrait(GL10 * gl, Graphics2D * g, Elem * e, int32_t ox, int32_t oy, int32_t * loads, int64_t now) {
    TCB * t = NewMenu_tcb;
    if (((t == NULL) || (t->_work == NULL))) {
        return;
    }
    int32_t cur = t->_work[0];
    if ((cur < 0)) {
        return;
    }
    if (((e->cur == NULL) || (e->curId != cur))) {
        {
        if (((e->prev != NULL) && (J2C_TODO("campo inexistente", "Entry.tex") != NULL))) {
            {
            J2CList_add(NewMenu_graveyard, (void *)(J2C_TODO("campo inexistente", "Entry.tex")));
            }
        }
        (e->prev = e->cur);
        (e->cur = Entry_2_new());
        (e->curId = cur);
        }
    }
    const char * nn = Utility_InttoString(2, cur);
    const char * rel = J2C_concat(J2C_concat("Store/char", nn), ".png");
    if ((Str_len(e->dir) > 0)) {
        {
        const char * own = J2C_concat(J2C_concat(J2C_concat(J2C_concat(NewMenu_selectDir(), e->dir), "/char"), nn), ".png");
        if (File_isFile(Utility_getFile(own))) {
            (rel = own);
        } else if (e->noFallback) {
            return;
        }
        }
    }
    int32_t id = NewMenu_textureOf(gl, e->cur, rel, loads, now);
    AndroidGLTexture * draw = J2C_TODO("campo inexistente", "Entry.tex");
    if (((((id == 0) && (e->prev != NULL)) && (J2C_TODO("campo inexistente", "Entry.tex") != NULL)) && (J2C_TODO("metodo de objeto sem tipo", "GetImage") != 0))) {
        {
        (draw = J2C_TODO("campo inexistente", "Entry.tex"));
        (id = AndroidGLTexture_GetImage(draw));
        }
    } else if (((id != 0) && (e->prev != NULL))) {
        {
        if ((J2C_TODO("campo inexistente", "Entry.tex") != NULL)) {
            {
            J2CList_add(NewMenu_graveyard, (void *)(J2C_TODO("campo inexistente", "Entry.tex")));
            }
        }
        (e->prev = NULL);
        }
    }
    if (((id == 0) || (draw == NULL))) {
        return;
    }
    NewMenu_drawFit(gl, g, draw, id, e, ox, oy);
}

/* completo: 0 TODO */
void NewMenu_drawFit(GL10 * gl, Graphics2D * g, AndroidGLTexture * t, int32_t id, Elem * e, int32_t ox, int32_t oy) {
    int32_t tw = ((t != NULL) ? AndroidGLTexture_GetWidth(t) : 0);
    int32_t th = ((t != NULL) ? AndroidGLTexture_GetHeight(t) : 0);
    int32_t bw = ((e->w > 0) ? e->w : tw);
    int32_t bh = ((e->h > 0) ? e->h : th);
    if (((bw <= 0) || (bh <= 0))) {
        return;
    }
    int32_t x = (ox + e->x);
    int32_t y = (oy + e->y);
    if ((((tw <= 0) || (th <= 0)) || Str_eq(e->fit, "stretch"))) {
        {
        Graphics2D_drawTexture__0(g, gl, id, x, y, bw, bh, 0.0f, 0.0f, 1.0f, 1.0f);
        return;
        }
    }
    if (Str_eq(e->fit, "cover")) {
        {
        float s = fmax((bw / ((float)(tw))), (bh / ((float)(th))));
        float uw = (bw / (tw * s));
        float uh = (bh / (th * s));
        Graphics2D_drawTexture__0(g, gl, id, x, y, bw, bh, ((1.0f - uw) / 2.0f), ((1.0f - uh) / 2.0f), uw, uh);
        return;
        }
    }
    float s = fmin((bw / ((float)(tw))), (bh / ((float)(th))));
    int32_t dw = fmax(1, lround((tw * s)));
    int32_t dh = fmax(1, lround((th * s)));
    const char * al = ((Str_len(e->align) == 0) ? "center" : e->align);
    const char * va = ((Str_len(e->valign) == 0) ? "middle" : e->valign);
    int32_t dx = (Str_eq(al, "center") ? ((bw - dw) / 2) : (Str_eq(al, "right") ? (bw - dw) : 0));
    int32_t dy = (Str_eq(va, "middle") ? ((bh - dh) / 2) : (Str_eq(va, "bottom") ? (bh - dh) : 0));
    Graphics2D_drawTexture__0(g, gl, id, (x + dx), (y + dy), dw, dh, 0.0f, 0.0f, 1.0f, 1.0f);
}

/* parcial: 2 TODO */
Typeface * NewMenu_faceOf(Elem * e) {
    const char * key = J2C_concat(J2C_concat(e->font, "|"), Str_valueOfB((bool)(e->bold)));
    Typeface * f = ((Typeface *)(J2CMap_get(NewMenu_FACES, ((const void *)(key)))));
    if ((f != NULL)) {
        return f;
    }
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if ((Str_len(e->font) > 0)) {
        {
        File * ff = Utility_getFile(J2C_concat(NewMenu_selectDir(), e->font));
        if (File_isFile(ff)) {
            (f = Typeface_createFromFile(ff));
        }
        }
    }
    if ((f == NULL)) {
        (f = (e->bold ? J2C_TODO("campo externo estatico", "Typeface.DEFAULT_BOLD") : J2C_TODO("campo externo estatico", "Typeface.DEFAULT")));
    }
    J2CMap_put(NewMenu_FACES, ((const void *)(J2C_strkeep(key))), (void *)(f));
    return f;
}

/* completo: 0 TODO */
const char * NewMenu_nameOf(int32_t id) {
    J2CList * lines = Utility_cachedLines(J2C_concat(NewMenu_selectDir(), "names.txt"));
    if ((((lines != NULL) && (id >= 0)) && (id < J2CList_size(lines)))) {
        {
        const char * n = Str_trim(Str_split(((const char *)(J2CList_get(lines, id))), "\\|")[0]);
        if ((Str_len(n) > 0)) {
            return n;
        }
        }
    }
    (lines = Utility_cachedLines("Store/CharDescription.txt"));
    if ((((lines != NULL) && (id >= 0)) && (id < J2CList_size(lines)))) {
        {
        const char * n = Str_trim(Str_split(((const char *)(J2CList_get(lines, id))), "\\|")[0]);
        if ((Str_len(n) > 0)) {
            return n;
        }
        }
    }
    return J2C_concat("Char ", Str_valueOfI((int32_t)(id)));
}

/* parcial: 14 TODO */
const char * NewMenu_expand(const char * s, GlobalWork * gw) {
    if ((Str_indexOfC(s, '{') < 0)) {
        return s;
    }
    TCB * t = NewMenu_tcb;
    if (((t == NULL) || (t->_work == NULL))) {
        return s;
    }
    int32_t cur = t->_work[0];
    int32_t count = TCBManajer_cstatusCount;
    int32_t * order = TCBManajer_newMenuOrder;
    int32_t pos = (((((order != NULL) && (cur >= 0)) && (cur < J2C_ALEN(order))) && (order[cur] >= 0)) ? order[cur] : cur);
    int32_t per = fmax(1, J2C_ALEN(NewMenu_slots));
    if (Str_contains(s, "{index}")) {
        (s = Str_replace(s, "{index}", J2C_TODO("metodo de objeto sem tipo", "valueOf")));
    }
    if (Str_contains(s, "{total}")) {
        (s = Str_replace(s, "{total}", J2C_TODO("metodo de objeto sem tipo", "valueOf")));
    }
    if (Str_contains(s, "{id}")) {
        (s = Str_replace(s, "{id}", J2C_TODO("metodo de objeto sem tipo", "valueOf")));
    }
    if (Str_contains(s, "{page}")) {
        (s = Str_replace(s, "{page}", J2C_TODO("metodo de objeto sem tipo", "valueOf")));
    }
    if (Str_contains(s, "{pages}")) {
        (s = Str_replace(s, "{pages}", J2C_TODO("metodo de objeto sem tipo", "valueOf")));
    }
    if (Str_contains(s, "{name}")) {
        (s = Str_replace(s, "{name}", NewMenu_nameOf(cur)));
    }
    TCBManajer * m = NewMenu_mgr;
    if ((((m != NULL) && (cur >= 0)) && (cur < J2C_ALEN(TCBManajer_bCharIndex)))) {
        {
        /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
        if (Str_contains(s, "{level}")) {
            (s = Str_replace(s, "{level}", J2C_TODO("metodo de objeto sem tipo", "valueOf")));
        }
        if (Str_contains(s, "{exp}")) {
            (s = Str_replace(s, "{exp}", J2C_TODO("metodo de objeto sem tipo", "valueOf")));
        }
        }
    }
    return s;
}

/* completo: 0 TODO */
void NewMenu_drawText(GL10 * gl, Graphics2D * g, Elem * e, int32_t ox, int32_t oy, int32_t * loads, GlobalWork * gw) {
    const char * s = NewMenu_expand(e->text, gw);
    if ((Str_len(s) == 0)) {
        return;
    }
    const char * key = J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(J2C_concat(s, "|"), Str_valueOfI((int32_t)(e->size))), "|"), Str_valueOfI((int32_t)(e->color))), "|"), Str_valueOfI((int32_t)(e->outline))), "|"), Str_valueOfI((int32_t)(e->outlineW))), "|"), e->font), "|"), Str_valueOfB((bool)(e->bold)));
    if (((e->txt == NULL) || (!Str_eq(key, e->txtKey)))) {
        {
        if (((loads[0] >= NewMenu_MAX_LOADS_PER_FRAME) && (e->txt != NULL))) {
            {
            }
        } else {
            {
            (loads[0]++);
            NewMenu_buildText(gl, e, s, key);
            }
        }
        }
    }
    if (((e->txt == NULL) || (AndroidGLTexture_GetImage(e->txt) == 0))) {
        return;
    }
    int32_t dw = (e->txtW / NewMenu_Q);
    int32_t dh = (e->txtH / NewMenu_Q);
    int32_t pd = (e->txtPad / NewMenu_Q);
    int32_t dx = (e->x - pd);
    int32_t dy = (e->y - pd);
    if (Str_eq(e->align, "center")) {
        (dx = ((e->w > 0) ? (e->x + ((e->w - dw) / 2)) : (e->x - (dw / 2))));
    } else if (Str_eq(e->align, "right")) {
        (dx = ((e->w > 0) ? (((e->x + e->w) - dw) + pd) : ((e->x - dw) + pd)));
    }
    if (Str_eq(e->valign, "middle")) {
        (dy = ((e->h > 0) ? (e->y + ((e->h - dh) / 2)) : (e->y - (dh / 2))));
    } else if (Str_eq(e->valign, "bottom")) {
        (dy = ((e->h > 0) ? (((e->y + e->h) - dh) + pd) : ((e->y - dh) + pd)));
    }
    Graphics2D_drawTexture__0(g, gl, AndroidGLTexture_GetImage(e->txt), (ox + dx), (oy + dy), dw, dh, 0.0f, 0.0f, 1.0f, 1.0f);
}

/* parcial: 4 TODO */
void NewMenu_buildText(GL10 * gl, Elem * e, const char * s, const char * key) {
    Bitmap * volatile bmp = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            Paint * p = J2C_TODO("new de classe externa", "Paint");
            Paint_setTypeface(p, NewMenu_faceOf(e));
            Paint_setTextSize(p, (e->size * NewMenu_Q));
            int32_t pad = ((e->outlineW * NewMenu_Q) + 2);
            FontMetrics * fm = Paint_getFontMetricsObject(p);
            int32_t volatile tw = (((int32_t)(ceil(Paint_measureText(p, s)))) + (pad * 2));
            int32_t volatile th = (((int32_t)(ceil(((intptr_t)(J2C_TODO("campo de objeto externo", "FontMetrics.descent")) - (intptr_t)(J2C_TODO("campo de objeto externo", "FontMetrics.ascent")))))) + (pad * 2));
            (tw = fmax(2, fmin(2048, tw)));
            (th = fmax(2, fmin(1024, th)));
            (bmp = Bitmap_createBitmap(tw, th, Bitmap_Config_ARGB_8888));
            Canvas * c = Canvas_new(bmp);
            float baseY = ((intptr_t)(pad) - (intptr_t)(J2C_TODO("campo de objeto externo", "FontMetrics.ascent")));
            if ((e->outlineW > 0)) {
                {
                Paint_setStyle(p, Paint_Style_STROKE);
                Paint_setStrokeWidth(p, ((e->outlineW * 2.0f) * NewMenu_Q));
                Paint_setStrokeJoin(p, Paint_Join_ROUND);
                Paint_setColor(p, e->outline);
                Canvas_drawText(c, s, pad, baseY, p);
                }
            }
            Paint_setStyle(p, Paint_Style_FILL);
            Paint_setColor(p, e->color);
            Canvas_drawText(c, s, pad, baseY, p);
            AndroidGLTexture * nt = AndroidGLTexture_new__1();
            if ((AndroidGLTexture_loadTexture__1(nt, gl, bmp, true) && (AndroidGLTexture_GetImage(nt) != 0))) {
                {
                if ((e->txt != NULL)) {
                    {
                    J2CList_add(NewMenu_graveyard, (void *)(e->txt));
                    }
                }
                (e->txt = nt);
                (e->txtKey = J2C_strkeep(key));
                (e->txtW = tw);
                (e->txtH = th);
                (e->txtPad = pad);
                }
            }
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                J2C_ex_printStackTrace(t);
                (e->txtKey = J2C_strkeep(key));
            } else {
                if ((bmp != NULL)) {
                    Bitmap_recycle(bmp);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((bmp != NULL)) {
                Bitmap_recycle(bmp);
            }
        }
    }
}

/* completo: 0 TODO */
bool NewMenu_visible(void) {
    TCB * t = NewMenu_tcb;
    if (((t == NULL) || (t->_work == NULL))) {
        return false;
    }
    int32_t md = t->md;
    return ((md == 1014) || (NewMenu_persistent && ((md == 1017) || (md == 1018))));
}

/* completo: 0 TODO */
int32_t NewMenu_currentPage(int32_t count, int32_t per) {
    (per = fmax(1, per));
    int32_t cur = NewMenu_tcb->_work[0];
    int32_t * order = TCBManajer_newMenuOrder;
    int32_t pos = (-1);
    if ((((order != NULL) && (cur >= 0)) && (cur < J2C_ALEN(order)))) {
        (pos = order[cur]);
    }
    if ((pos < 0)) {
        {
        int32_t before = 0;
        for (int32_t i = 1; ((i <= cur) && (i < J2C_ALEN(TCBManajer_bCharIndex))); (i++)) {
            {
            if ((TCBManajer_bCharIndex[i] == i)) {
                (before++);
            }
            }
        }
        (pos = before);
        }
    }
    int32_t last = fmax(0, ((count - 1) / per));
    return fmin((pos / per), last);
}

/* completo: 0 TODO */
int32_t * NewMenu_buildMap(int32_t count) {
    int32_t * order = TCBManajer_newMenuOrder;
    if (((order == NULL) || (count <= 0))) {
        return NULL;
    }
    int32_t * map = J2C_NEWARR(int32_t, count);
    for (int32_t i = 0; (i < count); (i++)) {
        (map[i] = (-1));
    }
    for (int32_t id = 0; (id < J2C_ALEN(order)); (id++)) {
        {
        int32_t p = order[id];
        if (((p >= 0) && (p < count))) {
            (map[p] = id);
        }
        }
    }
    return map;
}

int32_t NewMenu_originX(void) {
    return ((NewMenu_areaX != INT32_MIN) ? NewMenu_areaX : ((480 - NewMenu_layoutW) / 2));
}

int32_t NewMenu_originY(void) {
    return ((NewMenu_areaY != INT32_MIN) ? NewMenu_areaY : ((320 - NewMenu_layoutH) / 2));
}

/* parcial: 25 TODO */
int32_t NewMenu_textureOf(GL10 * gl, Entry * e, const char * rel, int32_t * loads, int64_t now) {
    if (((J2C_TODO("campo inexistente", "Entry.tex") != NULL) && (J2C_TODO("metodo de objeto sem tipo", "GetImage") != 0))) {
        return J2C_TODO("metodo de objeto sem tipo", "GetImage");
    }
    if (((loads[0] >= NewMenu_MAX_LOADS_PER_FRAME) || (now < J2C_TODO("campo inexistente", "Entry.retryAt")))) {
        return 0;
    }
    if ((J2C_TODO("campo inexistente", "Entry.data") == NULL)) {
        {
        (J2C_TODO("campo inexistente", "Entry.data") = NewMenu_readFile(rel));
        if ((J2C_TODO("campo inexistente", "Entry.data") == NULL)) {
            {
            (J2C_TODO("campo inexistente", "Entry.missing") = true);
            (J2C_TODO("campo inexistente", "Entry.retryAt") = (now + NewMenu_RETRY_MS));
            return 0;
            }
        }
        (J2C_TODO("campo inexistente", "Entry.missing") = false);
        }
    }
    (loads[0]++);
    if ((J2C_TODO("campo inexistente", "Entry.tex") == NULL)) {
        (J2C_TODO("campo inexistente", "Entry.tex") = AndroidGLTexture_new__1());
    }
    bool volatile ok = false;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            (ok = J2C_TODO("metodo de objeto sem tipo", "loadTexture"));
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                void * t = j2c_te1;
                (void)t;
                J2C_ex_printStackTrace(t);
            }
        }
    }
    if (((!ok) || (J2C_TODO("metodo de objeto sem tipo", "GetImage") == 0))) {
        {
        (J2C_TODO("campo inexistente", "Entry.data") = NULL);
        (J2C_TODO("campo inexistente", "Entry.retryAt") = (now + NewMenu_RETRY_MS));
        return 0;
        }
    }
    return J2C_TODO("metodo de objeto sem tipo", "GetImage");
}

/* completo: 0 TODO */
File * NewMenu_selectDirFile(void) {
    File * d = Utility_getFile("Config/select");
    if (File_isDirectory(d)) {
        return d;
    }
    File * d2 = Utility_getFile("Config/Select");
    return (File_isDirectory(d2) ? d2 : d);
}

/* completo: 0 TODO */
const char * NewMenu_selectDir(void) {
    return J2C_concat(J2C_concat("Config/", File_getName(NewMenu_selectDirFile())), "/");
}

/* completo: 0 TODO */
void NewMenu_refresh(void) {
    int64_t now = J2C_millis();
    if ((((now - NewMenu_lastCheck) < NewMenu_REFRESH_MS) && (NewMenu_cfgStamp != (-1LL)))) {
        return;
    }
    (NewMenu_lastCheck = now);
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (NewMenu_dump = Utility_Dump());
    File * cfg = Utility_getFile(NewMenu_CONFIG);
    int64_t stamp = (File_exists(cfg) ? ((File_lastModified(cfg) * 31) + File_length(cfg)) : 0LL);
    if ((stamp != NewMenu_cfgStamp)) {
        {
        (NewMenu_cfgStamp = stamp);
        NewMenu_parseConfig(cfg);
        (NewMenu_iniStamp = (-2LL));
        }
    }
    const char * key = J2C_concat(NewMenu_selectDir(), NewMenu_layoutName);
    File * ini = Utility_getFile(key);
    int64_t s2 = (File_exists(ini) ? ((File_lastModified(ini) * 31) + File_length(ini)) : 0LL);
    if (((s2 != NewMenu_iniStamp) || (!Str_eq(key, NewMenu_iniKey)))) {
        {
        (NewMenu_iniStamp = s2);
        (NewMenu_iniKey = J2C_strkeep(key));
        NewMenu_parseLayout(ini);
        }
    }
    const char * ek = J2C_concat(NewMenu_selectDir(), NewMenu_elementsName);
    File * ef = Utility_getFile(ek);
    int64_t s3 = (File_exists(ef) ? ((File_lastModified(ef) * 31) + File_length(ef)) : 0LL);
    if (((s3 != NewMenu_elemStamp) || (!Str_eq(ek, NewMenu_elemKey)))) {
        {
        (NewMenu_elemStamp = s3);
        (NewMenu_elemKey = J2C_strkeep(ek));
        NewMenu_parseElements(ek);
        }
    }
}

/* completo: 0 TODO */
const char * NewMenu_clean(const char * line) {
    int32_t c = Str_indexOf(line, "//");
    if ((c >= 0)) {
        (line = Str_sub2(line, 0, c));
    }
    (c = Str_indexOfC(line, ';'));
    if ((c >= 0)) {
        (line = Str_sub2(line, 0, c));
    }
    return Str_trim(line);
}

void NewMenu_parseConfig(File * f) {
    bool u = false;
    bool p = false;
    bool sm = false;
    bool bh = false;
    const char * lay = "select.ini";
    const char * bs = "base.png";
    const char * sel = "selected.png";
    const char * el = "";
    int32_t ax = INT32_MIN;
    int32_t ay = INT32_MIN;
    int32_t pad = 0;
    J2CList * lines = Utility_cachedLines(NewMenu_CONFIG);
    if ((lines != NULL)) {
        {
        for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
            const char * raw = (const char *)J2CList_get(lines, j2c_iNone);
            {
            const char * line = NewMenu_clean(raw);
            if ((Str_len(line) == 0)) {
                continue;
            }
            int32_t sep = Str_indexOfC(line, '=');
            int32_t sep2 = Str_indexOfC(line, ':');
            if (((sep < 0) || ((sep2 >= 0) && (sep2 < sep)))) {
                (sep = sep2);
            }
            if ((sep < 0)) {
                continue;
            }
            const char * k = Str_toLower(Str_trim(Str_sub2(line, 0, sep)));
            const char * v = Str_split(Str_trim(Str_sub(line, (sep + 1))), ";")[0];
            /* J2C_REVIEW: try/catch aproximado */
            if (Str_eq(k, "usemenu")) {
                (u = Str_eqIC(v, "true"));
            } else if (Str_eq(k, "persistentmenu")) {
                (p = Str_eqIC(v, "true"));
            } else if (Str_eq(k, "smooth")) {
                (sm = Str_eqIC(v, "true"));
            } else if ((Str_eq(k, "layout") && (Str_len(v) > 0))) {
                (lay = v);
            } else if ((Str_eq(k, "base") && (Str_len(v) > 0))) {
                (bs = v);
            } else if ((Str_eq(k, "selected") && (Str_len(v) > 0))) {
                {
                (sel = Str_trim(Str_split(v, "\\|")[0]));
                (bh = Str_contains(Str_toLower(v), "|behind"));
                }
            } else if ((Str_eq(k, "elements") && (Str_len(v) > 0))) {
                (el = v);
            } else if (Str_eq(k, "areax")) {
                (ax = ((int32_t)(strtol((const char *)(v), NULL, (int)(10)))));
            } else if (Str_eq(k, "areay")) {
                (ay = ((int32_t)(strtol((const char *)(v), NULL, (int)(10)))));
            } else if (Str_eq(k, "padding")) {
                (pad = fmax(0, ((int32_t)(strtol((const char *)(v), NULL, (int)(10))))));
            }
            J2C_TODO("try/catch não traduzido", "Throwable");
            }
        }
        }
    }
    bool changedImages = (((!Str_eq(bs, NewMenu_baseName)) || (!Str_eq(sel, NewMenu_selectedName))) || (sm != NewMenu_smooth));
    (NewMenu_useMenu = u);
    (NewMenu_persistent = p);
    (NewMenu_smooth = sm);
    (NewMenu_behindSel = bh);
    (NewMenu_elementsName = el);
    (NewMenu_layoutName = lay);
    (NewMenu_baseName = bs);
    (NewMenu_selectedName = sel);
    (NewMenu_areaX = ax);
    (NewMenu_areaY = ay);
    (NewMenu_padding = pad);
    if (changedImages) {
        (NewMenu_texturesDirty = true);
    }
}

void NewMenu_parseLayout(File * f) {
    int32_t w = 470;
    int32_t h = 240;
    J2CList * list = J2CList_new();
    if (File_exists(f)) {
        {
        J2CList * lines = Utility_cachedLines(J2C_concat(NewMenu_selectDir(), NewMenu_layoutName));
        if ((lines != NULL)) {
            {
            for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(lines); j2c_iNone++) {
                const char * raw = (const char *)J2CList_get(lines, j2c_iNone);
                {
                const char * line = NewMenu_clean(raw);
                if (((Str_len(line) == 0) || Str_startsWith(line, "["))) {
                    continue;
                }
                int32_t eq = Str_indexOfC(line, '=');
                if ((eq < 0)) {
                    continue;
                }
                const char * k = Str_toLower(Str_trim(Str_sub2(line, 0, eq)));
                const char * v = Str_trim(Str_sub(line, (eq + 1)));
                /* J2C_REVIEW: try/catch aproximado */
                if (Str_eq(k, "width")) {
                    (w = ((int32_t)(strtol((const char *)(v), NULL, (int)(10)))));
                } else if (Str_eq(k, "height")) {
                    (h = ((int32_t)(strtol((const char *)(v), NULL, (int)(10)))));
                } else if (Str_eq(k, "slot")) {
                    {
                    const char * * p = Str_split(v, ",");
                    if ((J2C_ALEN(p) >= 4)) {
                        {
                        int32_t * r = J2C_NEWARR(int32_t, 4);
                        for (int32_t i = 0; (i < 4); (i++)) {
                            (r[i] = ((int32_t)(strtol((const char *)(Str_trim(p[i])), NULL, (int)(10)))));
                        }
                        if (((r[2] > 0) && (r[3] > 0))) {
                            J2CList_add(list, (void *)(r));
                        }
                        }
                    }
                    }
                }
                J2C_TODO("try/catch não traduzido", "Throwable");
                }
            }
            }
        }
        }
    }
    if ((J2CList_size(list) == 0)) {
        {
        (w = 470);
        (h = 240);
        int32_t cols = 5;
        int32_t rows = 2;
        int32_t cw = (w / cols);
        int32_t ch = (h / rows);
        int32_t size = 50;
        for (int32_t r = 0; (r < rows); (r++)) {
            for (int32_t c = 0; (c < cols); (c++)) {
                J2CList_add(list, (void *)(J2C_ARRLIT(int32_t, 4, ((c * cw) + ((cw - size) / 2)), ((r * ch) + ((ch - size) / 2)), size, size)));
            }
        }
        }
    }
    (NewMenu_layoutW = w);
    (NewMenu_layoutH = h);
    (NewMenu_slots = (int32_t * *)J2CList_toArray(list));
}

/* parcial: 14 TODO */
void NewMenu_clearTextures(void) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(J2CMap_values(NewMenu_icons)); j2c_iNone++) {
        Entry * e = (Entry *)J2CList_get(J2CMap_values(NewMenu_icons), j2c_iNone);
        if ((J2C_TODO("campo inexistente", "Entry.tex") != NULL)) {
            J2CList_add(NewMenu_graveyard, (void *)(J2C_TODO("campo inexistente", "Entry.tex")));
        }
    }
    if ((J2C_TODO("campo inexistente", "Entry.tex") != NULL)) {
        J2CList_add(NewMenu_graveyard, (void *)(J2C_TODO("campo inexistente", "Entry.tex")));
    }
    if ((J2C_TODO("campo inexistente", "Entry.tex") != NULL)) {
        J2CList_add(NewMenu_graveyard, (void *)(J2C_TODO("campo inexistente", "Entry.tex")));
    }
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(NewMenu_elems); j2c_iNone++) {
        Elem * e = NewMenu_elems[j2c_iNone];
        Elem_collect(e, NewMenu_graveyard);
    }
    J2CMap_clear(NewMenu_icons);
    (J2C_TODO("campo inexistente", "Entry.tex") = NULL);
    (J2C_TODO("campo inexistente", "Entry.data") = NULL);
    (J2C_TODO("campo inexistente", "Entry.retryAt") = 0LL);
    (J2C_TODO("campo inexistente", "Entry.missing") = false);
    (J2C_TODO("campo inexistente", "Entry.tex") = NULL);
    (J2C_TODO("campo inexistente", "Entry.data") = NULL);
    (J2C_TODO("campo inexistente", "Entry.retryAt") = 0LL);
    (J2C_TODO("campo inexistente", "Entry.missing") = false);
}

/* completo: 0 TODO */
void NewMenu_drainGraveyard(GL10 * gl) {
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(NewMenu_graveyard); j2c_iNone++) {
        AndroidGLTexture * t = (AndroidGLTexture *)J2CList_get(NewMenu_graveyard, j2c_iNone);
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Throwable };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                AndroidGLTexture_Dispose(t, gl);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Throwable)) {
                    void * ignored = j2c_te1;
                    (void)ignored;
                }
            }
        }
        }
    }
    J2CList_clear(NewMenu_graveyard);
}

/* completo: 0 TODO */
int8_t * NewMenu_readFile(const char * rel) {
    File * f = Utility_getFile(rel);
    if ((!File_isFile(f))) {
        return NULL;
    }
    InputStream * volatile in = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (in = FileInputStream_new(f));
            ByteArrayOutputStream * out = ByteArrayOutputStream_new();
            int8_t * buf = J2C_NEWARR(int8_t, 8192);
            int32_t volatile n;
            while (((n = InputStream_readArray(in, buf)) > 0)) {
                ByteArrayOutputStream_write(out, buf, 0, n);
            }
            int8_t * j2c_return_2 = ((ByteArrayOutputStream_size(out) > 0) ? ByteArrayOutputStream_toByteArray(out) : NULL);
            J2C_ex_pop(&j2c_tf1);
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((in != NULL)) {
                InputStream_close(in);
            }
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                int8_t * j2c_return_3 = NULL;
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((in != NULL)) {
                    InputStream_close(in);
                }
                return j2c_return_3;
            } else {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                if ((in != NULL)) {
                    InputStream_close(in);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
            if ((in != NULL)) {
                InputStream_close(in);
            }
        }
    }
}

void NewMenu__clinit(void) {
    NewMenu_CONFIG = "Config/NewMenu.dac";
    NewMenu_REFRESH_MS = 1000LL;
    NewMenu_MAX_LOADS_PER_FRAME = 4;
    NewMenu_RETRY_MS = 3000LL;
    NewMenu_useMenu = false;
    NewMenu_persistent = false;
    NewMenu_dump = false;
    NewMenu_smooth = false;
    NewMenu_layoutName = "select.ini";
    NewMenu_baseName = "base.png";
    NewMenu_selectedName = "selected.png";
    NewMenu_elementsName = "";
    NewMenu_areaX = INT32_MIN;
    NewMenu_areaY = INT32_MIN;
    NewMenu_padding = 0;
    NewMenu_slots = J2C_NEWARR2(int32_t *, 0, 0);
    NewMenu_layoutW = 470;
    NewMenu_layoutH = 240;
    NewMenu_texturesDirty = false;
    NewMenu_lastCheck = 0LL;
    NewMenu_cfgStamp = (-1LL);
    NewMenu_iniStamp = (-1LL);
    NewMenu_iniKey = "";
    NewMenu_behindSel = false;
    NewMenu_BTN_NONE = 0;
    NewMenu_BTN_PREV = 1;
    NewMenu_BTN_NEXT = 2;
    NewMenu_BTN_BACK = 3;
    NewMenu_BTN_CONFIRM = 4;
    NewMenu_BTN_STORE = 5;
    NewMenu_Q = 2;
    NewMenu_elems = J2C_NEWARR(Elem *, 0);
    NewMenu_hideGroups = J2C_NEWARR(int32_t, 0);
    NewMenu_panels = J2C_NEWARR(Elem *, 0);
    NewMenu_linkPanels = J2C_NEWARR(Elem *, 0);
    NewMenu_optDefaultPads = true;
    NewMenu_optDefaultBack = true;
    NewMenu_optHideOnConfirm = true;
    NewMenu_optFallbackDark = false;
    NewMenu_optScanGroups = false;
    NewMenu_hideNow = false;
    NewMenu_elemStamp = (-1LL);
    NewMenu_elemKey = "";
    NewMenu_seenGroups = J2CList_new();
    NewMenu_btnPrevStatus = 0;
    NewMenu_confirmFlag = false;
    NewMenu_graveyard = J2CList_new();
    NewMenu_icons = J2CMap_new();
    NewMenu_base = Entry_2_new();
    NewMenu_selected = Entry_2_new();
    NewMenu_optScanGroupsNow = false;
    NewMenu_NONE = INT32_MIN;
    NewMenu_CATALOG = J2C_ARRLIT(void *, 23, J2C_ARRLIT(void *, 5, "bg.base", 24576, 0, 12, NewMenu_NONE), J2C_ARRLIT(void *, 5, "bg.arrow_left", 24576, 0, 27, NewMenu_NONE), J2C_ARRLIT(void *, 5, "bg.arrow_right", 24576, 0, 29, NewMenu_NONE), J2C_ARRLIT(void *, 5, "bg.frame", 24576, 0, 10, NewMenu_NONE), J2C_ARRLIT(void *, 5, "bg.bar", 24576, 0, 0, NewMenu_NONE), J2C_ARRLIT(void *, 5, "bg.header", 24576, 1, 0, NewMenu_NONE), J2C_ARRLIT(void *, 5, "bg.store", 24576, 0, 302, NewMenu_NONE), J2C_ARRLIT(void *, 5, "portrait", 24586, 7, (-1), NewMenu_NONE), J2C_ARRLIT(void *, 5, "portrait.prev", 24586, 6, (-1), NewMenu_NONE), J2C_ARRLIT(void *, 5, "portrait.next", 24586, 8, (-1), NewMenu_NONE), J2C_ARRLIT(void *, 5, "stand", 24596, 7, (-1), NewMenu_NONE), J2C_ARRLIT(void *, 5, "player", 24616, 0, 222, NewMenu_NONE), J2C_ARRLIT(void *, 5, "hud.counter", 24626, (-1), (-1), 374), J2C_ARRLIT(void *, 5, "hud.slash", 24626, (-1), (-1), 412), J2C_ARRLIT(void *, 5, "hud.total", 24626, (-1), (-1), 424), J2C_ARRLIT(void *, 5, "hud.name", 24626, (-1), (-1), 136), J2C_ARRLIT(void *, 5, "hud.type", 24626, (-1), (-1), 16), J2C_ARRLIT(void *, 5, "hud.level", 24626, (-1), (-1), 98), J2C_ARRLIT(void *, 5, "hud.exp", 24626, (-1), (-1), 390), J2C_ARRLIT(void *, 5, "hud.explabel", 24626, (-1), (-1), 415), J2C_ARRLIT(void *, 5, "hud.nextexp", 24626, (-1), (-1), 426), J2C_ARRLIT(void *, 5, "hud.attack", 24626, (-1), (-1), 105), J2C_ARRLIT(void *, 5, "hud.defense", 24626, (-1), (-1), 338));
    NewMenu_recs = J2CMap_new();
    NewMenu_hiddenRoots = J2CMap_new();
    NewMenu_lrecs = J2CMap_new();
    NewMenu_hiddenLinks = J2CMap_new();
    NewMenu_savedObj = J2C_NEWARR(ObjReq *, 256);
    NewMenu_savedX = J2C_NEWARR(int32_t, 256);
    NewMenu_savedY = J2C_NEWARR(int32_t, 256);
    NewMenu_savedN = 0;
    NewMenu_savedRoot = J2C_NEWARR(ObjReq *, 64);
    NewMenu_savedZx = J2C_NEWARR(int32_t, 64);
    NewMenu_savedZy = J2C_NEWARR(int32_t, 64);
    NewMenu_savedRn = 0;
    NewMenu_seenObjs = J2CList_new();
    NewMenu_arrowPrev = NULL;
    NewMenu_arrowNext = NULL;
    NewMenu_storeRect = NULL;
    NewMenu_inlineEls = J2C_NEWARR(Elem *, 0);
    NewMenu_inlineKeys = J2C_NEWARR(int32_t, 0);
    NewMenu_inlineNext = 0;
    NewMenu_inlineOn = false;
    NewMenu_inlineHandled = false;
    NewMenu_ANO_GROUP = 24630;
    NewMenu_ANO_PRIO = 12338;
    NewMenu_staleAnos = J2CList_new();
    NewMenu_pacsDumped = false;
    NewMenu_seenDbg = J2CList_new();
    NewMenu_T0 = J2C_millis();
    NewMenu_FACES = J2CMap_new();
}

