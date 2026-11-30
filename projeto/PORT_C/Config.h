/* j2c v4: Config (de Config.java) */
#ifndef J2C_CONFIG_H
#define J2C_CONFIG_H

typedef struct Config {
    int32_t __cls;
    View * viewJoy;
    View * viewButtons;
    View * viewButton;
    float dX;
    float dY;
    float scaleFactor;
} Config;

extern int32_t Config_Joy;
extern int32_t Config_Joy2;
extern int32_t Config_Buttons;
extern int32_t Config_Button;
extern const char * Config_filename;
extern File * Config_file;

void Config___init(Config *self);
Config *Config_new(void);
void Config_initFile(void);
int32_t Config_getJoy(void);
int32_t Config_getButtons(void);
int32_t Config_getButton(void);
int32_t Config_getJoy2(void);
void Config_onCreate(Config *self, Bundle * savedInstanceState);
View * Config_createDraggableBox(Config *self, int32_t x, int32_t y, const char * label);
void Config_resetPositions(Config *self);
void Config_savePositions(Config *self);
void Config_loadPositions(void);
void Config_updateBoxPosition(Config *self, View * box, int32_t x, int32_t y);
void Config__clinit(void);
#endif
