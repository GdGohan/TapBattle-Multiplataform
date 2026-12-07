/* j2c v4: Token (de ComboEngine.java) */
#ifndef J2C_TOKEN_H
#define J2C_TOKEN_H

typedef struct Token {
    int32_t __cls;
    int32_t dir;
    int32_t buttons;
    bool neutral;
} Token;


void Token___init(Token *self);
Token *Token_new(void);
#endif
