/* j2c v4: smap_anon18 */
#include "j2c_all.h"

void smap_anon18___init(smap_anon18 *self) {
    if (!self) return;
}

smap_anon18 *smap_anon18_new(smap *j2c_outer) {
    smap_anon18 *self = (smap_anon18 *)J2C_OBJECT_CALLOC(1, sizeof(smap_anon18));
    if (!self) return NULL;
    self->__cls = smap_anon18_CLSID;
    self->j2c_outer = j2c_outer;
    smap_anon18___init(self);
    return self;
}

/* parcial: 8 TODO */
void smap_anon18_onClick(smap_anon18 *self, View * view) {
    if (self->j2c_outer->song5) {
        {
        (self->j2c_outer->song5 = false);
        MediaPlayer_pause(self->j2c_outer->mp);
        return;
        }
    }
    (self->j2c_outer->song5 = true);
    File * file = File_new2(J2C_TODO("metodo inexistente", "smap.getCacheDir"), "bgm_11.ogg");
    if ((!File_exists(file))) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                InputStream * open = J2C_TODO("metodo de objeto sem tipo", "open");
                FileOutputStream * fileOutputStream = FileOutputStream_new(file);
                int8_t * bArr = J2C_NEWARR(int8_t, 1024);
                while (true) {
                    {
                    int32_t read = InputStream_readArray(open, bArr);
                    if ((read == (-1))) {
                        {
                        break;
                        }
                    }
                    OutputStream_write(((OutputStream *)(fileOutputStream)), bArr, 0, read);
                    }
                }
                InputStream_close(open);
                FileOutputStream_close(fileOutputStream);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                    (file = AndroidData_getFile(self->j2c_outer, "bgm_11.ogg"));
                }
            }
        }
        }
    }
    (self->j2c_outer->mp = MediaPlayer_create(J2C_TODO("metodo inexistente", "smap.getApplicationContext"), Uri_fromFile(File_new(File_getAbsolutePath(file)))));
    MediaPlayer_setLooping(self->j2c_outer->mp, true);
    MediaPlayer_start(self->j2c_outer->mp);
    SeekBar_setMax(self->j2c_outer->seekbar1, MediaPlayer_getDuration(self->j2c_outer->mp));
    (self->j2c_outer->t = smap_anon18_anon1_new(self));
    Timer_scheduleAtFixedRate(self->j2c_outer->_timer, (Task)j2c_tramp_Task_run_0, (void *)(self->j2c_outer->t), 0, 250);
    J2C_TODO("API externa sem esse metodo", "LinearLayout.setBackgroundResource");
}

