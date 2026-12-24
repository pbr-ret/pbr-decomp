#pragma once

#include ".unsorted/800559D4.hpp"
#include ".unsorted/8011C974.hpp"
#include ".unsorted/8038F424.hpp"
#include "ds/convert_save.hpp"
#include "ds/pokemon.hpp"

#include <revolution/types.h>

struct Unk80058EA0;

// Object returned by fn_8015F690.
// size: 0x50
struct Unk8015F690 {
    /* 0x00 */ u8 _unk00[0x40];
    /* 0x40 */ u8 _40;
    /* 0x41 */ u8 _41;
    /* 0x42 */ u8 _unk42[0x1];
    /* 0x43 */ u8 _43; // 0 in mono, 1 in stereo and surround
    /* 0x44 */ u8 _44;
    /* 0x45 */ u8 _45; // announcer's voice
    /* 0x46 */ u8 _unk46[0x2];
    /* 0x48 */ s32 _48;
    /* 0x4C */ s32 _4c;
};

// size: 0x8
struct Unk8015F6E0_582EC {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1_7 : 1;
    /* 0x1 */ u8 _1_6 : 1;
    /* 0x1 */ u8 _1_5_0 : 6;
    /* 0x2 */ u8 _2_7_1 : 7;
    /* 0x2 */ u8 _2_0 : 1;
    /* 0x3 */ u8 _3[5];
};

// One of the four objects of the save data, which are 0x6FF00 bytes apart. fn_80161208 resets it.
// The two bytes at 0x6612A are padding: the copy operator, which 8011E1FC holds, skips them.
// size: 0x68530
struct Unk8015F6E0 {
    /* 0x00000 */ u32 _0_31 : 1; // set when the save exists
    /* 0x00000 */ u32 _unk0_30_0 : 31;
    /* 0x00004 */ u8 _4; // language of the game
    /* 0x00005 */ u8 _5;
    /* 0x00006 */ u8 _6;
    /* 0x00007 */ u8 _7;
    /* 0x00008 */ f64 _8;
    // Profile of the player: fn_80166D6C takes its name, and fn_8017B378 compares its month and day with the current
    // date.
    /* 0x00010 */ Unk80058EA0_548 _00010;
    /* 0x000C8 */ u32 _000c8;
    /* 0x000CC */ Unk8011C974_575C_004 _000cc[MAX_PARTY_SIZE]; // the party
    /* 0x005F4 */ u32 _005f4;
    /* 0x005F8 */ Unk80058EA0_1FC_00 _005f8[540]; // the storage
    // Bit fields that the rows of lbl_8063CE34._44 describe. The length is the largest possible one.
    /* 0x124D8 */ u32 _124d8[0x400];
    /* 0x134D8 */ Unk80058EA0 _134d8[159]; // fn_800E4234 sets up the first 0x2B
    /* 0x5816C */ u8 _5816c[6][0x20];      // 6 rows of 0x100 bits
    /* 0x5822C */ u8 _5822c[6][0x20];      // 6 rows of 0x100 bits
    /* 0x582EC */ Unk8015F6E0_582EC _582ec;
    /* 0x582F4 */ u16 _582f4[MAX_PC_BOXES][PC_BOX_NAME_LEN]; // the names of the boxes
    /* 0x585C4 */ u16 _585c4[0x14];
    /* 0x585EC */ Unk8011C974 _585ec;
    /* 0x660B8 */ Unk803978A8 _660b8[3]; // rules, first those of the rows lbl_8063D5AC of lbl_8063CE34._5c
    /* 0x660E2 */ u16 _660e2[3][12];     // names of the rules in _660b8
    /* 0x6612C */ u32 _6612c;
    /* 0x66130 */ u8 _66130[0x2000]; // holds an Unk802674CC, that fn_80164E3C and fn_80164EA8 copy
    /* 0x68130 */ u8 _68130[0x3C0];
    /* 0x684F0 */ u8 _684f0[0x40];
};

// size: 0x100
struct Unk8015F670_000 {
    /* 0x00 */ u16 _00[4];  // key of fn_8015F7DC
    /* 0x08 */ u32 _08[16]; // how many of the first 0x100 bytes have each bit of a half-word set
    /* 0x48 */ u32 _48;
    /* 0x4C */ u32 _4c; // number of times the data was saved; the file holds the last two
    /* 0x50 */ u8 _50;  // index of the object that fn_8015F6E0 returns
    /* 0x51 */ u8 _unk51[0x3];
    /* 0x54 */ u32 _54;
    /* 0x58 */ u32 _58;
    /* 0x5C */ u32 _5c;
    /* 0x60 */ u32 _60;
    /* 0x64 */ u8 _unk64[0x9C];
};

// size: 0x80
union Unk8015F670_100 {
    /* 0x00 */ Unk8015F690 _00;
    /* 0x00 */ u8 _unk00[0x80];
};

// size: 0x200
struct Unk8015F670_180 {
    /* 0x000 */ u32 _000[0x40];
    /* 0x100 */ u32 _unk100[0x40];
};

// size: 0x6FF00
union Unk8015F670_380 {
    /* 0x00000 */ Unk8015F6E0 _00000;
    /* 0x00000 */ u8 _unk00000[0x6FF00];
};

// size: 0x80
struct Unk8015F670_1BFF80 {
    /* 0x00 */ u32 _00[16]; // how many half-words of the data have each bit set
    /* 0x40 */ u8 _unk40[0x40];
};

// The save data. The file holds two of them, one after the other.
// size: 0x1C0000
struct Unk8015F670 {
    /* 0x000000 */ Unk8015F670_000 _000000;
    /* 0x000100 */ Unk8015F670_100 _000100;
    /* 0x000180 */ Unk8015F670_180 _000180;
    /* 0x000380 */ Unk8015F670_380 _000380[4];
    /* 0x1BFF80 */ Unk8015F670_1BFF80 _1bff80;
};

// The data stored in the memory of a Wii Remote, which holds two copies of it.
// size: 0x780
struct Unk8015F924 {
    /* 0x000 */ u16 _000[4];  // key of fn_8015F924
    /* 0x008 */ u32 _008[16]; // how many half-words of the data have each bit set
    /* 0x048 */ u32 _048;
    /* 0x04C */ u32 _04c;
    /* 0x050 */ Unk80058EA0 _050;
    /* 0x73C */ u8 _unk73C[0x44];
};

void fn_8015D3D0();
BOOL fn_8015D4EC();
void fn_8015D500(BOOL arg0);
// TODO Name: the title calls it at each frame until it returns TRUE.
BOOL fn_8015D580();
BOOL fn_8015E610();
// TODO Name: once fn_8015D580 returns TRUE, the title goes to its state 30 if this is TRUE, and to 35 otherwise.
BOOL fn_8015E62C();
void fn_8015E634(int arg0, BOOL arg1);
BOOL fn_8015E784();
u32 fn_8015F660();
Unk8015F670 *fn_8015F670();
Unk8015F670_1BFF80 *fn_8015F67C();
Unk8015F690 *fn_8015F690();
void *fn_8015F6A0();
Unk8015F6E0 *fn_8015F6B0(u8 index);
Unk8015F6E0 *fn_8015F6E0();
void *fn_8015F704();
void fn_8015F72C(u8 index);
u32 fn_8015F748();
void fn_8015F758(f64 arg0);
f64 fn_8015F7A0();
void fn_8015F7DC(Unk8015F670 *data);
void fn_8015F924(Unk8015F924 *data);
BOOL fn_8015FA60(Unk8015F670 *data);
BOOL fn_8015FB48(Unk8015F924 *data);
BOOL fn_8015FC3C(Unk8015F670_000 *data);
void fn_8015FD30();
void fn_8015FDCC(Unk8015F670_000 *data);
BOOL fn_8015FF84(Unk8015F670_000 *data);
void fn_8016017C(Unk8015F670 *data);
BOOL fn_80160350(Unk8015F670 *data);
void fn_8016056C(Unk8015F924 *data);
BOOL fn_80160724(Unk8015F924 *data);
void fn_80161164();
void fn_801611CC();
void fn_80161208(u8 index);
void fn_80161294();
void fn_801612DC();
void fn_80161308();
void fn_801613BC(Unk80058EA0 *team, s32 arg1, BOOL arg2);
s8 fn_80161504();
void fn_8016205C(Unk8015F6E0 *arg0);
void fn_80162210(Unk80058EA0 *team);
void fn_80162498();
void fn_80162724();
