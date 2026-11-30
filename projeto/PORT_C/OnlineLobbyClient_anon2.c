/* j2c v4: OnlineLobbyClient_anon2 */
#include "j2c_all.h"

void OnlineLobbyClient_anon2___init(OnlineLobbyClient_anon2 *self) {
    if (!self) return;
}

OnlineLobbyClient_anon2 *OnlineLobbyClient_anon2_new(OnlineLobbyClient *j2c_outer) {
    OnlineLobbyClient_anon2 *self = (OnlineLobbyClient_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineLobbyClient_anon2));
    if (!self) return NULL;
    self->__cls = OnlineLobbyClient_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineLobbyClient_anon2___init(self);
    return self;
}

/* completo: 0 TODO */
void OnlineLobbyClient_anon2_run(OnlineLobbyClient_anon2 *self) {
    while (self->j2c_outer->running) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                const char * line = BufferedReader_readLine(self->j2c_outer->reader);
                if ((line == NULL)) {
                    J2C_ex_pop(&j2c_tf1);
                    break;
                }
                OnlineLobbyClient_handleMessage(self->j2c_outer, Str_trim(line));
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                    break;
                }
            }
        }
        }
    }
    OnlineLobbyClient_closeLobby(self->j2c_outer);
}

