/* j2c v4: DebugMenu */
#include "j2c_all.h"

bool DebugMenu_isDialogVisible;
AlertDialog * DebugMenu_debugDialog;
void DebugMenu___init(DebugMenu *self) {
    if (!self) return;
}

DebugMenu *DebugMenu_new(void) {
    DebugMenu *self = (DebugMenu *)J2C_OBJECT_CALLOC(1, sizeof(DebugMenu));
    if (!self) return NULL;
    self->__cls = DebugMenu_CLSID;
    DebugMenu___init(self);
    return self;
}

/* completo: 0 TODO */
void DebugMenu_toggleDebugDialog(void) {
    if (DebugMenu_isDialogVisible) {
        {
        DebugMenu_hideDebugDialog();
        }
    } else {
        {
        DebugMenu_showDebugDialog();
        }
    }
}

/* parcial: 18 TODO */
void DebugMenu_showDebugDialog(void) {
    LinearLayout * box = LinearLayout_new(Utility_activ);
    LinearLayout_setOrientation(box, 0);
    View_setPadding(box, 20, 20, 20, 20);
    View_setBackgroundColor(box, 0xFF222222);
    LayoutParams * boxParams = J2C_TODO("new de classe externa", "LayoutParams");
    View_setLayoutParams(box, boxParams);
    EditText * input = EditText_new();
    EditText_setInputType(input, InputType_TYPE_CLASS_NUMBER);
    EditText_setHint(input, "md");
    EditText * input2 = EditText_new();
    EditText_setInputType(input2, InputType_TYPE_CLASS_NUMBER);
    EditText_setHint(input2, "lp: 0");
    Button * close = Button_new(Utility_activ);
    TextView_setText(close, "Close");
    Button * run = Button_new(Utility_activ);
    TextView_setText(run, "Run");
    Button * pr = Button_new(Utility_activ);
    TextView_setText(pr, "Pause Rendering");
    Button * fc = Button_new(Utility_activ);
    TextView_setText(fc, J2C_concat("Camera lock: ", Str_valueOfI((int32_t)(TCBManajer_iCameraLock))));
    Button * cp = Button_new(Utility_activ);
    TextView_setText(cp, J2C_concat("Camera prio: ", Str_valueOfI((int32_t)(TCBManajer__cameraPrio))));
    Button * nd = Button_new(Utility_activ);
    TextView_setText(nd, J2C_concat("News Data: ", Str_valueOfB((bool)(NewsData_draw))));
    EditText * xml = EditText_new();
    EditText_setHint(xml, "xmlAnim. Ex: path|0|1");
    View_setOnClickListener(nd, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(DebugMenu_anon1_new(nd)));
    View_setOnClickListener(nd, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(DebugMenu_anon2_new(nd)));
    View_setOnClickListener(fc, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(DebugMenu_anon3_new(fc)));
    View_setOnClickListener(cp, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(DebugMenu_anon4_new(cp)));
    View_setOnClickListener(pr, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(DebugMenu_anon5_new()));
    View_setOnClickListener(close, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(DebugMenu_anon6_new()));
    View_setOnClickListener(run, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(DebugMenu_anon7_new(input, input2, xml)));
    LayoutParams * editParams = J2C_TODO("new de classe externa", "LayoutParams");
    View_setLayoutParams(input, editParams);
    View_setLayoutParams(input2, editParams);
    View_setLayoutParams(xml, editParams);
    LayoutParams * btnParams = J2C_TODO("new de classe externa", "LayoutParams");
    View_setLayoutParams(close, btnParams);
    View_setLayoutParams(run, btnParams);
    View_setLayoutParams(pr, btnParams);
    View_setLayoutParams(fc, btnParams);
    ViewGroup_addView(box, input, NULL);
    ViewGroup_addView(box, input2, NULL);
    ViewGroup_addView(box, xml, NULL);
    ViewGroup_addView(box, close, NULL);
    ViewGroup_addView(box, run, NULL);
    ViewGroup_addView(box, pr, NULL);
    ViewGroup_addView(box, fc, NULL);
    ViewGroup_addView(box, cp, NULL);
    ViewGroup_addView(box, nd, NULL);
    (DebugMenu_debugDialog = J2C_TODO("metodo de objeto sem tipo", "create"));
    Dialog_show(DebugMenu_debugDialog);
    Window * window = J2C_TODO("metodo de objeto externo", "AlertDialog.getWindow");
    if ((window != NULL)) {
        {
        LayoutParams * params = J2C_TODO("metodo de objeto externo", "Window.getAttributes");
        (J2C_TODO("campo de objeto externo", "LayoutParams.gravity") = (Gravity_BOTTOM | Gravity_CENTER_HORIZONTAL));
        (J2C_TODO("campo de objeto externo", "LayoutParams.y") = 20);
        J2C_TODO("metodo de objeto externo", "Window.setAttributes");
        }
    }
    (DebugMenu_isDialogVisible = true);
}

/* parcial: 1 TODO */
void DebugMenu_hideDebugDialog(void) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    if (((DebugMenu_debugDialog != NULL) && J2C_TODO("metodo de objeto externo", "AlertDialog.isShowing"))) {
        {
        j2c_virt_dismiss_0((void *)(DebugMenu_debugDialog));
        }
    }
    (DebugMenu_isDialogVisible = false);
}

void DebugMenu__clinit(void) {
    DebugMenu_isDialogVisible = false;
}

