/* j2c v4: string (de R.java) */
#ifndef J2C_STRING_H
#define J2C_STRING_H

typedef struct string {
    int32_t __cls;
} string;

extern int32_t string_app_name;

void string___init(string *self);
string *string_new(void);
void string__clinit(void);
#endif
