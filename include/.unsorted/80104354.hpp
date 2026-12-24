#pragma once

#include <revolution/types.h>

class GScamera;
class GSobject;
class GSscene;
struct Unk8015F6E0;

// size: 0x4
class HomeButtonListener {
public:
    // vtable pointer: 0x0
    /* 0x08 */ virtual void fn_80116344() = 0;
    /* 0x0C */ virtual void fn_80116358() = 0;
};

// The object of the main menu. The layouts of 801166F8 and 8009C1A8 read it too.
// size: 0x320
class menuRootMenu : public HomeButtonListener {
public:
    // The layouts and their handles.
    /* 0x004 */ void *_004[32];
    /* 0x084 */ s16 _084[32];
    /* 0x0C4 */ s32 _0c4; // index of the callbacks given to fn_80253F6C, or -1
    /* 0x0C8 */ u32 _0c8;
    /* 0x0CC */ u32 _0cc;
    /* 0x0D0 */ u32 _0d0;
    /* 0x0D4 */ u32 _0d4;
    /* 0x0D8 */ Unk8015F6E0 *_0d8;
    /* 0x0DC */ u32 _0dc; // state
    /* 0x0E0 */ u8 _0e0;
    /* 0x0E1 */ u8 _0e1;
    /* 0x0E2 */ u8 _0e2;
    /* 0x0E3 */ u8 _unk0E3[0x5];
    /* 0x0E8 */ u8 _0e8;
    /* 0x0EC */ u32 _0ec;
    /* 0x0F0 */ GSscene *_0f0;
    /* 0x0F4 */ GSscene *_0f4;
    /* 0x0F8 */ GSobject *_0f8;
    /* 0x0FC */ GScamera *_0fc;
    /* 0x100 */ u32 _100;
    /* 0x104 */ bool _104;
    /* 0x108 */ u32 _108;
    /* 0x10C */ u32 _10c;
    /* 0x110 */ s32 _110; // frames left
    /* 0x114 */ u32 _114;
    /* 0x118 */ u32 _118;
    /* 0x11C */ u32 _11c;
    /* 0x120 */ u32 _120;
    /* 0x124 */ u16 _124;
    /* 0x126 */ u16 _126;
    /* 0x128 */ u16 _128;
    /* 0x12A */ u16 _12a;
    /* 0x12C */ u16 _12c;
    /* 0x12E */ u8 _unk12E[0x37];
    /* 0x165 */ u8 _165;
    /* 0x166 */ u8 _166;
    /* 0x167 */ u8 _167;
    /* 0x168 */ u16 _168[48];
    /* 0x1C8 */ u16 _1c8;
    /* 0x1CA */ u16 _1ca[16];
    /* 0x1EA */ u8 _1ea;
    /* 0x1EB */ u8 _1eb;
    /* 0x1EC */ u8 _unk1EC[0x22];
    /* 0x20E */ u16 _20e;
    /* 0x210 */ f64 _210;
    /* 0x218 */ f64 _218;
    /* 0x220 */ u16 _220_15 : 1;
    /* 0x220 */ u16 _220_14 : 1;
    /* 0x220 */ u16 _220_13 : 1;
    /* 0x220 */ u16 _220_12 : 1;
    /* 0x220 */ u16 _220_11 : 1;
    /* 0x220 */ u16 _220_10 : 1;
    /* 0x220 */ u16 _220_9 : 1;
    /* 0x220 */ u16 _220_8 : 1;
    /* 0x220 */ u16 _220_7 : 1;
    /* 0x220 */ u16 _220_6_5 : 2;
    /* 0x220 */ u16 _220_4 : 1;
    /* 0x220 */ u16 _220_3_0 : 4;
    /* 0x222 */ u8 _unk222[0xC];
    /* 0x22E */ u16 _22e[21];
    /* 0x258 */ u8 _unk258[0xC8];

    // vtable pointer: 0x0
    /* 0x08 */ virtual void fn_80116344();
    /* 0x0C */ virtual void fn_80116358();
    void fn_8011636C();
    void fn_801163A0();
    void fn_801166A4(u16 layout, u32 arg1);
};

/* 0x8041AAC8 */ extern u16 lbl_8041AAC8[10][6];
/* 0x8063D540 */ extern menuRootMenu *lbl_8063D540;

void fn_80104354();
void fn_80115F6C();
void fn_80116684();
