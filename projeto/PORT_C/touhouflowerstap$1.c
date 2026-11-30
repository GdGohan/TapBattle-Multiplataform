/* j2c v4: touhouflowerstap$1 */
#include "j2c_all.h"

void touhouflowerstap$1___init(touhouflowerstap$1 *self) {
    if (!self) return;
}

touhouflowerstap$1 *touhouflowerstap$1_new(void) {
    touhouflowerstap$1 *self = (touhouflowerstap$1 *)J2C_OBJECT_CALLOC(1, sizeof(touhouflowerstap$1));
    if (!self) return NULL;
    self->__cls = touhouflowerstap$1_CLSID;
    self->Version_name = "";
    self->i = J2C_TODO("new de classe externa", "Intent");
    touhouflowerstap$1___init(self);
    return self;
}

/* parcial: 14 TODO */
void touhouflowerstap$1_initialize(touhouflowerstap$1 *self, Bundle * bundle) {
    (self->linear2 = ((LinearLayout *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    (self->webview1 = ((WebView *)(J2C_TODO("metodo desconhecido", "findViewById"))));
    J2C_TODO("metodo de objeto sem tipo", "setJavaScriptEnabled");
    J2C_TODO("metodo de objeto sem tipo", "setSupportZoom");
    (self->dialog = AlertDialogBuilder_new(NULL));
    J2C_TODO("metodo de objeto externo", "WebView.setWebViewClient");
    J2C_TODO("metodo de objeto externo", "WebView.setDownloadListener");
}

/* parcial: 10 TODO */
void touhouflowerstap$1_onCreate(touhouflowerstap$1 *self, Bundle * bundle) {
    J2C_TODO("super sem base traduzida");
    J2C_TODO("metodo desconhecido", "setContentView");
    touhouflowerstap$1_initialize(self, bundle);
    if ((J2C_TODO("campo de objeto sem tipo", "SDK_INT") < 23)) {
        {
        touhouflowerstap$1_initializeLogic(self);
        }
    } else if (((J2C_TODO("metodo desconhecido", "checkSelfPermission") == (-1)) || (J2C_TODO("metodo desconhecido", "checkSelfPermission") == (-1)))) {
        {
        J2C_TODO("metodo desconhecido", "requestPermissions");
        }
    } else {
        {
        touhouflowerstap$1_initializeLogic(self);
        }
    }
}

/* parcial: 1 TODO */
void touhouflowerstap$1_onRequestPermissionsResult(touhouflowerstap$1 *self, int32_t requestCode, const char * * permissions, int32_t * grantResults) {
    J2C_TODO("super sem base traduzida");
    if ((requestCode == 1000)) {
        {
        touhouflowerstap$1_initializeLogic(self);
        }
    }
}

/* parcial: 4 TODO */
void touhouflowerstap$1_initializeLogic(touhouflowerstap$1 *self) {
    (self->Version_name = "null");
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    (self->Version_name = J2C_strkeep(J2C_TODO("campo de objeto sem tipo", "versionName")));
    AlertDialogBuilder_setMessage(self->dialog, "Checar Atualização?\nCheck Update?");
    AlertDialogBuilder_setPositiveButton(self->dialog, "Checar\nCheck", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(touhouflowerstap$1_anon2_new(self)));
    AlertDialogBuilder_setNegativeButton(self->dialog, "Cancelar\nCancel", (DialogClickCb)j2c_tramp_DialogClickCb_onClick_2, (void *)(touhouflowerstap$1_anon3_new(self)));
    Dialog_show(AlertDialogBuilder_create(self->dialog));
}

/* completo: 0 TODO */
void touhouflowerstap$1_onBackPressed(touhouflowerstap$1 *self) {
    touhouflowerstap$1_exit(self);
}

/* parcial: 6 TODO */
void touhouflowerstap$1_exit(touhouflowerstap$1 *self) {
    J2C_TODO("metodo de objeto externo", "Intent.setAction");
    J2C_TODO("metodo de objeto externo", "Intent.setClass");
    J2C_TODO("metodo desconhecido", "startActivity");
}

