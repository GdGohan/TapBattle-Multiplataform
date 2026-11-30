/* j2c v4: OnlineStoreActivity_anon2 */
#include "j2c_all.h"

void OnlineStoreActivity_anon2___init(OnlineStoreActivity_anon2 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon2 *OnlineStoreActivity_anon2_new(OnlineStoreActivity *j2c_outer) {
    OnlineStoreActivity_anon2 *self = (OnlineStoreActivity_anon2 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon2));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon2_CLSID;
    self->j2c_outer = j2c_outer;
    OnlineStoreActivity_anon2___init(self);
    return self;
}

/* parcial: 5 TODO */
void OnlineStoreActivity_anon2_run(OnlineStoreActivity_anon2 *self) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_IOException };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            File * txt = File_new2(self->j2c_outer->localStorePath, "link.txt");
            if ((txt == NULL)) {
                J2C_ex_pop(&j2c_tf1);
                return;
            }
            BufferedReader * br = BufferedReader_newFileReader(FileReader_new(txt));
            const char * volatile url = BufferedReader_readLine(br);
            bool volatile z = false;
            if (((url != NULL) && Str_startsWith(url, "//"))) {
                (url = BufferedReader_readLine(br));
            }
            if ((((url == NULL) || Str_isEmpty(url)) || (!Str_startsWith(url, "http")))) {
                (z = true);
            }
            BufferedReader_close(br);
            BufferedReader * volatile reader = NULL;
            FileInputStream * volatile filein = NULL;
            if ((Utility_DebugMode2() && z)) {
                (filein = Utility_getFileIn__0("Store/Online/OnlineStoreExample.ini"));
            }
            if ((filein == NULL)) {
                {
                URL * u = J2C_TODO("new de classe externa", "URL");
                HttpURLConnection * conn = ((HttpURLConnection *)(J2C_TODO("metodo de objeto externo", "URL.openConnection")));
                InputStream * iniStream = J2C_TODO("metodo de objeto externo", "HttpURLConnection.getInputStream");
                (reader = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader")));
                }
            } else {
                {
                (reader = BufferedReader_new(J2C_TODO("new de classe externa", "InputStreamReader")));
                }
            }
            J2CSB * sb = J2CSB_new();
            const char * volatile line = NULL;
            while (((line = BufferedReader_readLine(reader)) != NULL)) {
                {
                J2C_TODO("String.append");
                }
            }
            (self->j2c_outer->iniContent = J2C_strkeep(J2CSB_str(sb)));
            Handler * h = Handler_new(Looper_getMainLooper());
            Handler_post(h, (Runnable)OnlineStoreActivity_anon2_anon1_run, OnlineStoreActivity_anon2_anon1_new(self));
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

