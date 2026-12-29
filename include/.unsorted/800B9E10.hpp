#pragma once

#include ".unsorted/800559D4.hpp"
#include ".unsorted/800E4234.hpp"

#include <revolution/kpad.h>
#include <revolution/types.h>

class GScamera;
class GSscene;
class GStexture;
struct Unk80036F88;
struct Unk80058EA0_020;
struct Unk8025402C;
struct Unk802540F8;

// An entry of Unk800B9E40.
// size: 0xC
struct Unk800B9E40_04 {
    /* 0x0 */ Unk800B9E40_04 *_0; // previous
    /* 0x4 */ Unk800B9E40_04 *_4; // next
    /* 0x8 */ u8 _8;              // 0xFF when unused
};

// The four numbers used last, the latest first.
// size: 0x34
struct Unk800B9E40 {
    /* 0x00 */ Unk800B9E40_04 *_00; // first entry
    /* 0x04 */ Unk800B9E40_04 _04[4];

    Unk800B9E40();
    void fn_800B9E40();
    u8 fn_800B9EA0(u8 arg0);
};

// The object of the scene 0x8FC.
// size: 0x370
struct Unk800B9E10 {
    /* 0x000 */ f64 _000; // time when the state of the screen began
    /* 0x008 */ u16 _008; // screen, index of the table of fn_800C2074
    /* 0x00A */ u16 _00a; // screen before that
    /* 0x00C */ u16 _00c; // state of the screen
    /* 0x010 */ u32 _010;
    /* 0x014 */ s16 _014[31];          // handles of the layouts
    /* 0x054 */ void *_054[32];        // files
    /* 0x0D4 */ Unk80036F88 *_0d4[18]; // trainer models, for each row of lbl_8063CE34._28 and each of three colors
    /* 0x11C */ GStexture *_11c[61];
    /* 0x210 */ u8 _unk210[0x7C];
    /* 0x28C */ u32 _28c[10];      // messages
    /* 0x2B4 */ GScamera *_2b4[2]; // camera of the scene, then the one that the render target 4 had before
    /* 0x2BC */ GSscene *_2bc;
    /* 0x2C0 */ f32 _2c0;        // acceleration of the first Wii Remote along x
    /* 0x2C4 */ f32 _2c4;        // _2c8 of the frame before
    /* 0x2C8 */ f32 _2c8;        // distance of the first Wii Remote to the sensor bar
    /* 0x2CC */ KPADStatus _2cc; // state of the first Wii Remote

    // Values of fn_800BA61C and fn_800BA7EC.
    /* 0x350 */ u32 _350_31_24 : 8;
    /* 0x350 */ u32 _350_23_16 : 8;
    /* 0x350 */ u32 _350_15_12 : 4;
    /* 0x350 */ u32 _350_11_5 : 7;
    /* 0x350 */ u32 _350_4_1 : 4;
    /* 0x350 */ u32 _350_0 : 1;
    /* 0x354 */ u32 _354_31_28 : 4;
    /* 0x354 */ u32 _354_27_20 : 8;
    /* 0x354 */ u32 _354_19_15 : 5;
    /* 0x354 */ u32 _354_14_12 : 3;
    /* 0x354 */ u32 _354_11_6 : 6;
    /* 0x354 */ u32 _354_5_3 : 3;
    /* 0x354 */ u32 _354_2 : 1;
    /* 0x354 */ u32 _354_1_0 : 2;
    /* 0x358 */ u32 _358_31_29 : 3;
    /* 0x358 */ u32 _358_28_0 : 29;
    /* 0x35C */ u32 _35c;
    /* 0x360 */ u32 _360_31_26 : 6;
    /* 0x360 */ u32 _360_25_20 : 6;
    /* 0x360 */ u32 _360_19_14 : 6;
    /* 0x360 */ u32 _360_13_8 : 6;
    /* 0x360 */ u32 _360_7_3 : 5;
    /* 0x360 */ u32 _360_2 : 1;
    /* 0x360 */ u32 _360_1_0 : 2;
    /* 0x364 */ f32 _364; // time of the last change of _368
    /* 0x368 */ bool _368;
    /* 0x369 */ u8 _unk369[0x7];

    Unk800B9E10();
};

// An element of lbl_8047CD10.
// size: 0x2
struct Unk8047CD10 {
    /* 0x0 */ u16 _0_15_2 : 14; // a row; the screen decides of which table
    /* 0x0 */ u16 _0_1_0 : 2;
};

// An element of lbl_8047CE18.
// size: 0x1
struct Unk8047CE18 {
    /* 0x0 */ u8 _0_7_1 : 7; // index of an Unk80058EA0 of lbl_8047D604
    /* 0x0 */ u8 _0_0 : 1;
};

/* 0x8047CD10 */ extern Unk8047CD10 lbl_8047CD10[132];
/* 0x8047CE18 */ extern Unk8047CE18 lbl_8047CE18[76];
/* 0x8063EED8 */ extern Unk800B9E10 *lbl_8063EED8;

GScamera *fn_800B9FF0(Unk800B9E10 *arg0, s32 index);
void fn_800BA028();
void fn_800BA2A8();
Unk800B9E10 *fn_800BA550();
void fn_800BA558(u16 screen);
u16 fn_800BA578();
u16 fn_800BA598();
void fn_800BA5B8(u16 state);
u16 fn_800BA5CC();
void fn_800BA5EC(u32 value, s32 arg1);
u32 fn_800BA600(s32 arg0);
void fn_800BA61C(u32 id, u32 value);
u32 fn_800BA7EC(u32 id);
void fn_800BA970(u16 index, s16 handle);
s16 fn_800BA98C(u16 index);
void fn_800BA9B0(u16 index, void *file);
void *fn_800BA9CC(u16 index);
void fn_800BA9F0(u16 index, u32 message);
u32 fn_800BAA0C(u16 index);
GStexture *fn_800BAA30(u32 index);
void fn_800BAAD8(u32 index, u32 width, u32 height);
void fn_800BAB90();
u8 fn_800BB9A0(s32 arg0);
s32 fn_800BB9C8(s32 row, s32 color);
u8 fn_800BB9D4(s32 arg0);
u8 fn_800BB9F0(s32 arg0);
s32 fn_800BBA14(s32 arg0);
u8 fn_800BBA60(s32 arg0);
u8 fn_800BBAE0(s32 arg0);
s32 fn_800BBB54();
s32 fn_800BD708();
s32 fn_800BE000();
void fn_800C2074();
void fn_800C21DC(s16 handle);
void fn_800C2258(s16 handle, Unk8025402C *element);
void fn_800C23B8(s16 handle, Unk8025402C *element);
void fn_800C24FC(s16 handle, Unk8025402C *element);
void fn_800C2774(s16 handle, Unk8025402C *element);
void fn_800C2874(s16 handle, Unk8025402C *element);
void fn_800C28E4(s16 handle, Unk8025402C *element);
void fn_800C2A18(s16 handle, Unk8025402C *element);
void fn_800C2CE8(s16 handle, Unk802540F8 *element);
void fn_800C2DC0(s16 handle, Unk802540F8 *element);
void fn_800C3104(s16 handle, Unk802540F8 *element);
void fn_800C322C(s16 handle, Unk802540F8 *element);
void fn_800C32F4(s16 handle, Unk802540F8 *element);
void fn_800C35C8(s16 handle, Unk802540F8 *element);
void fn_800C3948(s16 handle, Unk802540F8 *element);
void fn_800C3B7C(s16 handle, Unk802540F8 *element);
void fn_800C42C0();
void fn_800C4460(s32 key);
void fn_800C4AD4(u32 index);
void fn_800C4B54(u16 x, u16 y, u16 width, u16 height, s32 index);
Unk80036F88 *fn_800C4CF8(s32 index);
void fn_800C4D54(s32 arg0, u32 arg1, u8 arg2, Unk80058EA0_020 *arg3);
void fn_800C4E14(u32 index, GStexture *texture);
void fn_800C516C(Unk80036F88 *object);
void fn_800C51EC(Unk80036F88 *object, GStexture *arg1, GStexture *arg2, GSscene *scene, BOOL arg4);
void fn_800C54AC(BOOL arg0, f32 arg1);
void fn_800C5940();
void fn_800C5944();
