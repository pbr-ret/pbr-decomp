#pragma once

#include "ds/party.hpp"
#include "ds/pokemon.hpp"

#include <revolution/types.h>

class GStexture;
struct PCStorage;
struct TrainerInfo;
struct Unk8011C974;
struct Unk80058EA0;
struct Unk8015F6E0;
struct Unk80165894;
struct Unk8025402C;
struct Unk802540F8;

// The modes of the menu.
enum Unk8011E1FC_1938 {
    UNK_8011E1FC_MODE_TWO_PLAYERS = 1,
    UNK_8011E1FC_MODE_MULTI       = 2,
    UNK_8011E1FC_MODE_KNOCKOUT    = 3,
};

// Whether the team of a player follows the rules.
enum Unk8011E1FC_978 {
    UNK_8011E1FC_TEAM_UNKNOWN,
    UNK_8011E1FC_TEAM_ALLOWED,
    UNK_8011E1FC_TEAM_REFUSED,
};

// The step of the selection of a team.
enum Unk8011E1FC_9ac {
    UNK_8011E1FC_SELECTION_SEND,
    UNK_8011E1FC_SELECTION_RECEIVE,
    UNK_8011E1FC_SELECTION_DONE,
};

// The Pokemon that a player selects, exchanged with the Nintendo DS of the player.
// size: 0xC
struct Unk8011E1FC_97C {
    /* 0x0 */ u8 _0[MAX_PARTY_SIZE]; // for each Pokemon: rank in the selection from 1, or 7 when it is not allowed
    /* 0x6 */ u8 _6;                 // whether the selection is not valid yet
    /* 0x7 */ u8 _7; // kind of selection: 0 single, 1 double, 2 multi, 3 exchange battle, 4 the Pokemon to exchange
    /* 0x8 */ u8 _unk8[0x4];
};

// The object of the scene 0xAF1, the menus of a battle with the teams of Nintendo DS systems.
// size: 0x1AE0
struct Unk8011E1FC {
    // The layouts and their handles.
    /* 0x0000 */ void *_000[48];
    /* 0x00C0 */ s16 _0c0[48];
    /* 0x0120 */ u32 _120;             // button chosen on the screen
    /* 0x0124 */ s32 _124;             // index of the callback given to fn_80253F6C, or -1
    /* 0x0128 */ u32 _128;             // step of the scene
    /* 0x012C */ u16 _12c;             // screen, which selects the title
    /* 0x012E */ u16 _12e;             // message under the menu of the modes
    /* 0x0130 */ u16 _130;             // step of the reception of the storage of a Nintendo DS card
    /* 0x0132 */ u8 _132[4];           // blinking color of the names that are not received yet
    /* 0x0138 */ Unk8015F6E0 *_138[4]; // the saves
    /* 0x0148 */ Unk8015F6E0 *_148;
    /* 0x014C */ Unk8011C974 *_14c;
    /* 0x0150 */ f64 _150;
    /* 0x0158 */ u8 _158; // whether there is a save
    /* 0x0159 */ u8 _159;
    /* 0x015A */ u16 _15a; // save under the pointer, 4 for the back button
    /* 0x015C */ u8 _15c;  // first button of the choice of the save
    /* 0x0160 */ u32 _160; // button chosen on the screen
    /* 0x0164 */ u16 _164; // first stadium that the list shows
    /* 0x0166 */ u16 _166; // next value of _164
    /* 0x0168 */ u16 _168; // number of stadiums
    /* 0x016A */ u16 _16a; // row of the chosen stadium, from 1
    /* 0x016C */ u16 _16c; // animation during which _164 takes the value of _166
    /* 0x016E */ u16 _16e[16];
    /* 0x018E */ u8 _18e; // button of the chosen stadium, from 1
    /* 0x0190 */ u16 _190[0x20];
    // The connected players.
    /* 0x01D0 */ Unk80165894 *_1d0[8];
    /* 0x01F0 */ TrainerInfo *_1f0[8];
    /* 0x0210 */ u8 _210[8]; // whether the trainer is a girl
    /* 0x0218 */ Party *_218[8];
    /* 0x0238 */ PCStorage *_238;
    /* 0x023C */ u32 _23c;   // bit n: the name of the player n is shown
    /* 0x0240 */ u32 _240;   // number of connected players
    /* 0x0244 */ u32 _244;   // the previous value of _240
    /* 0x0248 */ u8 _248;    // whether the time _150 must start again
    /* 0x024C */ u32 _24c;   // number of players of the battle
    /* 0x0250 */ u8 _250[8]; // seat of each player from 1, or 0xFF
    /* 0x0258 */ u8 _258[4]; // slot of each seat from 1: 1 and 3 are on one side, 2 and 4 on the other
    /* 0x025C */ u8 _unk25C[0xA];
    // A message box, then the step, the animation and the layout to go back to.
    /* 0x0266 */ u16 _266;
    /* 0x0268 */ u16 _268;
    /* 0x026A */ u16 _26a;
    /* 0x026C */ u16 _26c;
    // The layout that fades out when a player leaves, and its animation.
    /* 0x026E */ u16 _26e;
    /* 0x0270 */ u16 _270;
    // Position of the layouts 29 and 30.
    /* 0x0274 */ f32 _274;
    /* 0x0278 */ f32 _278;
    /* 0x027C */ f32 _27c;
    /* 0x0280 */ f32 _280;
    /* 0x0284 */ u8 _unk284[0x6EC];
    /* 0x0970 */ s32 _970;
    /* 0x0974 */ u32 _974_31 : 1;
    /* 0x0974 */ u32 _974_30_27 : 4; // texts of the layout 4
    /* 0x0974 */ u32 _974_26 : 1;
    /* 0x0974 */ u32 _974_25_18 : 8; // why the reception failed
    /* 0x0974 */ u32 _974_17 : 1;
    /* 0x0974 */ u32 _974_16 : 1;
    /* 0x0974 */ u32 _974_15 : 1;
    /* 0x0974 */ u32 _974_14 : 1;
    /* 0x0974 */ u32 _974_13 : 1; // whether the communication is lost
    /* 0x0974 */ u32 _974_12 : 1;
    /* 0x0974 */ u32 _974_11 : 1;
    /* 0x0974 */ u32 _974_10 : 1;
    /* 0x0974 */ u32 _974_9 : 1;
    /* 0x0974 */ u32 _974_8 : 1;   // whether fn_8014FEA8 found an error in a received Pokemon
    /* 0x0974 */ u32 _974_7_0 : 8; // the previous result of fn_801264C4
    /* 0x0978 */ u8 _978[4];       // Unk8011E1FC_978 of each player
    /* 0x097C */ Unk8011E1FC_97C _97c[4];
    /* 0x09AC */ u8 _9ac[4]; // Unk8011E1FC_9ac of each team
    /* 0x09B0 */ u8 _9b0[4]; // player of each team, or 0xFF
    /* 0x09B4 */ u8 _unk9B4[0x4];
    /* 0x09B8 */ Party _9b8[4];
    /* 0x1938 */ u8 _1938;  // Unk8011E1FC_1938
    /* 0x1939 */ u8 _1939;  // battle of the knockout mode, from 1
    /* 0x193A */ u16 _193a; // frames since the communication is lost
    /* 0x193C */ u8 _unk193C[0x20];
    // For each side, then for each of its players: the Pokemon, the name and a row of marks that shows how many
    // Pokemon are selected.
    /* 0x195C */ BoxPokemon *_195c[2][2][MAX_PARTY_SIZE];
    /* 0x19BC */ const u16 *_19bc[2][2];
    /* 0x19CC */ u8 _19cc[2][2][MAX_PARTY_SIZE];
    /* 0x19E4 */ GStexture *_19e4[2];
    /* 0x19EC */ BoxPokemon _19ec;
    /* 0x1A74 */ u16 _1a74[0x14];
    /* 0x1A9C */ u16 _1a9c[0x14];
    // Copies of the save around a battle.
    /* 0x1AC4 */ Unk8015F6E0 *_1ac4;
    /* 0x1AC8 */ Unk8015F6E0 *_1ac8;
    /* 0x1AD0 */ f64 _1ad0;
    /* 0x1AD8 */ u32 _1ad8; // step after the message of a lost player
};

/* 0x80481060 */ extern Unk8011E1FC lbl_80481060; // lbl_8063D560 points to it too
/* 0x8063D558 */ extern Unk8011E1FC *lbl_8063D558;

void fn_8011E1FC();
void fn_8011E258();
void fn_8011EC4C();
void fn_8011F050();
void fn_8011F1C8();
void fn_80125B80();
void fn_80126420(u8 player);
u8 fn_801264C4();
void fn_801266B4(s16 handle, Unk8025402C *element);
void fn_801266E0(s16 handle, Unk802540F8 *element);
void fn_80126934(s16 handle, Unk8025402C *element);
void fn_801269A0(s16 handle, Unk802540F8 *element);
void fn_80126A10(s16 handle, Unk8025402C *element);
void fn_80126B88(s16 handle, Unk802540F8 *element);
void fn_80126BF8(s16 handle);
void fn_80126CAC(s16 handle, Unk8025402C *element);
void fn_80126E40(s16 handle, Unk802540F8 *element);
void fn_8012760C(s16 handle, Unk8025402C *element);
void fn_801278B0(s16 handle, Unk802540F8 *element);
void fn_80127970(s16 handle, Unk8025402C *element);
void fn_80127D90(s16 handle, Unk802540F8 *element);
void fn_80127F9C(s16 handle, Unk8025402C *element);
void fn_801280D8(s16 handle, Unk802540F8 *element);
void fn_801282B4(s16 handle, Unk8025402C *element);
void fn_801283C0(s16 handle, Unk802540F8 *element);
void fn_80128430(s16 handle, Unk8025402C *element);
void fn_80128A14(s16 handle, Unk802540F8 *element);
void fn_801293D8(s16 handle, Unk8025402C *element);
void fn_8012949C(s16 handle, Unk8025402C *element);
void fn_80129560(s16 handle, Unk802540F8 *element);
void fn_80129600(s16 handle, Unk8025402C *element);
void fn_80129800(s16 handle, Unk802540F8 *element);
void fn_80129B50(s16 handle, Unk8025402C *element);
void fn_80129C18(s16 handle, Unk802540F8 *element);
void fn_80129CB8(s16 handle);
void fn_80129CC8(s16 handle, Unk8025402C *element);
void fn_80129E30(s16 handle, Unk802540F8 *element);
void fn_8012A22C(s16 handle, Unk8025402C *element);
void fn_8012A2D8(s16 handle, Unk802540F8 *element);
void fn_8012A414(s16, Unk8025402C *);
void fn_8012A418(s16 handle, Unk802540F8 *element);
void fn_8012A6AC(s16 handle, Unk8025402C *element);
void fn_8012A7E8(s16 handle, Unk802540F8 *element);
void fn_8012B0D0(s16, Unk8025402C *);
void fn_8012B0D4(s16 handle, Unk802540F8 *element);
void fn_8012B19C(s16 handle);
void fn_8012B1E8(s16 handle, Unk8025402C *element);
void fn_8012B214(s16 handle, Unk802540F8 *element);
void fn_8012B240(s16 handle);
void fn_8012B28C(s16 handle, Unk8025402C *element);
void fn_8012B2B8(s16 handle, Unk802540F8 *element);
void fn_8012B2E4(s16 handle, Unk8025402C *element);
void fn_8012B310(s16 handle, Unk802540F8 *element);
void fn_8012B388(s16 handle, Unk8025402C *element);
void fn_8012B504(s16 handle, Unk802540F8 *element);
void fn_8012B60C(s16 handle, Unk8025402C *element);
void fn_8012B7E0(s16 handle, Unk802540F8 *element);
void fn_8012B8FC(u8 seat, s32 x, s32 y, s16 width, s16 height, u32 color);
void fn_8012B99C(s16 handle, Unk8025402C *element);
void fn_8012BCFC(s16 handle, Unk802540F8 *element);
BOOL fn_8012C274();
void fn_8012D098();
void fn_8012D118();
void fn_8012D1DC(u8 seat0, u8 seat1);
BOOL fn_8012D2E8(int player);
void fn_8012D4CC(u32 layout, u32 animation);
void fn_8012D4E4(u32 layout, u32 isVisible);
u32 fn_8012D500(u8 gender);
void fn_8012D530(BoxPokemon *arg0, f32 *arg1, u32 arg2);
void fn_8012D640(BoxPokemon *arg0, f32 *arg1, u32 arg2, int arg3);
void fn_8012D74C(s16 handle);
void fn_8012D8BC(s16 handle);
void fn_8012DA40();
void fn_8012DBA8(u32 step);
void fn_8012DC38(u8 player0, u8 player1, u8 player2, u8 player3);
void fn_8012DFF0();
BOOL fn_8012E208();
BOOL fn_8012E3D4();
void fn_8012E52C(u8 team, u8 selection);
void fn_8012E6CC(u8 team, u8 selection);
void fn_8012E81C();
void fn_8012E950();
BOOL fn_8012EA0C(Unk80058EA0 *team);
void fn_8012ED9C();
void fn_8012EE00();
void fn_8012EE40();
void fn_8012EF60();
BOOL fn_8012EFC8();
BOOL fn_8012F010(u32 index);
BOOL fn_8012F070(u32 index);
