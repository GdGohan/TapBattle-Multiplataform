/* j2c v4: Entry (de NewMenu.java) */
#ifndef J2C_ENTRY_2_H
#define J2C_ENTRY_2_H

typedef struct Entry_2 {
    int32_t __cls;
    AndroidGLTexture * tex;
    int8_t * data;
    int64_t retryAt;
    bool missing;
} Entry_2;


void Entry_2___init(Entry_2 *self);
Entry_2 *Entry_2_new(void);
void Entry_2_dispose(Entry_2 *self, GL10 * gl);
#endif
