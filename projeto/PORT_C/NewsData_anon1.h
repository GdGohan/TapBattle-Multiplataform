/* j2c v4: NewsData_anon1 (de NewsData.java) */
#ifndef J2C_NEWSDATA_ANON1_H
#define J2C_NEWSDATA_ANON1_H

typedef struct NewsData_anon1 {
    int32_t __cls;
    NewsData *j2c_outer;
    NewsData * data;
} NewsData_anon1;


void NewsData_anon1___init(NewsData_anon1 *self);
NewsData_anon1 *NewsData_anon1_new(NewsData *j2c_outer, NewsData * j2c_cap_data);
void NewsData_anon1_run(NewsData_anon1 *self);
#endif
