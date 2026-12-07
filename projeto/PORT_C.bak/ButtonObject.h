/* j2c v4: ButtonObject (de Controller.java) */
#ifndef J2C_BUTTONOBJECT_H
#define J2C_BUTTONOBJECT_H

typedef struct ButtonObject {
    int32_t __cls;
    Controller *j2c_outer;
    int32_t Angle;
    int32_t Counter;
    int32_t GestureDirection;
    int32_t * Key;
    int32_t * KeyCode;
    int32_t * OldKey;
    int32_t * Pos;
    int32_t * PosNow;
    int32_t * PosRange;
    int32_t Pross;
    int32_t * Range;
    int32_t SkipKey;
    int32_t Speed;
    int32_t Status;
    float StickRange;
    int32_t Type;
    int32_t * Work;
    int32_t iKeepFrame;
    int32_t iTouchCount;
    Controller * this$0;
} ButtonObject;


void ButtonObject___init(ButtonObject *self, Controller * var1);
ButtonObject *ButtonObject_new(Controller *j2c_outer, Controller * var1);
void ButtonObject_clear(ButtonObject *self);
#endif
