/* j2c v4: touhouflowerstap$1_anon1 (de touhouflowerstap$1.java) */
#ifndef J2C_TOUHOUFLOWERSTAP$1_ANON1_H
#define J2C_TOUHOUFLOWERSTAP$1_ANON1_H

typedef struct touhouflowerstap$1_anon1 {
    int32_t __cls;
    touhouflowerstap$1 *j2c_outer;
    BroadcastReceiver * onComplete;
} touhouflowerstap$1_anon1;


void touhouflowerstap$1_anon1___init(touhouflowerstap$1_anon1 *self);
touhouflowerstap$1_anon1 *touhouflowerstap$1_anon1_new(touhouflowerstap$1 *j2c_outer);
void touhouflowerstap$1_anon1_onDownloadStart(touhouflowerstap$1_anon1 *self, const char * url, const char * userAgent, const char * contentDisposition, const char * mimeType, int64_t contentLength);
#endif
