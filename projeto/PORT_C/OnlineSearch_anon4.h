/* j2c v4: OnlineSearch_anon4 (de OnlineSearch.java) */
#ifndef J2C_ONLINESEARCH_ANON4_H
#define J2C_ONLINESEARCH_ANON4_H

typedef struct OnlineSearch_anon4 {
    int32_t __cls;
    OnlineSearch *j2c_outer;
} OnlineSearch_anon4;


void OnlineSearch_anon4___init(OnlineSearch_anon4 *self);
OnlineSearch_anon4 *OnlineSearch_anon4_new(OnlineSearch *j2c_outer);
void OnlineSearch_anon4_onItemClick(OnlineSearch_anon4 *self, AdapterView * parent, View * view, int32_t position, int64_t id);
#endif
