/* j2c v4: OnlineStoreActivity_anon10 */
#include "j2c_all.h"

void OnlineStoreActivity_anon10___init(OnlineStoreActivity_anon10 *self) {
    if (!self) return;
}

OnlineStoreActivity_anon10 *OnlineStoreActivity_anon10_new(OnlineStoreActivity *j2c_outer, File * j2c_cap_out, const char * j2c_cap_url) {
    OnlineStoreActivity_anon10 *self = (OnlineStoreActivity_anon10 *)J2C_OBJECT_CALLOC(1, sizeof(OnlineStoreActivity_anon10));
    if (!self) return NULL;
    self->__cls = OnlineStoreActivity_anon10_CLSID;
    self->j2c_outer = j2c_outer;
    self->out = j2c_cap_out;
    self->url = J2C_strkeep(j2c_cap_url);
    OnlineStoreActivity_anon10___init(self);
    return self;
}

/* parcial: 2 TODO */
void OnlineStoreActivity_anon10_onResult(OnlineStoreActivity_anon10 *self, bool replaced) {
    if (replaced) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                InputStream * volatile is = NULL;
                if ((!Str_startsWith(self->url, "http"))) {
                    (is = Utility_getFileIn__0(J2C_concat("Store/Online/", self->url)));
                } else {
                    (is = J2C_TODO("metodo de objeto externo", "URL.openStream"));
                }
                if ((is == NULL)) {
                    {
                    Utility_showToast__1("Error trying to open URL stream.");
                    J2C_ex_pop(&j2c_tf1);
                    return;
                    }
                }
                FileOutputStream * fos = FileOutputStream_new(self->out);
                int8_t * buf = J2C_NEWARR(int8_t, 4096);
                int32_t volatile len;
                while (((len = InputStream_readArray(is, buf)) > 0)) {
                    OutputStream_write(((OutputStream *)(fos)), buf, 0, len);
                }
                FileOutputStream_close(fos);
                InputStream_close(is);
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
    } else {
        {
        Utility_showToast__1("Operation cancelled");
        }
    }
}

