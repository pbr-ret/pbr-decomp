#pragma once

#include "ds/convert_save.hpp"
#include "ds/pokemon.hpp"

#include <revolution/types.h>

class GStexture;
struct Unk80058EA0;
struct Unk8025402C;
struct Unk802540F8;

#define UNK_8047DAE0_PAGE_SIZE 15 // the found Pokemon on a page
#define UNK_8047DAE0_MAX_BOX_POKEMON (MAX_PC_BOXES * MAX_MONS_PER_BOX)
#define UNK_8047DAE0_MAX_POKEMON (MAX_PARTY_SIZE + UNK_8047DAE0_MAX_BOX_POKEMON)
#define UNK_8047DAE0_CHOICE_SEARCH 19 // the search, in the choice of a box
#define UNK_8047DAE0_CELL_NONE 31

// What to search for.
enum Unk8047DAE0Search {
    UNK_8047DAE0_SEARCH_SPECIES,
    UNK_8047DAE0_SEARCH_NICKNAME,
    UNK_8047DAE0_SEARCH_LEVEL,
    UNK_8047DAE0_SEARCH_TYPE,
    UNK_8047DAE0_SEARCH_HELD_ITEM,
    UNK_8047DAE0_SEARCH_GENDER,
    UNK_8047DAE0_SEARCH_MARKINGS,
    UNK_8047DAE0_SEARCH_COUNT,
};

// The order of the shown list.
enum Unk8047DAE0Order {
    UNK_8047DAE0_ORDER_NONE,
    UNK_8047DAE0_ORDER_LEVEL_FALLING,
    UNK_8047DAE0_ORDER_LEVEL_RISING,
    UNK_8047DAE0_ORDER_TYPE,
};

// The object of the storage screen.
// TODO The destructor was probably inline, but splits.txt has its code at the start of 800F8AC4, so it is defined
// there.
//
// size: 0x27F0
struct Unk8047DAE0 {
    // Small pictures of the boxes.
    /* 0x0000 */ GStexture *_0000[MAX_PC_BOXES];
    // The files of the layouts; _00b0 has their handles.
    /* 0x0048 */ void *_0048[15];
    /* 0x0084 */ void *_0084;
    /* 0x0088 */ s32 _0088; // index of the callbacks given to fn_80253F6C

    // Times when the movements of the layouts started, or 0.
    /* 0x0090 */ f64 _0090;
    /* 0x0098 */ f64 _0098;
    /* 0x00A0 */ f64 _00a0;

    /* 0x00A8 */ u16 _00a8; // kind of search, Unk8047DAE0Search
    /* 0x00AA */ u16 _00aa; // state of the screen, see fn_800EA3A8
    /* 0x00AC */ u16 _00ac; // state of a search, see fn_800F3E9C
    /* 0x00AE */ u16 _00ae; // result of the screen, returned by fn_800EA338
    /* 0x00B0 */ s16 _00b0[15];
    // 0 for the party, 1 to 18 for a box, 19 for the search; then the page of the found Pokemon.
    /* 0x00CE */ u16 _00ce_15_10 : 6;
    // The selected cell of the grid of the box or of the party, or place on the page, or 31.
    /* 0x00CE */ u16 _00ce_9_5 : 5;
    /* 0x00CE */ u16 _00ce_4_3 : 2; // direction of a movement: 1 before, 2 after
    /* 0x00CE */ u16 _00ce_2_1 : 2; // mode, given to fn_800E9F50
    /* 0x00CE */ u16 _00ce_0 : 1;
    /* 0x00D0 */ u16 _00d0_15_14 : 2; // Unk8047DAE0Order
    /* 0x00D0 */ u16 _00d0_13_11 : 3; // index of the current list of _00d2, which is the number of searches applied
    /* 0x00D0 */ u16 _00d0_10_9 : 2;  // direction of the choices of a search: 1 out of the screen, 2 onto it
    /* 0x00D0 */ u16 _00d0_8_7 : 2;   // direction of the list of held items: 1 page before, 2 page after
    /* 0x00D0 */ u16 _00d0_6_1 : 6;   // one bit per party member
    /* 0x00D0 */ u16 _00d0_0 : 1;
    // Lists of Pokemon: 0 to 5 for the party, then the Pokemon of the boxes.
    /* 0x00D2 */ u16 _00d2[UNK_8047DAE0_SEARCH_COUNT + 1][UNK_8047DAE0_MAX_POKEMON];
    /* 0x22F2 */ u16 _22f2[UNK_8047DAE0_MAX_POKEMON];      // the shown list, sorted by fn_800F7A70
    /* 0x2736 */ s16 _2736[UNK_8047DAE0_SEARCH_COUNT + 1]; // lengths of the lists _00d2
    /* 0x2746 */ u8 _unk2746[0x2];
    /* 0x2748 */ u16 _2748[UNK_8047DAE0_SEARCH_COUNT]; // the chosen value for each kind of search
    /* 0x2756 */ u8 _2756[UNK_8047DAE0_SEARCH_COUNT];  // the kinds of search, in the order of their use
    /* 0x275D */ u8 _275d[0x36];                       // one bit per held item
    /* 0x2793 */ u8 _2793;                             // one bit per group of held items
    /* 0x2794 */ u8 _2794;                             // page of the list of held items
    /* 0x2795 */ u8 _2795;                             // number of items in the list
    /* 0x2796 */ s8 _2796[MAX_PC_BOXES];               // number of Pokemon in each box
    /* 0x27A8 */ u8 _27a8[0x44];                       // one bit per Pokemon of the boxes
    /* 0x27EC */ u8 _27ec;                             // place in _2756 of the search that is chosen
    /* 0x27ED */ u8 _unk27ED[0x3];

    ~Unk8047DAE0();
};

// An entry of the list of held items.
// size: 0x2
struct Unk8047D978 {
    /* 0x0 */ u16 _0_15_1 : 15; // item
    /* 0x0 */ u16 _0_0 : 1;
};

/* 0x8047D978 */ extern Unk8047D978 lbl_8047D978[174];
/* 0x8047DAE0 */ extern Unk8047DAE0 lbl_8047DAE0;
/* 0x804802D0 */ extern u16 lbl_804802D0[10][32]; // texts of layout elements
/* 0x80417570 */ extern u8 lbl_80417570[17];      // the types, in the order of the list of types
/* 0x8063EF18 */ extern u16 lbl_8063EF18[2];
/* 0x8063EF1C */ extern u16 lbl_8063EF1C[2];
/* 0x8063EF20 */ extern u16 lbl_8063EF20[2];
/* 0x8063EF24 */ extern u8 lbl_8063EF24;  // the selected button of the box
/* 0x8063EF25 */ extern u8 lbl_8063EF25;  // alpha of the elements of the last drawn box
/* 0x8063EF28 */ extern f64 lbl_8063EF28; // when the wait at the end of a search started
/* 0x8063EF30 */ extern u16 lbl_8063EF30; // the button of the chosen group of held items
/* 0x8063EF32 */ extern u16 lbl_8063EF32; // the value of _00d0_13_11 after that wait

void fn_800E9740();
void fn_800E9838(int arg0);
void fn_800E9E50();
void fn_800E9F50(u32 arg0);
s32 fn_800EA338();
s16 fn_800EA380(u32 layout);
void fn_800EA3A8(f32 deltaTime);
void fn_800ED1FC();
void fn_800ED200(s16 handle);
void fn_800ED418(s16 handle);
void fn_800ED608(s16 handle);
void fn_800ED730(s16 handle);
void fn_800ED9E8(s16 handle, Unk8025402C *element);
void fn_800EDA78(s16 handle, Unk8025402C *element);
void fn_800EDB00(s16 handle, Unk8025402C *element);
void fn_800EDF30(s16 handle, Unk8025402C *element);
void fn_800EE730(s16 handle, Unk8025402C *element);
void fn_800EE98C(s16 handle, Unk8025402C *element);
void fn_800EEAF8(s16 handle, Unk8025402C *element);
void fn_800EEFE0(s16 handle, Unk8025402C *element);
void fn_800EF044(s16 handle, Unk8025402C *element);
void fn_800EF22C(s16 handle, Unk802540F8 *element);
void fn_800EF304(s16 handle, Unk802540F8 *element);
void fn_800F0CCC(s16 handle, Unk802540F8 *element);
void fn_800F1938(s16 handle, Unk802540F8 *element);
void fn_800F1B50(s16 handle, Unk802540F8 *element);
void fn_800F2134(s16 handle, Unk802540F8 *element);
void fn_800F27C4(s16 handle, Unk802540F8 *element);
void fn_800F2BB4(s16 handle, Unk802540F8 *element);
void fn_800F2D80(s16 handle, Unk802540F8 *element);
void fn_800F2F38(s16 handle, Unk802540F8 *element);
void fn_800F3114(s16 handle, Unk802540F8 *element);
const u16 *fn_800F3228();
BoxPokemon *fn_800F3294(BoxPokemon *boxMon, u32 *position, BOOL previous);
BoxPokemon *fn_800F346C(BoxPokemon *boxMon, u32 *position, BOOL previous);
BOOL fn_800F3648(BoxPokemon *boxMon, u32 slot, BOOL previous);
void fn_800F3818();
void fn_800F3E9C(u32 arg0);
void fn_800F684C();
BOOL fn_800F6918(u32 character, BoxPokemon *boxMon, BOOL isNickname);
void fn_800F6A4C(u8 teamIndex, Unk80058EA0 *arg1);
BOOL fn_800F72F0(BoxPokemon *teamMon, BoxPokemon *boxMon);
u16 fn_800F78A4(u32 arg0);
void fn_800F796C(u32 arg0, u32 arg1);
void fn_800F7A70(s32 order);
void *fn_800F8094(u32 fsysId, u32 fileId);
void fn_800F8114(void *file);
u16 fn_800F8120(s32 box);
void fn_800F8270();
