/* j2c v4: OnlineSearch_anon7 (de OnlineSearch.java) */
#ifndef J2C_ONLINESEARCH_ANON7_H
#define J2C_ONLINESEARCH_ANON7_H

typedef struct OnlineSearch_anon7 {
    int32_t __cls;
    OnlineSearch *j2c_outer;
    EditText * input;
} OnlineSearch_anon7;


void OnlineSearch_anon7___init(OnlineSearch_anon7 *self);
OnlineSearch_anon7 *OnlineSearch_anon7_new(OnlineSearch *j2c_outer, EditText * j2c_cap_input);
void OnlineSearch_anon7_onClick(OnlineSearch_anon7 *self, DialogInterface * dialog, int32_t which);
#endif
