/* j2c v4: DebugMenu_anon7 */
#include "j2c_all.h"

void DebugMenu_anon7___init(DebugMenu_anon7 *self) {
    if (!self) return;
}

DebugMenu_anon7 *DebugMenu_anon7_new(EditText * j2c_cap_input, EditText * j2c_cap_input2, EditText * j2c_cap_xml) {
    DebugMenu_anon7 *self = (DebugMenu_anon7 *)J2C_OBJECT_CALLOC(1, sizeof(DebugMenu_anon7));
    if (!self) return NULL;
    self->__cls = DebugMenu_anon7_CLSID;
    self->input = j2c_cap_input;
    self->input2 = j2c_cap_input2;
    self->xml = j2c_cap_xml;
    DebugMenu_anon7___init(self);
    return self;
}

/* parcial: 7 TODO */
void DebugMenu_anon7_onClick(DebugMenu_anon7 *self, View * v) {
    const char * txt = J2C_TODO("metodo de objeto sem tipo", "toString");
    const char * txt2 = J2C_TODO("metodo de objeto sem tipo", "toString");
    const char * * xmlIn = J2C_TODO("metodo de objeto sem tipo", "split");
    if (((xmlIn != NULL) && (J2C_ALEN(xmlIn) == 3))) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                XMLBattleAnimationEngine_play(Utility_activ, File_getAbsolutePath(Utility_getFile(J2C_concat("Config/xml/", xmlIn[0]))), ((int32_t)(J2C_parseIntRadix((const char *)(xmlIn[1]), (int32_t)(10)))), ((int32_t)(J2C_parseIntRadix((const char *)(xmlIn[2]), (int32_t)(10)))), true);
                J2C_ex_pop(&j2c_tf1);
                return;
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    return;
                }
            }
        }
        }
    }
    if (((txt != NULL) && (Str_len(txt) > 0))) {
        {
        {
            J2CExFrame j2c_tf2;
            static const int32_t j2c_tc2[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf2, j2c_tc2, 1);
            if (setjmp(j2c_tf2.jb) == 0) {
                int32_t value = ((int32_t)(J2C_parseIntRadix((const char *)(txt), (int32_t)(10))));
                int32_t volatile value2 = 0;
                if (((txt2 != NULL) && (Str_len(txt2) > 0))) {
                    (value2 = ((int32_t)(J2C_parseIntRadix((const char *)(txt2), (int32_t)(10)))));
                }
                GlobalWork * gw = Utility_GetGlobalWork();
                if ((gw != NULL)) {
                    {
                    (gw->debugValue = value);
                    (gw->debugValue2 = value2);
                    }
                }
                J2C_ex_pop(&j2c_tf2);
            } else {
                void *j2c_te2 = j2c_tf2.exc;
                if (J2C_ex_is(j2c_te2, J2C_EX_Exception)) {
                    void * e = j2c_te2;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                }
            }
        }
        }
    }
}

