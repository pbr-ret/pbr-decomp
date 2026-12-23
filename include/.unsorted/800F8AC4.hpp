#pragma once

#include "ds/pokemon.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

class GScamera;
struct Unk80036F88;
struct Unk8025402C;
struct Unk802540F8;

// Pokemon after or before the shown one, or NULL; index is updated.
typedef BoxPokemon *(*Unk800F9404Callback0)(BoxPokemon *boxMon, u32 *index, BOOL previous);
// TRUE when there is no Pokemon before (previous) or after the shown one.
typedef BOOL (*Unk800F9404Callback1)(BoxPokemon *boxMon, u32 index, BOOL previous);
// Pokemon of the party around the shown one, or NULL; index is updated.
typedef Pokemon *(*Unk800F94E0Callback)(Pokemon *mon, u32 *index, s32 arg2);

// The object of the status screen of a Pokemon.
// size: 0x100
struct Unk800F8AC4 {
    // The layouts and their handles.
    /* 0x00 */ void *_00[16];
    /* 0x40 */ s16 _40[16];
    /* 0x60 */ u32 _60;
    /* 0x64 */ s32 _64; // index of the callbacks given to fn_80253F6C, or -1
    /* 0x68 */ u16 _68; // mode given to fn_800F8BF4
    /* 0x6C */ Unk800F9404Callback0 _6c;
    /* 0x70 */ Unk800F94E0Callback _70;
    /* 0x74 */ Unk800F9404Callback1 _74;
    /* 0x78 */ BoxPokemon *_78;
    /* 0x7C */ BoxPokemon *_7c;
    /* 0x80 */ Pokemon *_80;
    /* 0x84 */ Pokemon *_84;
    /* 0x88 */ u16 _88[0x20]; // name of the original trainer
    /* 0xC8 */ u32 _c8;
    /* 0xCC */ u32 _cc; // step of the screen
    /* 0xD0 */ u32 _d0; // enabled buttons of fn_80059A3C: bit n - 1 for the button n, the top bit for 20
    /* 0xD4 */ u8 _unkD4[0x4];
    /* 0xD8 */ GScamera *_d8;
    /* 0xDC */ GScamera *_dc; // the one that _d8 replaces in the render target
    /* 0xE0 */ Unk80036F88 *_e0;
    /* 0xE4 */ u16 _e4_15 : 1;
    /* 0xE4 */ u16 _e4_14 : 1;
    /* 0xE4 */ u16 _e4_13 : 1; // whether the shown model is shiny
    /* 0xE4 */ u16 _e4_12_0 : 13;
    // Gender, species, form and personality of the shown model.
    /* 0xE6 */ u8 _e6;
    /* 0xE8 */ u16 _e8;
    /* 0xEA */ u16 _ea;
    /* 0xEC */ u32 _ec;
    /* 0xF0 */ u8 _f0;
    /* 0xF1 */ u8 _f1;
    /* 0xF2 */ u8 _f2;
    /* 0xF3 */ u8 _f3;
    /* 0xF4 */ u8 _f4;
    /* 0xF8 */ u32 _f8; // message of the button of the layout 2
    /* 0xFC */ u8 _unkFC[0x4];
};

// How the status screen places and scales the model of a species.
// size: 0x10
struct Unk80418508 {
    /* 0x0 */ Vec _0;
    /* 0xC */ f32 _c;
};

/* 0x80418508 */ extern Unk80418508 lbl_80418508[495]; // indexed by species
/* 0x80480550 */ extern Unk800F8AC4 lbl_80480550;
/* 0x8063D530 */ extern Unk800F8AC4 *lbl_8063D530;

void fn_800F8B04();
void fn_800F8BF4(int mode);
void fn_800F92D8();
void fn_800F9404(
    BoxPokemon *boxMon, BoxPokemon *arg1, u32 index, Unk800F9404Callback0 callback0, Unk800F9404Callback1 callback1);
void fn_800F94E0(Pokemon *mon, Pokemon *arg1, u32 index, Unk800F94E0Callback callback);
void fn_800F959C();
s32 fn_800F95AC();
BOOL fn_800F95DC();
void fn_800F962C();
void fn_800F97C0(f32 deltaTime);
void fn_800FD4D8();
void fn_800FD4DC(s16 handle, Unk8025402C *element);
void fn_800FD76C(s16 handle, Unk802540F8 *element);
void fn_800FD99C(s16 handle, Unk8025402C *element);
void fn_800FDA90(s16 handle, Unk802540F8 *element);
void fn_800FDF3C(s16 handle, Unk8025402C *element);
void fn_800FE0E4(s16 handle, Unk802540F8 *element);
void fn_800FE1E4(s16 handle, Unk8025402C *element);
void fn_800FE250(s16 handle, Unk802540F8 *element);
void fn_800FE2D0(s16 handle, Unk8025402C *element);
void fn_800FE368(s16 handle, Unk802540F8 *element);
void fn_800FE7B4(s16 handle);
void fn_800FE8E4(s16, Unk8025402C *);
void fn_800FE8E8(s16 handle, Unk802540F8 *element);
void fn_800FEAF8(s16 handle, Unk8025402C *element);
void fn_800FEC90(s16, Unk802540F8 *);
void fn_800FEC94(s16 handle, Unk8025402C *element);
void fn_800FECF8(s16 handle, Unk802540F8 *element);
void fn_800FF6A4(s16 handle, Unk8025402C *element);
void fn_800FF9D8(s16 handle, Unk802540F8 *element);
void fn_80100218(s16 handle, Unk8025402C *element);
void fn_8010086C(s16 handle, Unk802540F8 *element);
void fn_8010190C(s16, Unk8025402C *);
void fn_80101910(s16 handle, Unk802540F8 *element);
void fn_80101B30(s16, Unk8025402C *);
void fn_80101B34(s16 handle, Unk802540F8 *element);
void fn_80101C18();
u32 fn_80101E58(int gender);
void fn_80101E88();
void fn_80101FC4();
u16 fn_80102024(s32 slot);
u16 fn_801020DC(s32 slot);
u16 fn_80102194(s32 slot);
void fn_8010224C(s16 handle, Unk802540F8 *element);
void fn_8010243C(Pokemon *mon, GSvec *arg1);
void fn_80102480(Pokemon *mon, GSvec *scale);
void fn_8010258C(s16 handle, Unk802540F8 *element);
s32 fn_80102E5C(s32 x, s32 y, s16 arg2, s16 arg3, u32 color);
s32 fn_80102EFC(u32 message, s32 x, s32 y, s16 arg3, s16 arg4, u32 color);
s32 fn_80103E50(s32 x, s32 y, s16 arg2, s16 arg3, u32 color);
s32 fn_80104210(s32 x, s32 y, s16 arg2, s16 arg3, u32 color);
u16 fn_801042E4(u32 location);
