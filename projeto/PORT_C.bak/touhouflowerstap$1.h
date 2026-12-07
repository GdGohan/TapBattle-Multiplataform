/* j2c v4: touhouflowerstap$1 (de touhouflowerstap$1.java) */
#ifndef J2C_TOUHOUFLOWERSTAP$1_H
#define J2C_TOUHOUFLOWERSTAP$1_H

typedef struct touhouflowerstap$1 {
    int32_t __cls;
    const char * Version_name;
    AlertDialogBuilder * dialog;
    Intent * i;
    LinearLayout * linear2;
    WebView * webview1;
} touhouflowerstap$1;


void touhouflowerstap$1___init(touhouflowerstap$1 *self);
touhouflowerstap$1 *touhouflowerstap$1_new(void);
void touhouflowerstap$1_initialize(touhouflowerstap$1 *self, Bundle * bundle);
void touhouflowerstap$1_onCreate(touhouflowerstap$1 *self, Bundle * bundle);
void touhouflowerstap$1_onRequestPermissionsResult(touhouflowerstap$1 *self, int32_t requestCode, const char * * permissions, int32_t * grantResults);
void touhouflowerstap$1_initializeLogic(touhouflowerstap$1 *self);
void touhouflowerstap$1_onBackPressed(touhouflowerstap$1 *self);
void touhouflowerstap$1_exit(touhouflowerstap$1 *self);
#endif
