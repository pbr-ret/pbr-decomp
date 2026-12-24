#pragma once

#include ".unsorted/8011C974.hpp"
#include ".unsorted/8015D390.hpp"
#include "ds/pokemon.hpp"
#include "gs/GSmath.hpp"

#include <revolution/types.h>

struct Unk8025402C;
struct Unk802540F8;

// size: 0xC
struct Unk8006E554_568 {
    /* 0x0 */ u8 _unk0[0x6];
    /* 0x6 */ u8 _6;
    /* 0x7 */ u8 _7;
    /* 0x8 */ u32 _8;
};

// The screens that open and close a battle.
// size: 0x608
struct Unk8006E554 {
    // The steps of the tasks below.
    /* 0x000 */ s32 _000;
    /* 0x004 */ s32 _004;
    /* 0x008 */ s32 _008;
    /* 0x00C */ s32 _00c;
    /* 0x010 */ u32 _010;
    /* 0x014 */ s32 _014;
    /* 0x018 */ u32 _018;
    /* 0x01C */ u32 _01c;
    /* 0x020 */ u32 _020;
    /* 0x024 */ u8 _unk024[0x4];
    /* 0x028 */ u32 _028;
    /* 0x02C */ u32 _02c;
    /* 0x030 */ Unk8011C974 *_030;
    // Texts shown by the layouts.
    /* 0x034 */ u16 _034[40];
    /* 0x084 */ u16 _084[40];
    /* 0x0D4 */ u16 _0d4[40];
    /* 0x124 */ u16 _124[40];
    /* 0x174 */ u16 _174[40];
    /* 0x1C4 */ u8 _unk1C4[0x190];
    /* 0x354 */ f32 _354[10];
    /* 0x37C */ f32 _37c[10];
    /* 0x3A4 */ f32 _3a4[10];
    /* 0x3CC */ f32 _3cc[10];
    /* 0x3F4 */ Unk8015F6E0 *_3f4;
    /* 0x3F8 */ u8 _unk3F8[0x1];
    /* 0x3F9 */ u8 _3f9;
    /* 0x3FA */ u8 _unk3FA[0x2];
    // The tasks that fn_80253F6C registers.
    /* 0x3FC */ s32 _3fc[6];
    /* 0x414 */ s32 _414;
    /* 0x418 */ u32 _418;
    /* 0x41C */ s32 _41c;
    /* 0x420 */ u32 _420[4];
    /* 0x430 */ u16 _430[4][16];
    /* 0x4B0 */ u16 _4b0[6][2];
    /* 0x4C8 */ u16 _4c8[16];
    /* 0x4E8 */ u16 _4e8[16];
    /* 0x508 */ u16 _508[16];
    /* 0x528 */ u16 _528;
    /* 0x52A */ u8 _52a;
    /* 0x530 */ f64 _530;
    /* 0x538 */ BoxPokemon *_538[6];
    /* 0x550 */ BoxPokemon *_550[6];
    /* 0x568 */ Unk8006E554_568 _568[2];
    /* 0x580 */ u8 _580[0x80];
    /* 0x600 */ u16 _600;
    /* 0x604 */ u32 _604;
};

/* 0x8063D4D0 */ extern Unk8006E554 *lbl_8063D4D0;

void fn_8006E554();
void fn_8006E728();
void fn_8006EE10();
void fn_8006EFC8();
BOOL fn_8006F088();
BOOL fn_8006F0EC();
void fn_8006F134();
void fn_8006F13C();
void fn_8006F168(const u16 *text, f32 arg1, f32 arg2);
void fn_8006F308();
void fn_8006F34C(u16 kind, f32 arg1, f32 arg2, BOOL arg3, BOOL arg4, BOOL arg5);
void fn_8006F648(f32 x, f32 y, GSvec rotation, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, GSvec scale);
void fn_8006F6DC();
void fn_8006F714(s16 handle);
void fn_8006F810(s16 handle, Unk8025402C *element);
void fn_80071020(s16 handle, Unk802540F8 *element);
void fn_80071CB4(s16 handle);
void fn_80071D38(s16 handle, Unk8025402C *element);
void fn_80071EA4(s16 handle, Unk802540F8 *element);
void fn_80072034(s16 handle);
void fn_800720E8(s16 handle, Unk8025402C *element);
void fn_80072370(s16 handle, Unk802540F8 *element);
u32 fn_8007247C(u8 gender);
u32 fn_800724AC(u8 gender);
void fn_800724DC(BoxPokemon *boxMon, Unk80058FD4 *quad, u32 color);
void fn_800725C4(BoxPokemon *boxMon, Unk80058FD4 *quad, u32 color);
void fn_800726AC(u32 arg0, u32 arg1);
BOOL fn_800728C4();
void fn_800728DC(u32 arg0);
BOOL fn_80072908();
void fn_80072920();
BOOL fn_80072944();
void fn_8007295C(u32 arg0);
BOOL fn_80072CD8();
void fn_80072CF0(u32 arg0);
u8 fn_80073618();
BOOL fn_8007367C();
u8 fn_800736C4();
void fn_8007374C(u32 arg0);
void fn_800738F4();
void fn_80073DFC(s32 index, s32 arg1, const u16 *name);
void fn_80073EA0(u32 index);
void fn_80073EB8(f32 deltaTime);
void fn_800740BC(f32 deltaTime);
void fn_800741F8(f32 deltaTime);
void fn_80074334(f32 deltaTime);
void fn_800745D8();
void fn_800745DC(f32 deltaTime);
void fn_800753F4();
void fn_800753F8(f32 deltaTime);
void fn_80077A5C();
void fn_80077AF0();
void fn_8007801C(s16 handle, Unk8025402C *element);
void fn_80078274(s16 handle, Unk802540F8 *element);
void fn_80078FF8(s16 handle, Unk8025402C *element);
void fn_80079188(s16 handle, Unk802540F8 *element);
void fn_80079FDC(s16 handle, Unk8025402C *element);
void fn_8007A0CC(s16 handle, Unk802540F8 *element);
void fn_8007A16C(s16 handle, Unk8025402C *element);
void fn_8007A27C(s16 handle, Unk802540F8 *element);
void fn_8007A400(s16 handle, Unk8025402C *element);
void fn_8007A530(s16 handle, Unk802540F8 *element);
void fn_8007A8AC(s16 handle, Unk8025402C *element);
void fn_8007AA34(s16 handle, Unk802540F8 *element);
void fn_8007AB28(s16 handle, Unk8025402C *element);
void fn_8007AC24(s16 handle, Unk802540F8 *element);
void fn_8007ACF0(s16 handle, Unk8025402C *element);
void fn_8007AE24(s16 handle, Unk802540F8 *element);
void fn_8007B050(s16 handle, Unk8025402C *element);
void fn_8007B35C(s16 handle, Unk802540F8 *element);
void fn_8007B4D8(s16 handle, Unk8025402C *element);
void fn_8007B5F8(s16 handle, Unk802540F8 *element);
void fn_8007B6C4(s16 handle, Unk8025402C *element);
void fn_8007B7E4(s16 handle, Unk802540F8 *element);
void fn_8007B868(s16 handle, Unk8025402C *element);
void fn_8007B988(s16 handle, Unk802540F8 *element);
void fn_8007B9F4(s16 handle, Unk8025402C *element);
void fn_8007B9F8(s16 handle, Unk802540F8 *element);
void fn_8007BA80(s16 handle, Unk8025402C *element);
void fn_8007BA84(s16 handle, Unk802540F8 *element);
void fn_8007BB0C(s16 handle, Unk8025402C *element);
void fn_8007BD3C(s16 handle, Unk802540F8 *element);
void fn_8007C00C(s16 handle, Unk802540F8 *element);
void fn_8007C094(s16 handle, Unk8025402C *element);
void fn_8007C1B4(s16 handle, Unk802540F8 *element);
void fn_8007C22C(s16 handle, Unk8025402C *element);
void fn_8007C290(s16 handle, Unk802540F8 *element);
void fn_8007C294(s16 handle, Unk8025402C *element);
void fn_8007C33C(s16 handle, Unk802540F8 *element);
void fn_8007C3DC(BOOL arg0);
void fn_8007C3E0(BOOL arg0);
u32 fn_8007C6D0();
u8 fn_8007C6D4();
void fn_8007C734(u32 arg0, u32 arg1, u32 arg2, BOOL arg3);
void fn_8007C80C(Unk80058EA0 *arg0);
u8 fn_8007C810(int team);
BOOL fn_8007CD68();
u8 fn_8007CE48(u32 arg0);
