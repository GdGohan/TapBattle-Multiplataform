/* j2c v4: CharT */
#include "j2c_all.h"

bool CharT_check;
bool CharT_z;
float CharT_synchrospeed;
int32_t CharT_iPlayerNoT;
const char * CharT_iPlayerSubT;
Pattern * CharT_KV;
J2CList * CharT_trules;
J2CList * CharT_subFolders;
int64_t CharT_trulesStamp;
TRule * * CharT_pend;
bool * CharT_pendSeen;
void CharT___init(CharT *self) {
    if (!self) return;
}

CharT *CharT_new(void) {
    CharT *self = (CharT *)J2C_OBJECT_CALLOC(1, sizeof(CharT));
    if (!self) return NULL;
    self->__cls = CharT_CLSID;
    CharT___init(self);
    return self;
}

/* parcial: 1 TODO */
void CharT_onCreate(CharT *self, Bundle * savedInstanceState) {
    J2C_TODO("super sem base traduzida");
}

/* parcial: 4 TODO */
const char * CharT_normSub(const char * v) {
    if ((v == NULL)) {
        return NULL;
    }
    (v = Str_toLower(Str_trim(v)));
    const char * d = (Str_startsWith(v, "char") ? Str_sub(v, 4) : v);
    if (Str_matches(d, "\\d+")) {
        return J2C_concat("char", Str_format("%02d", (int64_t)(((int32_t)(J2C_parseIntRadix((const char *)(d), (int32_t)(10)))))));
    }
    return ((Str_len(v) == 0) ? NULL : v);
}

/* completo: 0 TODO */
bool CharT_isSubFolder(const char * firstSegmentLower) {
    CharT_refreshRules();
    return (Str_matches(firstSegmentLower, "char\\d+") || J2CList_containsK(CharT_subFolders, ((const void *)(firstSegmentLower)), J2C_K_STR));
}

/* parcial: 2 TODO */
void CharT_refreshRules(void) {
    File * f = AndroidData_getFile(Utility_activ, "Config/CharTransformation.dac");
    int64_t m = (File_isFile(f) ? File_lastModified(f) : (-1LL));
    if ((m == CharT_trulesStamp)) {
        return;
    }
    (CharT_trulesStamp = m);
    J2CList_clear(CharT_trules);
    J2CList_clear(CharT_subFolders);
    if ((m == (-1LL))) {
        return;
    }
    BufferedReader * volatile reader = NULL;
    {
        J2CExFrame j2c_tf1;
        volatile int j2c_tr1 = 0;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException, J2C_EX_Throwable };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 2);
        if (setjmp(j2c_tf1.jb) == 0) {
            (reader = BufferedReader_newFileReader(FileReader_new(f)));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                (line = Str_trim(line));
                if ((!Str_startsWith(line, "ACHAR:"))) {
                    continue;
                }
                {
                    J2CExFrame j2c_tf2;
                    static const int32_t j2c_tc2[] = { J2C_EX_RuntimeException };
                    J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
                    if (setjmp(j2c_tf2.jb) == 0) {
                        J2CMap * kv = J2CMap_new();
                        Matcher * mt = Pattern_matcher(CharT_KV, line);
                        while (Matcher_find(mt)) {
                            J2CMap_putK(kv, ((const void *)((void *)(J2C_strkeep(Str_toUpper(Matcher_group(mt, 1)))))), (void *)((void *)(J2C_strkeep(Matcher_group(mt, 2)))), J2C_K_STR);
                        }
                        bool hasT = J2CMap_has(kv, ((const void *)("TCHAR")));
                        bool hasS = J2CMap_has(kv, ((const void *)("SUBCHAR")));
                        if ((hasT == hasS)) {
                            {
                            Log_w("CharT", J2C_concat("use TCHAR ou SUBCHAR (um dos dois): ", line));
                            J2C_ex_pop(&j2c_tf2);
                            continue;
                            }
                        }
                        TRule * r = TRule_new();
                        (r->achar = ((int32_t)(J2C_parseIntRadix((const char *)(((const char *)(J2CMap_get(kv, ((const void *)("ACHAR")))))), (int32_t)(10)))));
                        (r->asub = J2C_strkeep(CharT_normSub(((const char *)(J2CMap_get(kv, ((const void *)("ASUBCHAR"))))))));
                        if (hasS) {
                            {
                            (r->sub = J2C_strkeep(CharT_normSub(((const char *)(J2CMap_get(kv, ((const void *)("SUBCHAR"))))))));
                            if ((r->sub == NULL)) {
                                if (!J2C_throw((void *)(J2C_ex_new(J2C_EX_NumberFormatException, (const char *)("SUBCHAR vazio"))))) { J2C_ex_pop(&j2c_tf2); J2C_ex_pop(&j2c_tf1); if ((reader != NULL)) {     /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */     BufferedReader_close(reader); } return; }   /* ninguem captura: sai como o Java (sem o crash) */
                            }
                            (r->tchar = r->achar);
                            }
                        } else {
                            {
                            (r->tchar = ((int32_t)(J2C_parseIntRadix((const char *)(((const char *)(J2CMap_get(kv, ((const void *)("TCHAR")))))), (int32_t)(10)))));
                            }
                        }
                        if (J2CMap_has(kv, ((const void *)("SYNCHRO")))) {
                            (r->synchro = ((int32_t)(J2C_parseIntRadix((const char *)(((const char *)(J2CMap_get(kv, ((const void *)("SYNCHRO")))))), (int32_t)(10)))));
                        }
                        if (J2CMap_has(kv, ((const void *)("LIFE")))) {
                            (r->life = ((int32_t)(J2C_parseIntRadix((const char *)(((const char *)(J2CMap_get(kv, ((const void *)("LIFE")))))), (int32_t)(10)))));
                        }
                        if (J2CMap_has(kv, ((const void *)("SYNCHROSPEED")))) {
                            (r->speed = ((float)(J2C_parseFloat((const char *)(((const char *)(J2CMap_get(kv, ((const void *)("SYNCHROSPEED"))))))))));
                        }
                        const char * aa = (J2CMap_has(kv, ((const void *)("AFTER-ANO"))) ? ((const char *)(J2CMap_get(kv, ((const void *)("AFTER-ANO"))))) : ((const char *)(J2CMap_get(kv, ((const void *)("AFTERANO"))))));
                        if ((aa != NULL)) {
                            (r->afterAno = ((int32_t)(J2C_parseIntRadix((const char *)(aa), (int32_t)(10)))));
                        }
                        (r->dec = (J2CMap_has(kv, ((const void *)("SYNCHRO"))) || J2CMap_has(kv, ((const void *)("LIFE")))));
                        J2CList_add(CharT_trules, (void *)(r));
                        if ((r->sub != NULL)) {
                            J2CList_addUniqueK(CharT_subFolders, (void *)(J2C_strkeep(r->sub)), J2C_K_STR);
                        }
                        if ((r->asub != NULL)) {
                            J2CList_addUniqueK(CharT_subFolders, (void *)(J2C_strkeep(r->asub)), J2C_K_STR);
                        }
                        J2C_ex_pop(&j2c_tf2);
                    } else {
                        void *j2c_te2 = j2c_tf2.exc;
                        if (J2C_ex_is(j2c_te2, J2C_EX_RuntimeException)) {
                            void * e = j2c_te2;
                            (void)e;
                            Log_w("CharT", J2C_concat("linha inválida ignorada: ", line));
                        }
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
            } else {
                if ((reader != NULL)) {
                    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                    BufferedReader_close(reader);
                }
                j2c_tr1 = 1;
                J2C_throw(j2c_te1);
            }
        }
        if (!j2c_tr1) {
            if ((reader != NULL)) {
                /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
                BufferedReader_close(reader);
            }
        }
    }
}

/* completo: 0 TODO */
J2CList * CharT_formNodesFor(int32_t base) {
    CharT_refreshRules();
    J2CList * out = J2CList_new();
    J2CList * seen = J2CList_new();
    J2CList * q = J2CList_new();
    Form * start = Form_new(base, NULL);
    J2CList_addUniqueK(seen, (void *)(J2C_strkeep(J2C_concat(Str_valueOfI((int32_t)(base)), "/"))), J2C_K_STR);
    J2CList_add(q, (void *)(start));
    while ((!(J2CList_size(q) == 0))) {
        {
        Form * a = J2CList_pollFirst(q);
        for (int32_t k = 0; (k < J2CList_size(CharT_trules)); (k++)) {
            {
            TRule * r = ((TRule *)(J2CList_get(CharT_trules, k)));
            if ((r->achar != a->ch)) {
                continue;
            }
            if (((r->asub == NULL) ? (a->sub != NULL) : (!Str_eq(r->asub, a->sub)))) {
                continue;
            }
            Form * d = Form_new(r->tchar, r->sub);
            if (J2CList_addUniqueK(seen, (void *)(J2C_strkeep(J2C_concat(J2C_concat(Str_valueOfI((int32_t)(r->tchar)), "/"), ((r->sub == NULL) ? "" : r->sub)))), J2C_K_STR)) {
                {
                J2CList_addUniqueK(out, (void *)(d), J2C_K_PTR);
                J2CList_add(q, (void *)(d));
                }
            }
            }
        }
        }
    }
    return out;
}

/* completo: 0 TODO */
J2CList * CharT_formsFor(int32_t base) {
    J2CList * out = J2CList_new();
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(CharT_formNodesFor(base)); j2c_iNone++) {
        Form * f = (Form *)J2CList_get(CharT_formNodesFor(base), j2c_iNone);
        if (((f->sub == NULL) && (f->ch != base))) {
            J2CList_addUniqueK(out, J2C_box(f->ch), J2C_K_INT);
        }
    }
    return out;
}

/* completo: 0 TODO */
bool CharT_Back(int32_t i, int32_t i2, bool isDec) {
    (CharT_check = false);
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            CharT_refreshRules();
            TCBManajer * tcb = GlobalWork_getTCBM(Utility_GetGlobalWork());
            const char * cur = FormCache_m_curSub(i2);
            for (int32_t k = 0; (k < J2CList_size(CharT_trules)); (k++)) {
                {
                TRule * r = ((TRule *)(J2CList_get(CharT_trules, k)));
                if ((r->dec != isDec)) {
                    continue;
                }
                if (((r->achar != FormCache_curChar(i2)) || (TCBManajer_LoadData[i2] != i))) {
                    continue;
                }
                if (((r->asub == NULL) ? (cur != NULL) : (!Str_eq(r->asub, cur)))) {
                    continue;
                }
                if ((!FormCache_has__1(i2, r->tchar, r->sub))) {
                    continue;
                }
                if ((((r->life == (-1)) || (TCBManajer_Life[(i2 - 3)] <= r->life)) && ((r->synchro == (-1)) || (TCBManajer_Synchro[(i2 - 3)] <= r->synchro)))) {
                    {
                    if ((r->afterAno >= 0)) {
                        {
                        if ((CharT_pend[(i2 - 3)] != r)) {
                            {
                            (CharT_pend[(i2 - 3)] = r);
                            (CharT_pendSeen[(i2 - 3)] = false);
                            }
                        }
                        break;
                        }
                    }
                    (CharT_iPlayerNoT = r->tchar);
                    (CharT_iPlayerSubT = J2C_strkeep(r->sub));
                    (CharT_synchrospeed = r->speed);
                    (CharT_check = true);
                    break;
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
    return CharT_check;
}

/* completo: 0 TODO */
void CharT_resetPending(void) {
    (CharT_pend[0] = (CharT_pend[1] = NULL));
    (CharT_pendSeen[0] = (CharT_pendSeen[1] = false));
}

/* completo: 0 TODO */
int32_t CharT_pollAfterAno(int32_t slot) {
    TRule * r;
    (r = CharT_pend[slot]);
    if ((r == NULL)) {
        return 0;
    }
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * cur = FormCache_m_curSub((slot + 3));
            if ((((FormCache_curChar((slot + 3)) != r->achar) || ((r->asub == NULL) ? (cur != NULL) : (!Str_eq(r->asub, cur)))) || (!FormCache_has__1((slot + 3), r->tchar, r->sub)))) {
                {
                (CharT_pend[slot] = NULL);
                int32_t j2c_return_2 = 0;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
                }
            }
            TCB * t = TCBManajer_tcbPlayer[slot];
            ObjReq * o = ((t != NULL) ? t->obj : NULL);
            if ((o == NULL)) {
                int32_t j2c_return_3 = 0;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
            }
            bool volatile fire = false;
            if ((o->ano == r->afterAno)) {
                {
                (CharT_pendSeen[slot] = true);
                (fire = ((o->wActFlag & 2) != 0));
                }
            } else if (CharT_pendSeen[slot]) {
                {
                (fire = true);
                }
            }
            if ((!fire)) {
                int32_t j2c_return_4 = 0;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_4;
            }
            (CharT_pend[slot] = NULL);
            (CharT_iPlayerNoT = r->tchar);
            (CharT_iPlayerSubT = J2C_strkeep(r->sub));
            (CharT_synchrospeed = r->speed);
            (CharT_check = true);
            int32_t j2c_return_5 = (r->dec ? 1 : 2);
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_5;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                (CharT_pend[slot] = NULL);
                return 0;
            }
        }
    }
}

/* completo: 0 TODO */
bool CharT_initT(int32_t i) {
    if (CharT_check) {
        {
        (CharT_check = false);
        return TCBManajer_SwitchCharacter__1(GlobalWork_getTCBM(Utility_GetGlobalWork()), Utility_GetGlobalWork(), i, CharT_iPlayerNoT, CharT_iPlayerSubT, false);
        }
    }
    return false;
}

/* completo: 0 TODO */
const char * CharT_getLineSplit(const char * line, const char * str, const char * str2) {
    return Str_replaceAll(Str_trim(Str_split(Str_split(line, str)[1], str2)[0]), "\\s+", "");
}

/* completo: 0 TODO */
const char * CharT_checkT(const char * line) {
    if (((!Str_contains(line, "SYNCHRO")) && (!Str_contains(line, "LIFE")))) {
        (line = Str_replaceAll(Str_trim(Str_split(line, "TCHAR:")[1]), "\\s+", ""));
    } else if (Str_contains(line, "SYNCHRO:")) {
        (line = Str_replaceAll(Str_trim(Str_split(Str_split(line, "TCHAR:")[1], "SYNCHRO:")[0]), "\\s+", ""));
    } else if (Str_contains(line, "SYNCHROSPEED:")) {
        (line = Str_replaceAll(Str_trim(Str_split(Str_split(line, "TCHAR:")[1], "SYNCHROSPEED:")[0]), "\\s+", ""));
    } else {
        (line = Str_replaceAll(Str_trim(Str_split(Str_split(line, "TCHAR:")[1], "LIFE:")[0]), "\\s+", ""));
    }
    return line;
}

/* completo: 0 TODO */
int32_t CharT_getMaxTChar(Context * context) {
    int32_t volatile max = 0;
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            const char * filePath = File_getAbsolutePath(AndroidData_getFile(context, "Config/CharTransformation.dac"));
            BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(filePath));
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                if (Str_startsWith(line, "ACHAR:")) {
                    {
                    (max++);
                    }
                }
                }
            }
            BufferedReader_close(reader);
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
    return max;
}

/* completo: 0 TODO */
GameData * * CharT_InitTransformations(GlobalWork * var1) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            GameData * * volatile t = J2C_NEWARR(GameData *, CharT_getMaxTChar(Utility_activ));
            for (int32_t i = 0; (i < J2C_ALEN(t)); (i++)) {
                {
                (t[i] = GameData_new());
                const char * filePath = File_getAbsolutePath(AndroidData_getFile(Utility_activ, "Config/CharTransformation.dac"));
                BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(filePath));
                const char * volatile line = NULL;
                int32_t volatile i2 = 0;
                while (((line = BufferedReader_readLine(reader)) != NULL)) {
                    {
                    if ((i2 >= i)) {
                        {
                        (i2 = ((int32_t)(J2C_parseIntRadix((const char *)(CharT_checkT(line)), (int32_t)(10)))));
                        break;
                        }
                    }
                    (i2++);
                    }
                }
                TCBManajer * tcbm = GlobalWork_getTCBM(var1);
                const char * volatile var5 = j2c_virt_GetResName2_3((void *)(tcbm), var1, 6, i2);
                if (((!Str_isEmpty(TCBManajer_slotpath)) || (!Str_isEmpty(TCBManajer_slotprefix)))) {
                    {
                    bool slotCheck = TCBManajer_CheckSlot(tcbm, var1, var5);
                    if ((!slotCheck)) {
                        (var5 = Str_replace(Str_replace(var5, TCBManajer_slotpath, ""), TCBManajer_slotprefix, ""));
                    }
                    }
                }
                (t[i]->id = i2);
                j2c_virt_Init_4_GlobalWork_String_int_int((void *)(t[i]), var1, var5, 2, 0);
                }
            }
            GameData * * j2c_return_2 = t;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_2;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                Utility_showToast__1(J2C_concat("InitTransformation: ", J2C_ex_toString(e)));
                LogUtil_log(J2C_concat("InitTransformation: ", J2C_ex_toString(e)));
                return NULL;
            }
        }
    }
}

/* completo: 0 TODO */
void CharT_saveLogToFile(const char * message, bool z, Context * context) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    File * logFile = Utility_getFile("log.txt");
    if ((!File_exists(logFile))) {
        {
        File_createNewFile(logFile);
        }
    }
    BufferedWriter * writer = BufferedWriter_newFileWriter(FileWriter_newAppend(logFile, z));
    BufferedWriter_write(writer, message);
    BufferedWriter_newLine(writer);
    BufferedWriter_close(writer);
}

/* parcial: 18 TODO */
void CharT_logAllIntValues(TCBManajer * tcbmanajer2, Context * context) {
    J2CSB * logMessage = J2CSB_new();
    int32_t * fields = 0;
    for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(fields); j2c_iNone++) {
        int32_t field = fields[j2c_iNone];
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_IllegalAccessException };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                J2C_TODO("metodo inexistente", "Field.setAccessible");
                if (J2C_TODO("metodo de objeto sem tipo", "equals")) {
                    {
                    int32_t value = J2C_TODO("metodo inexistente", "Field.getInt");
                    J2CSB_append(J2CSB_appendI(J2CSB_append(J2CSB_append(logMessage, J2C_TODO("metodo inexistente", "Field.getName")), ": "), value), "\n");
                    }
                } else if (J2C_TODO("metodo de objeto sem tipo", "equals")) {
                    {
                    int32_t * array = ((int32_t *)(j2c_virt_get_1((void *)(field), tcbmanajer2)));
                    J2CSB_append(J2CSB_append(J2CSB_append(J2CSB_append(logMessage, J2C_TODO("metodo inexistente", "Field.getName")), ": "), J2C_TODO("Arrays.toString")), "\n");
                    }
                } else if (J2C_TODO("metodo de objeto sem tipo", "equals")) {
                    {
                    int32_t * * array = ((int32_t * *)(j2c_virt_get_1((void *)(field), tcbmanajer2)));
                    J2CSB_append(J2CSB_append(J2CSB_append(J2CSB_append(logMessage, J2C_TODO("metodo inexistente", "Field.getName")), ": "), J2C_TODO("Arrays.deepToString")), "\n");
                    }
                } else if (J2C_TODO("metodo de objeto sem tipo", "equals")) {
                    {
                    int8_t * array = ((int8_t *)(j2c_virt_get_1((void *)(field), tcbmanajer2)));
                    J2CSB_append(J2CSB_append(J2CSB_append(J2CSB_append(logMessage, J2C_TODO("metodo inexistente", "Field.getName")), ": "), J2C_TODO("Arrays.toString")), "\n");
                    }
                } else if (J2C_TODO("metodo de objeto sem tipo", "equals")) {
                    {
                    int8_t * * array = ((int8_t * *)(j2c_virt_get_1((void *)(field), tcbmanajer2)));
                    J2CSB_append(J2CSB_append(J2CSB_append(J2CSB_append(logMessage, J2C_TODO("metodo inexistente", "Field.getName")), ": "), J2C_TODO("Arrays.deepToString")), "\n");
                    }
                }
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_IllegalAccessException)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2CSB_append(J2CSB_append(logMessage, J2C_TODO("metodo inexistente", "Field.getName")), ": [Acesso Negado]\n");
                }
            }
        }
        }
    }
    CharT_saveLogToFile(J2CSB_str(logMessage), false, context);
}

void CharT__clinit(void) {
    CharT_synchrospeed = 0;
    CharT_iPlayerNoT = 0;
    CharT_iPlayerSubT = NULL;
    CharT_KV = Pattern_compile("([A-Za-z][A-Za-z\\-_]*):\\s*(\\S+)");
    CharT_trules = J2CList_new();
    CharT_subFolders = J2CList_new();
    CharT_trulesStamp = INT64_MIN;
    CharT_pend = J2C_NEWARR(TRule *, 2);
    CharT_pendSeen = J2C_NEWARR(bool, 2);
}

