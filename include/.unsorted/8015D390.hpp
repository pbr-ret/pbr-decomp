#pragma once

#include ".unsorted/8011C974.hpp"
#include ".unsorted/8038F424.hpp"
#include "ds/pokemon.hpp"

#include <revolution/types.h>

// Object returned by fn_8015F690.
// size: 0x50
struct Unk8015F690 {
    /* 0x00 */ u8 _unk00[0x40];
    /* 0x40 */ u8 _40;
    /* 0x41 */ u8 _41;
    /* 0x42 */ u8 _unk42[0x1];
    /* 0x43 */ u8 _43;
    /* 0x44 */ u8 _44;
    /* 0x45 */ u8 _45; // announcer's voice
    /* 0x46 */ u8 _unk46[0x2];
    /* 0x48 */ s32 _48;
    /* 0x4C */ s32 _4c;
};

// One of the four objects behind the first 0x380 bytes of the buffer that lbl_80488300 points to.
// size: 0x6FF00
struct Unk8015F6E0 {
    /* 0x00000 */ u8 _unk0[0x10];
    /* 0x00010 */ u16 _00010[0x10]; // name that fn_80166D6C takes
    // The digits of a month and of a day, that fn_8017B378 compares with the current date.
    /* 0x00030 */ u16 _00030[4];
    /* 0x00038 */ u16 _00038[4];
    /* 0x00040 */ u8 _unk40[0x5B8];
    /* 0x005F8 */ BoxPokemon _005f8[540]; // the storage
    // Bit fields that the rows of lbl_8063CE34._44 describe. The length is the largest possible one: the entries of
    // 0x6EC bytes that fn_800E4234 fills start at 0x134D8.
    /* 0x124D8 */ u32 _124d8[0x400];
    /* 0x134D8 */ u8 _unk134D8[0x45114];
    /* 0x585EC */ Unk8011C974 _585ec;
    /* 0x660B8 */ Unk803978A8 _660b8[3];
    /* 0x660E2 */ u8 _660e2[0x48];
    /* 0x6612A */ u8 _unk6612A[0x9DD6];
};

// TODO Name: the title calls it at each frame until it returns TRUE.
BOOL fn_8015D580();
int fn_8015E610();
// TODO Name: once fn_8015D580 returns TRUE, the title goes to its state 30 if this is TRUE, and to 35 otherwise.
BOOL fn_8015E62C();
void fn_8015E634(int arg0, int arg1);
int fn_8015E784();
// TODO Name: returns the message that the title shows in its states 30 and 35, or 0xFFFFFFFF for none.
u32 fn_8015F660();
Unk8015F690 *fn_8015F690();
Unk8015F6E0 *fn_8015F6B0(u8 arg0);
Unk8015F6E0 *fn_8015F6E0();
void fn_8015F758(f64 arg0);
f64 fn_8015F7A0();
void fn_80161164();
