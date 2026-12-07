/* j2c v4: ErrCtx (de SprBuilder.java) */
#ifndef J2C_ERRCTX_H
#define J2C_ERRCTX_H

typedef struct ErrCtx {
    int32_t __cls;
    ErrorReporter * reporter;
    const char * fileName;
    void * movieIndex;
    void * layerIndex;
    void * animIndex;
    void * frIndex;
} ErrCtx;


void ErrCtx___init(ErrCtx *self, ErrorReporter * reporter, const char * fileName);
ErrCtx *ErrCtx_new(ErrorReporter * reporter, const char * fileName);
void ErrCtx_report(ErrCtx *self, const char * fieldTag, const char * message);
#endif
