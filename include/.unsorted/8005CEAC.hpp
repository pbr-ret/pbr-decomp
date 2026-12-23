#pragma once

#include ".unsorted/8011C974.hpp"
#include "ds/pokemon.hpp"

#include <revolution/types.h>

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

void fn_8005D78C(u8 arg0, u32 arg1, u16 arg2, u16 arg3);
void fn_8005D7B4(u8 arg0, u16 *text);
u32 fn_8005EC20(u32 arg0);
void fn_8006A780(s32 arg0, BOOL arg1);
