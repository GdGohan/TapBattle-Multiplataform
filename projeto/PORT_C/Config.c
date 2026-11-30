/* j2c v4: Config */
#include "j2c_all.h"

int32_t Config_Joy;
int32_t Config_Joy2;
int32_t Config_Buttons;
int32_t Config_Button;
const char * Config_filename;
File * Config_file;
void Config___init(Config *self) {
    if (!self) return;
}

Config *Config_new(void) {
    Config *self = (Config *)J2C_OBJECT_CALLOC(1, sizeof(Config));
    if (!self) return NULL;
    self->__cls = Config_CLSID;
    self->scaleFactor = 1.0f;
    Config___init(self);
    return self;
}

/* completo: 0 TODO */
void Config_initFile(void) {
    File * dir = Utility_getFolder("");
    (Config_file = File_new2(dir, Config_filename));
}

/* completo: 0 TODO */
int32_t Config_getJoy(void) {
    Config_initFile();
    Config_loadPositions();
    return Config_Joy;
}

/* completo: 0 TODO */
int32_t Config_getButtons(void) {
    Config_initFile();
    Config_loadPositions();
    return Config_Buttons;
}

/* completo: 0 TODO */
int32_t Config_getButton(void) {
    Config_initFile();
    Config_loadPositions();
    return Config_Button;
}

/* completo: 0 TODO */
int32_t Config_getJoy2(void) {
    Config_initFile();
    Config_loadPositions();
    return Utility_GetXAR(Config_Joy2);
}

/* parcial: 14 TODO */
void Config_onCreate(Config *self, Bundle * savedInstanceState) {
    J2C_TODO("super sem base traduzida");
    FrameLayout * layout = FrameLayout_new();
    View_setBackgroundColor(layout, 4278190080);
    Config_initFile();
    Config_loadPositions();
    (self->viewJoy = Config_createDraggableBox(self, (Config_Joy * 2), 550, "Joy"));
    (self->viewButtons = Config_createDraggableBox(self, (Config_Buttons + 1088), 550, "Buttons"));
    (self->viewButton = Config_createDraggableBox(self, (Config_Button + 1868), 550, "Button"));
    ViewGroup_addView(layout, self->viewJoy, NULL);
    ViewGroup_addView(layout, self->viewButtons, NULL);
    ViewGroup_addView(layout, self->viewButton, NULL);
    Button * resetButton = Button_new(self);
    TextView_setText(resetButton, "Reset");
    LayoutParams * resetParams = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.gravity") = (Gravity_BOTTOM | Gravity_START));
    LayoutParams_setMargins(resetParams, 100, 0, 0, 50);
    View_setLayoutParams(resetButton, resetParams);
    View_setOnClickListener(resetButton, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(Config_anon1_new(self)));
    ViewGroup_addView(layout, resetButton, NULL);
    Button * saveButton = Button_new(self);
    TextView_setText(saveButton, "Save");
    LayoutParams * saveParams = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.gravity") = (Gravity_BOTTOM | Gravity_END));
    LayoutParams_setMargins(saveParams, 0, 0, 100, 50);
    View_setLayoutParams(saveButton, saveParams);
    View_setOnClickListener(saveButton, (OnClickCb)j2c_tramp_OnClickCb_onClick_1, (void *)(Config_anon2_new(self)));
    ViewGroup_addView(layout, saveButton, NULL);
    J2C_TODO("metodo desconhecido", "setContentView");
}

/* parcial: 3 TODO */
View * Config_createDraggableBox(Config *self, int32_t x, int32_t y, const char * label) {
    TextView * box = TextView_new(self);
    View_setBackgroundColor(box, 4294967295);
    TextView_setText(box, label);
    TextView_setTextColor(box, 4278190080);
    TextView_setGravity(box, Gravity_CENTER);
    LayoutParams * params = J2C_TODO("new de classe externa", "LayoutParams");
    (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = x);
    (J2C_TODO("campo de objeto externo", "LayoutParams.topMargin") = y);
    View_setLayoutParams(box, params);
    View_setOnTouchListener(box, (OnViewTouchCb)j2c_tramp_OnViewTouchCb_onTouch_2, (void *)(Config_anon3_new(self, params)));
    return box;
}

/* completo: 0 TODO */
void Config_resetPositions(Config *self) {
    Config_updateBoxPosition(self, self->viewJoy, ((int32_t)((Config_Joy * 2))), 550);
    Config_updateBoxPosition(self, self->viewButtons, ((int32_t)((Config_Buttons + 1088))), 550);
    Config_updateBoxPosition(self, self->viewButton, ((int32_t)((Config_Button + 1868))), 550);
}

/* parcial: 3 TODO */
void Config_savePositions(Config *self) {
    /* try: o corpo nao lanca excecoes no runtime C; catch inalcancavel (j2c: throw_sites) */
    int32_t x1 = (((int32_t)(((LayoutParams *)(J2C_TODO("API externa sem esse metodo", "View.getLayoutParams"))))) - (Config_Joy * 2));
    int32_t x2 = ((((int32_t)(((LayoutParams *)(J2C_TODO("API externa sem esse metodo", "View.getLayoutParams"))))) - Config_Buttons) + 1088);
    int32_t x3 = ((((int32_t)(((LayoutParams *)(J2C_TODO("API externa sem esse metodo", "View.getLayoutParams"))))) - Config_Button) + 1668);
    FileWriter * writer = FileWriter_new(Config_file);
    FileWriter_write(writer, J2C_concat(J2C_concat(J2C_concat(J2C_concat(Str_valueOfI((int32_t)(x1)), "\n"), Str_valueOfI((int32_t)(x2))), "\n"), Str_valueOfI((int32_t)(x3))));
    FileWriter_close(writer);
}

/* completo: 0 TODO */
void Config_loadPositions(void) {
    if (File_exists(Config_file)) {
        {
        {
            J2CExFrame j2c_tf1;
            static const int32_t j2c_tc1[] = { J2C_EX_Exception };
            J2C_ex_push(&j2c_tf1, j2c_tc1, 1);
            if (setjmp(j2c_tf1.jb) == 0) {
                BufferedReader * reader = BufferedReader_newFileReader(FileReader_new(Config_file));
                (Config_Joy = ((int32_t)(J2C_parseIntRadix((const char *)(BufferedReader_readLine(reader)), (int32_t)(10)))));
                (Config_Buttons = ((int32_t)(J2C_parseIntRadix((const char *)(BufferedReader_readLine(reader)), (int32_t)(10)))));
                (Config_Button = ((int32_t)(J2C_parseIntRadix((const char *)(BufferedReader_readLine(reader)), (int32_t)(10)))));
                (Config_Joy2 = Config_Joy);
                BufferedReader_close(reader);
                J2C_ex_pop(&j2c_tf1);
            } else {
                void *j2c_te1 = j2c_tf1.exc;
                if (J2C_ex_is(j2c_te1, J2C_EX_Exception)) {
                    void * e = j2c_te1;
                    (void)e;
                    J2C_ex_printStackTrace(e);
                    (Config_Joy = 90);
                    (Config_Joy2 = 90);
                    (Config_Buttons = 430);
                    (Config_Button = (-50));
                }
            }
        }
        }
    }
}

/* parcial: 3 TODO */
void Config_updateBoxPosition(Config *self, View * box, int32_t x, int32_t y) {
    LayoutParams * params = ((LayoutParams *)(J2C_TODO("API externa sem esse metodo", "View.getLayoutParams")));
    (J2C_TODO("campo de objeto externo", "LayoutParams.leftMargin") = x);
    (J2C_TODO("campo de objeto externo", "LayoutParams.topMargin") = y);
    View_setLayoutParams(box, params);
}

void Config__clinit(void) {
    Config_Joy = 90;
    Config_Joy2 = Config_Joy;
    Config_Buttons = 430;
    Config_Button = (-50);
    Config_filename = "Config.sav";
}

