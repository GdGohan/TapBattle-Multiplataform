static void wifi_btn_click(View *v, void *u) { WifiSearch_onClick((WifiSearch *)u, v); }
static bool wifi_back(const KeyEvent *e, void *u) {              /* BACK/MENU: igual ao onKeyDown da Activity */
    WifiSearch *self = (WifiSearch *)u;
    if (e->action == KeyEvent_ACTION_DOWN && (e->keyCode == 4 || e->keyCode == 82)) { WifiSearch_onKeyDown(self, e->keyCode, (KeyEvent *)e); return true; }
    return false;                                               /* D-pad/OK: navegacao normal da UI */
}
void WifiSearch_onCreate(WifiSearch *self, Bundle * bundle) {
    (void)bundle;
    (self->mContext = NULL);                                     /* Dialog_new(NULL)/Toast: usam a raiz de UI padrao */
    (self->bSearchEnd = false);
    View *root = LinearLayout_new(LinearLayout_VERTICAL);
    View_setPadding(root, 16, 14, 16, 14); View_setBackgroundColor(root, 0xFF14203Cu);
    View *title = TextView_new("Wi-Fi multiplayer"); TextView_setTextSize(title, 20); TextView_setTextColor(title, Color_WHITE);
    ViewGroup_addView(root, title, NULL);
    View *row = LinearLayout_new(LinearLayout_HORIZONTAL);
    (WifiSearch_cancelInt = 2131099649); (WifiSearch_retryInt = 2131099650);
    (self->cancelBtn = (Button *)Button_new("Cancel")); View_setId(self->cancelBtn, WifiSearch_cancelInt);
    (self->retryBtn = (Button *)Button_new("Retry")); View_setId(self->retryBtn, WifiSearch_retryInt);
    View_setOnClickListener(self->cancelBtn, wifi_btn_click, self);
    View_setOnClickListener(self->retryBtn, wifi_btn_click, self);
    ViewGroup_addView(row, self->cancelBtn, NULL); ViewGroup_addView(row, self->retryBtn, NULL);
    LayoutParams rl = LayoutParams_make(LP_WRAP_CONTENT, LP_WRAP_CONTENT); LayoutParams_setMargins(&rl, 0, 10, 0, 0);
    ViewGroup_addView(root, row, &rl);
    UiRoot_setContentView(UiOverlay_root(), root);
    UiOverlay_setBackHandler(wifi_back, self);
    WifiSearch_checkBluetooth(self);
}
