#pragma once

#include ".unsorted/80032FE8.hpp"
#include "decomp.h"
#include "ds/pokemon.hpp"

class GSscene;
class GScamera;
struct GSsceneData;
struct Unk8025402C;
struct Unk802540F8;

// size: 0x4
struct Unk8063D4A0Bits {
    u32 b31 : 1;
    u32 b30 : 1;
    u32 b29 : 1;
    u32 b28 : 1;
    u32 b27 : 1;
    u32 b26 : 1;
    u32 b25_24 : 2;
    u32 b23 : 1;
    u32 b22 : 1;
    u32 b21 : 1;
    u32 b20 : 1;
    u32 b19 : 1;
    u32 b18_15 : 4;
    u32 b14_12 : 3;
    u32 b11 : 1;
    u32 b10 : 1;
    u32 b9 : 1;
    u32 b8 : 1;
    u32 b7 : 1;
    u32 b6 : 1;
    u32 b5 : 1;
    u32 b4 : 1;
    u32 b3 : 1;
    u32 b2 : 1;
    u32 b1 : 1;
    u32 b0 : 1;
};

// size: 0x10B0
struct Unk8063D4A0 {
    /* 0x0000 */ u64 _0000;
    /* 0x0008 */ Unk8063D4A0Bits _0008;
    /* 0x000C */ Unk8063D4A0Bits _000c;
    /* 0x0010 */ u32 _0010;
    /* 0x0014 */ u32 *_0014;
    /* 0x0018 */ u32 _0018;
    /* 0x001C */ GSsceneData *_001c;
    /* 0x0020 */ void *_0020;
    /* 0x0024 */ GSsceneData *_0024;
    /* 0x0028 */ GSscene *_0028;
    /* 0x002C */ GSscene *_002c;
    /* 0x0030 */ GSscene *_0030;
    /* 0x0034 */ s16 _0034;
    /* 0x0036 */ u16 _0036;
    /* 0x0038 */ GScamera *_0038;
    /* 0x003C */ u16 _003c[64][32];
    /* 0x103C */ u16 _103c;
    /* 0x1040 */ void *_1040;
    /* 0x1044 */ s16 _1044;
    /* 0x1048 */ void *_1048;
    /* 0x104C */ s16 _104c;
    /* 0x1050 */ void *_1050;
    /* 0x1054 */ s16 _1054;
    /* 0x1058 */ u32 _1058;
    /* 0x105C */ f32 _105c[8];
    /* 0x107C */ u32 _107c;
    /* 0x1080 */ u8 _1080;
    /* 0x1081 */ u8 _1081;
    /* 0x1084 */ u32 _1084;
    /* 0x1088 */ f32 _1088;
    /* 0x108C */ f32 _108c;
    /* 0x1090 */ f32 _1090;
    /* 0x1094 */ f32 _1094;
    /* 0x1098 */ f32 _1098;
    /* 0x109C */ f32 _109c;
    /* 0x10A0 */ u64 _10a0;
    /* 0x10A8 */ u8 _10a8;
};

/* 0x8063D4A0 */ extern Unk8063D4A0 *lbl_8063D4A0;
/* 0x8063EB6E */ extern u8 lbl_8063EB6E; // whether the copy of the last menu files may start

// size: 0x2C
struct Unk800570E8 {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ u16 _4;
    /* 0x6 */ u16 _6;
    /* 0x8 */ u32 _8;
    /* 0xC */ u16 _c[0x10];
};

// size: 0xC
struct Unk80058EA0_020 {
    /* 0x0 */ s16 _0;
    /* 0x2 */ u8 _2[10];
};

// First part of Unk80058EA0.
// size: 0x1FC
struct Unk80058EA0_000 {
    /* 0x000 */ u32 _000;
    /* 0x004 */ u16 _004[12];
    /* 0x01C */ u16 _01c;
    /* 0x01E */ u8 _01e;
    /* 0x01F */ u8 _unk1F;
    /* 0x020 */ Unk80058EA0_020 _020;
    /* 0x02C */ u16 _02c[26];
    /* 0x060 */ u16 _060[28];
    /* 0x098 */ u16 _098[26];
    /* 0x0CC */ u16 _0cc[26];
    /* 0x100 */ u16 _100[52];
    /* 0x168 */ u16 _168[52];
    /* 0x1D0 */ u16 _1d0[14];
    /* 0x1EC */ u16 _1ec;
    /* 0x1EE */ u8 _1ee;
    /* 0x1EF */ u8 _1ef;
    /* 0x1F0 */ u16 _1f0[6];
};

// Storage of a BoxPokemon that is copied byte by byte.
// size: 0x88
struct Unk80058EA0_1FC_00 {
    /* 0x00 */ u8 _00[0x88];

    BoxPokemon *boxMon() {
        return (BoxPokemon *)this;
    }
};

// An element of Unk80058EA0::_1fc.
// size: 0x8C
struct Unk80058EA0_1FC {
    /* 0x00 */ Unk80058EA0_1FC_00 _00;
    /* 0x88 */ s8 _88; // where the Pokemon was found: 0 the party, 1 to 18 a box, -1 nowhere
    /* 0x89 */ s8 _89; // its place in the party or in the box
    /* 0x8A */ u8 _8a_7 : 1;
    /* 0x8A */ u8 _8a_6 : 1;
    /* 0x8A */ u8 _8a_5 : 1;
    /* 0x8A */ u8 _8a_4 : 1;
    /* 0x8A */ u8 _8a_3_0 : 4;
    /* 0x8B */ u8 _8b;

    BoxPokemon *boxMon() {
        return (BoxPokemon *)&_00;
    }
};

// size: 0xB8
struct Unk80058EA0_548 {
    /* 0x00 */ u16 _00[16];
    /* 0x20 */ u16 _20[8];
    /* 0x30 */ u16 _30;
    /* 0x32 */ u16 _32;
    /* 0x34 */ u16 _34[54];
    /* 0xA0 */ u32 _a0;
    /* 0xA4 */ u8 _a4; // one bit for each row of lbl_8063CE34._28
    /* 0xA5 */ u8 _a5;
    /* 0xA6 */ u8 _a6;
    /* 0xA7 */ u8 _a7;
    /* 0xA8 */ u8 _a8;
    /* 0xA9 */ u8 _a9[8];
    /* 0xB1 */ u8 _b1;
    /* 0xB2 */ u8 _b2;
    /* 0xB3 */ u8 _b3;
    /* 0xB4 */ u8 _b4;
    /* 0xB5 */ u8 _b5;
    /* 0xB6 */ u8 _b6;
    /* 0xB7 */ u8 _b7;
};

// size: 0x6EC
struct Unk80058EA0 {
    /* 0x000 */ Unk80058EA0_000 _000;
    /* 0x1FC */ Unk80058EA0_1FC _1fc[MAX_PARTY_SIZE];
    /* 0x544 */ u8 _544_7_1 : 7;
    /* 0x544 */ u8 _544_0 : 1;
    /* 0x545 */ u8 _545_7_6 : 2;
    /* 0x545 */ u8 _545_5 : 1;
    /* 0x545 */ u8 _545_4 : 1;
    /* 0x545 */ u8 _545_3 : 1;
    /* 0x545 */ u8 _545_2_0 : 3;
    /* 0x548 */ Unk80058EA0_548 _548;
    /* 0x600 */ u32 _600;
    /* 0x604 */ u16 _604[96];
    /* 0x6C4 */ u32 _6c4[3];
    /* 0x6D0 */ u8 _6d0[8];
    /* 0x6D8 */ u8 _6d8;
    /* 0x6D9 */ u8 _6d9;
    /* 0x6DC */ u32 _6dc;
    /* 0x6E0 */ u32 _6e0;
    /* 0x6E4 */ u8 _6e4;
    /* 0x6E5 */ u8 _6e5;
    /* 0x6E6 */ u8 _6e6;
    /* 0x6E7 */ u8 _6e7;
    /* 0x6E8 */ u8 _6e8;
    /* 0x6E9 */ u8 _6e9;
    /* 0x6EA */ u8 _6ea;
    /* 0x6EB */ u8 _6eb;
};

// The x of the four corners of a quad, then their y.
// size: 0x20
struct Unk80058FD4 {
    /* 0x00 */ f32 _00[4];
    /* 0x10 */ f32 _10[4];
};

void fn_800559D4();
void fn_80055D94();
void *fn_80055D98(u32 fsysId, u32 fileId);
void *fn_80055E1C(u32 size);
void fn_80055E30(void *block);
f32 fn_80055E3C();
void fn_80055EB4(BOOL arg0);
void fn_80055EC8();
void *fn_80055EDC(void *);
void *fn_8005606C(void *);
void *fn_80056120(void *);
void fn_800561B0();
void fn_800561E8();
void fn_80056230();
void fn_80056274();
void fn_800562BC();
void fn_800562D0();
void fn_800562E4();
u32 fn_800562F8();
void fn_80056330();
void fn_80056344();
void fn_80056358(BOOL arg0, BOOL arg1, BOOL arg2, u32 arg3, BOOL arg4);
void fn_800563CC(BOOL arg0);
void fn_800563E0(u8 arg0);
void fn_800563EC(s32 soundId, BOOL arg1);
void fn_80056458(BOOL arg0);
void fn_800564AC(u32 message);
void fn_800564B8(u8 arg0, u32 message);
void fn_800564CC(s16, Unk802540F8 *);
void fn_8005650C();
void fn_80056528();
void fn_8005654C(s16);
void fn_800565BC(s16 handle, Unk8025402C *element);
void fn_80056630(s16 handle, Unk802540F8 *element);
void fn_800568C0(s16 handle);
void fn_8005694C(s16 handle, Unk8025402C *element);
void fn_80056978(s16, Unk802540F8 *);
u16 *fn_8005697C(BoxPokemon *boxMon);
u16 *fn_800569EC(Pokemon *mon);
u8 fn_80056A5C(BoxPokemon *boxMon);
u8 fn_80056B18(Pokemon *mon);
int fn_80056BD4(BoxPokemon *boxMon);
int fn_80056C4C(Pokemon *mon);
const u16 *fn_80056CC4(BoxPokemon *boxMon);
const u16 *fn_80056D78(Pokemon *mon);
BOOL fn_80056E2C(BoxPokemon *boxMon);
BOOL fn_80056E84(Pokemon *mon);
BOOL fn_80056EDC(BoxPokemon *boxMon);
u8 fn_80056F34(Pokemon *mon, int arg1);
u8 fn_80056F68(BoxPokemon *boxMon, int arg1);
void fn_800570E8(BoxPokemon *boxMon, const Unk800570E8 *arg1);
void fn_80057208(Pokemon *mon);
void fn_8005732C(BoxPokemon *boxMon);
void fn_80057450(BoxPokemon *boxMon);
void fn_800574DC(s16 handle, Unk8025402C *element, BoxPokemon *boxMon);
void fn_80057558();
u32 fn_8005755C();
u32 fn_8005756C();
void *fn_8005757C(void *);
void fn_80057688();
u32 fn_8005769C();
void fn_800576AC();
void fn_800576B0();
void fn_800578BC();
void fn_800579FC(int mode);
void fn_80057FB4(int mode);
void fn_80058178();
void fn_800583A4();
void fn_800583B8();
void fn_800583CC();
void fn_800583E0();
void fn_800583F4();
void fn_80058408();
void fn_8005841C();
u32 fn_80058480();
u32 fn_80058490();
u32 fn_800584A0();
u32 fn_800584B0();
void fn_800584C0();
void fn_800584D4();
void fn_800584E8();
void fn_80058580();
BOOL fn_80058610();
BOOL fn_80058660();
int fn_800586B0();
int fn_80058714();
void fn_80058778(BOOL arg0);
u8 fn_80058B10(bool arg0);
u8 fn_80058BA4();
u16 fn_80058BCC(u32 month);
u16 fn_80058BFC(s32 x, s32 y, u32 color);
void fn_80058CBC(Unk80058EA0 *arg0);
void fn_80058E34(Unk80058EA0 *arg0);
void fn_80058EA0(Unk80058EA0 *arg0);
void fn_80058FD4(u8 alpha, BOOL arg1);
void fn_80059208();
u32 fn_8005923C();
bool fn_8005924C();
void fn_8005925C(BOOL arg0);
void *fn_80059288(void *);
void fn_80059414();
f32 fn_800597C4();
bool fn_8005983C(int arg0);
void fn_80059884(int arg0);
