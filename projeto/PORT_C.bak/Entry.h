/* j2c v4: Entry (de MenuKit.java) */
#ifndef J2C_ENTRY_H
#define J2C_ENTRY_H

typedef struct Entry {
    int32_t __cls;
    const char * key;
    const char * label;
    const char * extra;
} Entry;


void Entry___init(Entry *self, const char * key, const char * label, const char * extra);
Entry *Entry_new(const char * key, const char * label, const char * extra);
#endif
