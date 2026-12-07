/* j2c v4: CompilerSpriteData */
#include "j2c_all.h"

void CompilerSpriteData___init(CompilerSpriteData *self, const char * path) {
    if (!self) return;
    0;
    (self->folderPath = J2C_strkeep(path));
}

CompilerSpriteData *CompilerSpriteData_new(const char * path) {
    CompilerSpriteData *self = (CompilerSpriteData *)J2C_OBJECT_CALLOC(1, sizeof(CompilerSpriteData));
    if (!self) return NULL;
    self->__cls = CompilerSpriteData_CLSID;
    CompilerSpriteData___init(self, path);
    return self;
}

/* parcial: 2 TODO */
bool CompilerSpriteData_Init(CompilerSpriteData *self, GlobalWork * gw, int32_t off, int8_t * src) {
    {
        J2CExFrame j2c_tf1;
        static const int32_t j2c_tc1[] = { J2C_EX_Exception };
        J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
        if (setjmp(j2c_tf1.jb) == 0) {
            SpriteData_Clear(self, gw);
            File * sprFolder = File_new(self->folderPath);
            if ((!File_exists(sprFolder))) {
                bool j2c_return_2 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_2;
            }
            File * * files = File_listFiles(sprFolder);
            if ((files == NULL)) {
                bool j2c_return_3 = false;
                J2C_ex_pop(&j2c_tf1);
                return j2c_return_3;
            }
            J2C_sortPtrs((void **)(files), (int32_t)J2C_ALEN(files), (J2CCmpFn)CompilerSpriteData_anon1_compare, (void *)CompilerSpriteData_anon1_new(self), J2C_K_STR);
            Method * loadTextureMethod = 0;
            J2C_TODO("metodo de objeto externo", "Method.setAccessible");
            for (int32_t j2c_iNone = 0; j2c_iNone < (int32_t)J2C_ALEN(files); j2c_iNone++) {
                File * f = files[j2c_iNone];
                {
                const char * name = Str_toLower(File_getName(f));
                int8_t * volatile fData = NULL;
                {
                    J2CExFrame j2c_tf4;
                    static const int32_t j2c_tc4[] = {  };
                    J2C_ex_push(&j2c_tf4, j2c_tc4, 0);
                    if (setjmp(j2c_tf4.jb) == 0) {
                        FileInputStream * in = FileInputStream_new(f);
                        (fData = J2C_NEWARR(int8_t, ((int32_t)(File_length(f)))));
                        InputStream_readArray(((InputStream *)(in)), fData);
                        FileInputStream_close(in);
                        J2C_ex_pop(&j2c_tf4);
                    } else {
                        void *j2c_te4 = j2c_tf4.exc;
                    }
                }
                if (Str_endsWith(name, ".png")) {
                    {
                    AndroidGLTexture * tex = AndroidGLTexture_new__1();
                    bool success = ((bool)(J2C_TODO("metodo de objeto externo", "Method.invoke")));
                    if (success) {
                        {
                        J2CList_add(self->_imageList, (void *)(tex));
                        }
                    }
                    }
                } else if (Str_endsWith(name, ".bin")) {
                    {
                    (self->pData[0] = fData);
                    }
                }
                }
            }
            bool j2c_return_5 = true;
            J2C_ex_pop(&j2c_tf1);
            return j2c_return_5;
            J2C_ex_pop(&j2c_tf1);
        } else {
            void *j2c_te1 = j2c_tf1.exc;
            if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                void * e = j2c_te1;
                (void)e;
                J2C_ex_printStackTrace(e);
                return false;
            }
        }
    }
}

