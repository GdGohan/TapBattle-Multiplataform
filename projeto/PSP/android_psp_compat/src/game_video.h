#ifndef GAME_VIDEO_H
#define GAME_VIDEO_H
/* Port de Video.java (rota 1, sobreposicao) + regras de Config/Video.dac.
 * Gatilhos: SE (SEPV:n), fundo (BGPV:nome) e fundo+SE (BGPV:nome SEPV:n).
 * Estado do jogo entra por GvState (PlayerType[0], PlayerType[1], iBackNo; -1 = curinga). */
#include <stdint.h>
#include <stdbool.h>

typedef struct { int player0, player1, backNo; } GvState;

typedef struct GameVideo GameVideo;
/* Gancho para o BGM (bgm.h): chamado com STOPBGM:1 -> pausa e agenda retorno em 'seconds'. */
typedef void (*GvBgmHook)(void *ctx, int seconds, uint32_t nowMs);
void GameVideo_setBgmHook(GameVideo *g, GvBgmHook hook, void *ctx);

GameVideo *GameVideo_new(const char *baseDir);            /* baseDir termina com '/' (AndroidData) */
void GameVideo_free(GameVideo *g);
bool GameVideo_loadFile(GameVideo *g, const char *dacPath);  /* Config/Video.dac */
bool GameVideo_loadText(GameVideo *g, const char *text);      /* para testes */
int  GameVideo_rules(const GameVideo *g);

/* Gatilhos. Retornam 1 se um video foi iniciado, 0 se nao (mas dialogShown pode ficar true, como no Java). */
int  GameVideo_triggerSE(GameVideo *g, int se, const GvState *st, uint32_t nowMs);
int  GameVideo_triggerBG(GameVideo *g, const char *bgm, const GvState *st, uint32_t nowMs);
int  GameVideo_triggerBGSE(GameVideo *g, const char *bgm, int se, const GvState *st, uint32_t nowMs);

/* Composicoes usadas pelo jogo (ver PlaySE2Impl e playBgm em TCBManajer/SoundEffect). */
int  GameVideo_afterSE(GameVideo *g, int se, const char *bgm, const GvState *st, uint32_t now);
int  GameVideo_afterBG(GameVideo *g, const char *bgm, int seBG, const GvState *st, uint32_t now);

void GameVideo_update(GameVideo *g, uint32_t nowMs);   /* prazos (TIME), fim do video e VideoTimeFS */
void GameVideo_tap(GameVideo *g);                       /* PAUSE 2: toque para o video; PAUSE 3: fecha o dialogo */
void GameVideo_draw(const GameVideo *g);
bool GameVideo_dialogIsShown(const GameVideo *g);       /* Video.dialogisshow */
bool GameVideo_pauseGm(const GameVideo *g);             /* Video.pausegm */

/* Portoes de SoundEffect: ver beginX/canPlay abaixo. O loop do jogo repete canPlay enquanto espera,
 * como o while(pausegm) do Java (que bloqueia a thread). */
/* beginX: chamado UMA vez por SE/BG (SoundEffect.MPControlNonStaticSlow). Arma pausegm e VideoTimeFS
 * para as regras de PAUSE 1/3 com essa chave. canPlay: a checagem repetida enquanto o jogo espera. */
bool GameVideo_canPlay(const GameVideo *g);
bool GameVideo_beginSE(GameVideo *g, int se, uint32_t now);
bool GameVideo_beginBG(GameVideo *g, const char *bgm, uint32_t now);
bool GameVideo_beginBGSE(GameVideo *g, const char *bgm, int se, uint32_t now);
bool GameVideo_active(const GameVideo *g);              /* ha video na tela */

#endif
