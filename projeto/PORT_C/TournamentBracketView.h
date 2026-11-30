/* j2c v4: TournamentBracketView (de TournamentBracketView.java) */
#ifndef J2C_TOURNAMENTBRACKETVIEW_H
#define J2C_TOURNAMENTBRACKETVIEW_H

typedef struct TournamentBracketView {
    int32_t __cls;
    int32_t rounds;
    int32_t size;
    int32_t playerSlot;
    int32_t stage;
    int32_t * slots;
    int32_t * * aiWin;
    Paint * line;
    Paint * fill;
    Paint * text;
    J2CMap * icons;
    int32_t iconPx;
    Bitmap * slotNormal;
    Bitmap * slotPlayer;
    Bitmap * slotCurrent;
} TournamentBracketView;


void TournamentBracketView___init(TournamentBracketView *self, Context * c, int32_t rounds, int32_t * slots, int32_t * * aiWin, int32_t playerSlot, int32_t stage);
TournamentBracketView *TournamentBracketView_new(Context * c, int32_t rounds, int32_t * slots, int32_t * * aiWin, int32_t playerSlot, int32_t stage);
Bitmap * TournamentBracketView_icon(TournamentBracketView *self, int32_t id);
float TournamentBracketView_nodeX(TournamentBracketView *self, int32_t level, int32_t b, float w, float colW);
float TournamentBracketView_nodeY(TournamentBracketView *self, int32_t level, int32_t b, float h);
void TournamentBracketView_onDraw(TournamentBracketView *self, Canvas * cv);
#endif
