/* j2c v4: Elem */
#include "j2c_all.h"

void Elem___init(Elem *self) {
    if (!self) return;
}

Elem *Elem_new(void) {
    Elem *self = (Elem *)J2C_OBJECT_CALLOC(1, sizeof(Elem));
    if (!self) return NULL;
    self->__cls = Elem_CLSID;
    self->name = "";
    self->type = "image";
    self->file = "";
    self->dir = "";
    self->text = "";
    self->action = "";
    self->layer = "front";
    self->align = "";
    self->valign = "";
    self->fit = "stretch";
    self->font = "";
    self->size = 16;
    self->color = 0xFFFFFFFF;
    self->outline = 0xFF000000;
    self->outlineW = 0;
    self->alpha = 255;
    self->pad = 0;
    self->bold = true;
    self->img = Entry_2_new();
    self->curId = (-1);
    self->txtKey = "";
    self->action_code = NewMenu_BTN_NONE;
    self->ref = "";
    self->group = (-1);
    self->actor = (-1);
    self->act = (-1);
    self->atx = NewMenu_NONE;
    self->aty = NewMenu_NONE;
    self->link = (-1);
    self->lano = (-1);
    self->z = 0;
    self->prioRaw = "";
    self->repeat = "";
    self->sx = 100;
    self->sy = 100;
    self->pvisible = true;
    Elem___init(self);
    return self;
}

/* parcial: 10 TODO */
void Elem_collect(Elem *self, J2CList * out) {
    if ((J2C_TODO("campo inexistente", "Entry.tex") != NULL)) {
        J2CList_add(out, (void *)(J2C_TODO("campo inexistente", "Entry.tex")));
    }
    if (((self->cur != NULL) && (J2C_TODO("campo inexistente", "Entry.tex") != NULL))) {
        J2CList_add(out, (void *)(J2C_TODO("campo inexistente", "Entry.tex")));
    }
    if (((self->prev != NULL) && (J2C_TODO("campo inexistente", "Entry.tex") != NULL))) {
        J2CList_add(out, (void *)(J2C_TODO("campo inexistente", "Entry.tex")));
    }
    if ((self->txt != NULL)) {
        J2CList_add(out, (void *)(self->txt));
    }
    (J2C_TODO("campo inexistente", "Entry.tex") = NULL);
    (J2C_TODO("campo inexistente", "Entry.data") = NULL);
    (J2C_TODO("campo inexistente", "Entry.retryAt") = 0LL);
    (J2C_TODO("campo inexistente", "Entry.missing") = false);
    (self->cur = NULL);
    (self->prev = NULL);
    (self->curId = (-1));
    (self->txt = NULL);
    (self->txtKey = "");
}

/* completo: 0 TODO */
void Elem_dispose(Elem *self, GL10 * gl) {
    J2CList * l = J2CList_new();
    Elem_collect(self, l);
    for (int32_t j2c_iNone = 0; j2c_iNone < J2CList_size(l); j2c_iNone++) {
        AndroidGLTexture * t = (AndroidGLTexture *)J2CList_get(l, j2c_iNone);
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
}

