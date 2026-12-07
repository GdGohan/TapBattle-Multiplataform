/* j2c v4: NewsData (de NewsData.java) */
#ifndef J2C_NEWSDATA_H
#define J2C_NEWSDATA_H

typedef struct NewsData {
    int32_t __cls;
    const char * dl_url;
    const char * end;
    const char * start;
    const char * web_url;
    const char * imageUrl;
    AndroidGLTexture * updateTexture;
    int8_t * img;
    bool created;
    bool imgReady;
} NewsData;

extern NewsData * NewsData_news;
extern bool NewsData_draw;
extern SimpleDateFormat * NewsData_FORMAT;

void NewsData___init(NewsData *self, const char * raw);
NewsData *NewsData_new(const char * raw);
void NewsData_createNews(void);
void NewsData_drawBanner(GlobalWork * gw);
Date * NewsData_parseDate(NewsData *self, const char * v);
bool NewsData_isValid(NewsData *self);
const char * NewsData_getImageUrl(NewsData *self);
void NewsData_loadUpdateTexture(NewsData *self, GL10 * gl, NewsData * data);
void NewsData_drawUpdate(NewsData *self, GL10 * gl, GlobalWork * gw);
void NewsData_start(void);
void NewsData_stop(void);
NewsData * NewsData_load(File * iniFile);
const char * NewsData_readFirstValue__0(File * file);
const char * NewsData_readFirstValue__1(const char * content);
const char * NewsData_readTextFromUrl(const char * urlStr);
bool NewsData_checkDate(NewsData *self, int32_t i);
const char * NewsData_getDataURL(NewsData *self);
const char * NewsData_getWebURL(NewsData *self);
int8_t * NewsData_readDataFromUrl(NewsData *self, const char * urlStr);
void NewsData__clinit(void);
#endif
