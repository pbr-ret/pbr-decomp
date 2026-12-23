#pragma once

#include ".unsorted/800559D4.hpp"

#include <revolution/types.h>

// Opponents that fn_8008AFB4 draws. Each array is the winners of the previous one, and 0 is the player.
// size: 0x10
struct Unk8011C974_0148 {
    /* 0x0 */ u8 _0[8];
    /* 0x8 */ u8 _8[4];
    /* 0xC */ u8 _c[2];
    /* 0xE */ u8 _unkE[0x2];
};

// size: 0xE
struct Unk8011C974_0158 {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ u8 _4[4];
    /* 0x8 */ u8 _8[4];
    /* 0xC */ u16 _c;
};

// Storage of a Pokemon that is copied byte by byte: the BoxPokemon, then the rest.
// size: 0xDC
struct Unk8011C974_575C_004 {
    /* 0x00 */ Unk80058EA0_1FC_00 _00;
    /* 0x88 */ u8 _88[0x54];

    Pokemon *mon() {
        return (Pokemon *)this;
    }
};

// The Pokemon of a team.
// size: 0x52C
struct Unk8011C974_575C {
    /* 0x000 */ u32 _000;
    /* 0x004 */ Unk8011C974_575C_004 _004[MAX_PARTY_SIZE];
};

// The object returned by fn_8011C974.
// size: >= 0xDACC
struct Unk8011C974 {
    /* 0x0000 */ u32 _0000_31_28 : 4;
    /* 0x0000 */ u32 _0000_27 : 1;
    /* 0x0000 */ u32 _0000_26_25 : 2;
    /* 0x0000 */ u32 _0000_24 : 1;
    /* 0x0000 */ u32 _0000_23_0 : 24;
    /* 0x0004 */ u32 _0004_31_28 : 4;
    /* 0x0004 */ u32 _0004_27_24 : 4;
    /* 0x0004 */ u32 _0004_23 : 1;
    /* 0x0004 */ u32 _0004_22 : 1;
    /* 0x0004 */ u32 _0004_21 : 1;
    /* 0x0004 */ u32 _0004_20 : 1;
    /* 0x0004 */ u32 _0004_19_0 : 20;
    /* 0x0008 */ s32 _0008;
    /* 0x000C */ s32 _000c;
    /* 0x0010 */ u32 _0010;
    /* 0x0014 */ u8 _0014;
    /* 0x0015 */ u8 unk0015;
    /* 0x0016 */ u16 _0016;
    /* 0x0018 */ u8 _0018;
    /* 0x0019 */ u8 _0019;
    /* 0x001A */ u8 _001a;
    /* 0x001B */ u8 _001b;
    /* 0x001C */ u8 _001c[0x64];
    /* 0x0080 */ u8 _0080[0xA];
    /* 0x008A */ u16 _008a;
    /* 0x008C */ u16 _008c;
    /* 0x008E */ u16 _008e;
    /* 0x0090 */ u16 _0090;
    /* 0x0092 */ u16 _0092;
    /* 0x0094 */ u16 _0094;
    /* 0x0096 */ u16 _0096_b15 : 1;
    /* 0x0096 */ u16 _0096_b14 : 1;
    /* 0x0096 */ u16 _unk0096_b0 : 14;
    /* 0x0098 */ u8 unk0098[0x2];
    /* 0x009A */ u16 _009a;
    /* 0x009C */ u8 unk009c[0x7C];
    /* 0x0118 */ u16 _0118[2];
    /* 0x011C */ u8 _011c[4];
    /* 0x0120 */ u8 _0120[4];
    /* 0x0124 */ u8 _0124;
    /* 0x0125 */ u8 _0125;
    /* 0x0126 */ u8 _0126;
    /* 0x0127 */ u8 _0127[0x10]; // trainers already met
    /* 0x0137 */ u8 _0137;
    /* 0x0138 */ u8 _unk0138[0xC];
    /* 0x0144 */ u8 _0144;
    /* 0x0145 */ u8 _0145;
    /* 0x0146 */ u8 _unk146[0x2];
    /* 0x0148 */ Unk8011C974_0148 _0148;
    /* 0x0158 */ Unk8011C974_0158 _0158[16];
    /* 0x0238 */ u8 _unk238[0x214];
    /* 0x044C */ Unk80058EA0 _044c[2][2];
    /* 0x1FFC */ Unk80058EA0 _1ffc[2][2];
    /* 0x3BAC */ Unk80058EA0 _3bac[2][2];
    /* 0x575C */ Unk8011C974_575C _575c[2][2];
    /* 0x6C0C */ Unk80058EA0 _6c0c[16];
};

Unk8011C974 *fn_8011C974();
void fn_8011C99C(int arg0, Unk80058EA0 *arg1);
void fn_8011DDA8(u16 arg0);
void fn_8011E0AC(int level);
void fn_8011E158(int level);
