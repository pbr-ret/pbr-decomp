#pragma once

#include ".unsorted/800559D4.hpp"

#include <revolution/types.h>

class GScamera;
class GSobject;
class GSscene;
struct Unk8015F6E0;

// Told by fn_8000A0F0 when the HOME menu opens and what it returns.
// size: 0x4
class HomeButtonListener {
public:
    // vtable pointer: 0x0
    /* 0x08 */ virtual void fn_80116344(s32 channel) = 0;
    /* 0x0C */ virtual void fn_80116358(s32 arg0, BOOL arg1) = 0;
};

// The object of the main menu. The layouts of 801166F8 and 8009C1A8 read it too.
//
// TODO The constructor was probably inline, but splits.txt has its code at the start of 801166F8, so it is defined
// there.
//
// size: 0x320
class menuRootMenu : public HomeButtonListener {
public:
    // The layouts and their handles: 0 and 14 have the four saves, 13 the choice between a new game and a saved one,
    // 1 the main menu, 2 to 6 and 10 to 12 its submenus, 7 the back button, 8 the arrows of the lists, 9 the title,
    // 15 to 17 yes and no, 18 and 19 for fn_8009C1A8, 20 to 22 the lists of state 0xE5, 23, 24 and 31 the details of
    // a line, 25 a notice, 26 arrows, 27 the two answers to a message, 28 the total of Poke Coupons, 29 the pointers,
    // 30 for fn_8011B19C.
    /* 0x004 */ void *_004[32];
    /* 0x084 */ s16 _084[32];
    /* 0x0C4 */ s32 _0c4; // index of the callbacks given to fn_80253F6C, or -1
    /* 0x0C8 */ Unk8015F6E0 *_0c8[4];
    /* 0x0D8 */ Unk8015F6E0 *_0d8;
    // The state of the menu, for fn_80106128, fn_80105298, fn_8011B19C (0x5F to 0x82), fn_8009C1A8 (0x83 to 0x8D and
    // 0x96 to 0xE3) and fn_8011A970 (0x281 to 0x2A0).
    /* 0x0DC */ u32 _0dc;
    /* 0x0E0 */ u8 _0e0;
    /* 0x0E1 */ u8 _0e1;
    /* 0x0E2 */ u8 _0e2;
    /* 0x0E3 */ u8 _unk0E3[0x5];
    /* 0x0E8 */ bool _0e8; // last value given to fn_80114A70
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
    /* 0x114 */ u32 _114; // animation of _0f8: 1 idle, 2 talk, 3 point, 4 greetings, 0xFFFFFFFF once it is finished
    /* 0x118 */ u32 _118; // help message
    /* 0x11C */ u32 _11c; // title message
    /* 0x120 */ u32 _120;
    /* 0x124 */ u16 _124;
    /* 0x126 */ u16 _126;
    /* 0x128 */ u16 _128;
    /* 0x12A */ u16 _12a;
    /* 0x12C */ u16 _12c;
    /* 0x12E */ u16 _12e[22]; // the _15a entries that fn_801150AC found, then 0xFFFF
    /* 0x15A */ u16 _15a;
    /* 0x15C */ u8 _15c;
    /* 0x15D */ u8 _15d;
    /* 0x160 */ u32 _160;
    /* 0x164 */ u8 _164;
    /* 0x165 */ u8 _165;
    /* 0x166 */ u8 _166;
    /* 0x167 */ u8 _167;
    /* 0x168 */ u16 _168[48];
    /* 0x1C8 */ u16 _1c8; // number of _168 entries
    /* 0x1CA */ u16 _1ca[16];
    /* 0x1EA */ u8 _1ea;
    /* 0x1EB */ u8 _1eb;  // number of _1ca entries
    /* 0x1EC */ u16 _1ec; // frames left
    /* 0x1EE */ u8 _unk1EE[0x1E];
    /* 0x20C */ u16 _20c; // index in lbl_8041AB10
    /* 0x20E */ u16 _20e; // message without talk
    /* 0x210 */ f64 _210; // time at which the state started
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
    /* 0x224 */ u32 _224;
    /* 0x228 */ u16 _228;
    /* 0x22A */ u16 _22a;
    /* 0x22C */ u16 _22c;
    /* 0x22E */ u16 _22e[21];
    /* 0x258 */ u32 _258;
    /* 0x25C */ u32 _25c;
    /* 0x260 */ Unk80058EA0_548 _260; // copied from the save
    /* 0x318 */ u16 _318;

    void fn_80114A70(bool visible);
    void fn_80114B5C();
    void fn_80114CDC();
    void fn_80114D94();
    void fn_80114F50();
    BOOL fn_80114FCC();
    void fn_8011563C(u32 arg0);
    void fn_80115A38();
    void fn_80115C44();
    void fn_80115D8C(GSobject *object, u16 animId);
    BOOL fn_80115E3C();
    void fn_80115ECC(s8 animId);
    void fn_80115FAC();
    BOOL fn_801162BC();
    // vtable pointer: 0x0
    /* 0x08 */ virtual void fn_80116344(s32 channel);
    /* 0x0C */ virtual void fn_80116358(s32 arg0, BOOL arg1);
    void fn_8011636C();
    void fn_801163A0();
    void fn_80116688(s32 layout, u32 arg1);
    void fn_801166A4(u16 layout, u32 arg1);
    menuRootMenu();
};

/* 0x8041AAC8 */ extern u16 lbl_8041AAC8[3][6];
/* 0x8063D540 */ extern menuRootMenu *lbl_8063D540;
/* 0x8063EF48 */ extern Unk80058EA0 *lbl_8063EF48; // the record that fn_8011B19C works on

void fn_80104354();
void fn_801043E0();
void fn_80105190();
void fn_80105298();
void fn_80106128(f32 arg0);
void fn_80114790();
void fn_80114B34(GSobject *object, bool visible);
void fn_801150AC();
void fn_80115F6C();
void fn_801163C8();
void fn_80116434();
void fn_801164A0();
void fn_80116518();
void fn_80116684();
