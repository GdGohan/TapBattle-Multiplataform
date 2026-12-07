/* j2c v4: ErrCtx */
#include "j2c_all.h"

void ErrCtx___init(ErrCtx *self, ErrorReporter * reporter, const char * fileName) {
    if (!self) return;
    (self->reporter = reporter);
    (self->fileName = J2C_strkeep(fileName));
}

ErrCtx *ErrCtx_new(ErrorReporter * reporter, const char * fileName) {
    ErrCtx *self = (ErrCtx *)J2C_OBJECT_CALLOC(1, sizeof(ErrCtx));
    if (!self) return NULL;
    self->__cls = ErrCtx_CLSID;
    ErrCtx___init(self, reporter, fileName);
    return self;
}

/* completo: 0 TODO */
void ErrCtx_report(ErrCtx *self, const char * fieldTag, const char * message) {
    if ((self->reporter == NULL)) {
        return;
    }
    const char * path = J2C_concat(J2C_concat(J2C_concat(J2C_concat("$MOVIE_", ((const char *)(self->movieIndex))), ((self->layerIndex != NULL) ? J2C_concat("/$LAYER_", ((const char *)(self->layerIndex))) : "")), ((self->animIndex != NULL) ? J2C_concat("/$ANIM_", ((const char *)(self->animIndex))) : "")), ((self->frIndex != NULL) ? J2C_concat("/$FR_", ((const char *)(self->frIndex))) : ""));
    ErrorReporter_report__1(self->reporter, Builder_message(Builder_fieldTag(Builder_fileName(Builder_fileKind(CompileError_builder(), "spr"), self->fileName), fieldTag), J2C_concat(J2C_concat(path, " — "), message)));
}

