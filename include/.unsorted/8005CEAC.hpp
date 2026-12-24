#pragma once

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/80253FEC.hpp"
#include "ds/pokemon.hpp"
#include "gs/render/GStexture.hpp"

#include <revolution/types.h>

// The part of Unk80062A7C after the BoxPokemon.
// size: 0x54
struct Unk80062A7C_88 {
    /* 0x00 */ u8 _00[0x54];
};

// A Pokemon as BattleSystem_GetPartyPokemon returns it, larger than the Pokemon of ds/pokemon.hpp.
// TODO Unk8011C974_575C_004 has the same layout, but the compiler puts its generated operator= after fn_80062494, and
// the game has it after fn_8006296C.
// size: 0xDC
struct Unk80062A7C {
    /* 0x00 */ Unk80058EA0_1FC_00 _00;
    /* 0x88 */ Unk80062A7C_88 _88;

    Unk80062A7C &operator=(const Unk80062A7C &source);
};

// size: 0xBC
struct Unk80478408 {
    /* 0x000 */ u8 _unk000[0x4];
    /* 0x004 */ Pokemon *_004[4][6];
    /* 0x064 */ u16 _064[32];
    /* 0x0A4 */ u16 _0A4;
    /* 0x0A6 */ u8 _0A6[2];
    /* 0x0A8 */ u16 _0A8[2];
    /* 0x0AC */ u16 _0AC[2];
    /* 0x0B0 */ u8 _0B0[2];
    /* 0x0B2 */ u16 _0B2_0 : 1;
    /* 0x0B2 */ u16 _0B2_1 : 1;
    /* 0x0B2 */ u16 _0B2_2 : 1;
    /* 0x0B2 */ u16 _0B2_3 : 4;
    /* 0x0B2 */ u16 _0B2_7 : 9;
    /* 0x0B4 */ Unk8011C974 *_0B4;
    /* 0x0B8 */ u16 *_0B8;
};

/* 0x80478408 */ extern Unk80478408 lbl_80478408;

void fn_8005CEEC();
void fn_8005CF4C();
void fn_8005D640();
void fn_8005D78C(u8 arg0, u32 arg1, u16 arg2, u16 arg3);
void fn_8005D7B4(u8 arg0, u16 *text);
void fn_8005D7D0(u8 arg0, u32 arg1, u16 arg2, u8 arg3);
u32 fn_8005EC20(u32 arg0);
u8 fn_8005F198();
void fn_8005F310(f32 deltaTime);
void fn_8005F9BC(f32 deltaTime);
void fn_800600B4(f32 deltaTime);
void fn_80060B30(f32 deltaTime);
void fn_80060E04();
void fn_80060E34(u16 arg0);
void fn_80060E84(f32 deltaTime);
u32 fn_80061B9C(u32 mask);
u32 fn_80061D7C(BOOL arg0, BOOL arg1, BOOL arg2, BOOL arg3);
void fn_80062494(BOOL arg0);
void fn_8006296C(u8 index, u8 slot, int battler);
void fn_80062AC8(u8 index, u8 slot, int side);
Pokemon *fn_80062D74(Pokemon *mon, u32 *index, s32 arg2);
void fn_80062F08(f32 deltaTime);
void fn_80062FF8();
void fn_80062FFC(f32 deltaTime);
void fn_8006314C();
void fn_8006318C(s16 handle);
void fn_800631B0(s16 handle, Unk8025402C *element);
void fn_80063510(s16 handle, Unk802540F8 *element);
void fn_80063514(s16 handle);
void fn_800635A8(s16 handle, Unk8025402C *element);
void fn_80063B20(s16 handle, Unk802540F8 *element);
void fn_80064558(s16 handle);
void fn_8006455C(s16 handle, Unk8025402C *element);
void fn_80064900(s16 handle, Unk802540F8 *element);
void fn_800649CC(s16 handle);
void fn_80064A1C(s16 handle, Unk8025402C *element);
void fn_800654FC(s16 handle, Unk802540F8 *element);
void fn_80066B40(s16 handle);
void fn_80066B6C(s16 handle, Unk8025402C *element);
void fn_80066DBC(s16 handle, Unk802540F8 *element);
void fn_800675A0(s16 handle);
void fn_800675CC(s16 handle, Unk8025402C *element);
void fn_80067B50(s16 handle, Unk802540F8 *element);
void fn_80067FD8(s16 handle);
void fn_8006806C(s16 handle, Unk8025402C *element);
void fn_80068338(s16 handle, Unk802540F8 *element);
void fn_80068F34(s16 handle, Unk8025402C *element);
void fn_80068FEC(s16 handle, Unk802540F8 *element);
void fn_80069130(s16 handle);
void fn_80069230(s16 handle, Unk8025402C *element);
void fn_800692D8(s16 handle, Unk802540F8 *element);
void fn_80069510(s16 handle);
void fn_80069600(s16 handle, Unk8025402C *element);
void fn_80069668(s16 handle, Unk802540F8 *element);
void fn_8006966C(f32 deltaTime);
void fn_8006A74C();
u32 fn_8006A750(int arg0);
void fn_8006A780(s32 arg0, BOOL arg1);
GStexture *fn_8006A7B0(u32 arg0);
void fn_8006A824(int arg0);
