/* j2c v4: Result (de DumpMigrator.java) */
#ifndef J2C_RESULT_H
#define J2C_RESULT_H

typedef struct Result {
    int32_t __cls;
    int32_t converted;
    int32_t failed;
    int32_t divergent;
    J2CList * messages;
} Result;


void Result___init(Result *self);
Result *Result_new(void);
const char * Result_toString(Result *self);
#endif
