#pragma once

#include ".unsorted/80035CB0.hpp"

#include <revolution/types.h>

// The position of a reader in the battle log.
// size: 0x24
struct Unk80170EE8 {
    /* 0x00 */ u8 *_00;
    /* 0x04 */ u8 _unk04[0x4];
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ u16 _18;
    /* 0x1A */ u8 _1A;
    /* 0x1B */ u8 _1B;
    /* 0x1C */ u8 _unk1C[0x3];
    /* 0x1F */ u8 _1F;
    /* 0x20 */ u8 _unk20[0x2];
    /* 0x22 */ u8 _22;
    /* 0x23 */ u8 _unk23[0x1];
};

// TODO Runs functions of the script of a floor (see fn_800252EC) and keeps the archive that it loads for them.
// size: 0x18
class Unk801763E4 {
public:
    Unk801763E4();
    ~Unk801763E4();

    BOOL fn_801764BC(u32 fsysId);
    BOOL fn_80176508();
    void fn_801765D0(BOOL arg0);
    // TODO Name; starts the function of the floor's script that runs the battle
    void fn_80176770(u32 floorId, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
    s32 fn_801767CC(const char *name, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
    // TODO Name; waits for the function that fn_80176770 started
    void fn_801768AC();

private:
    /* 0x00 */ bool _00; // An archive is loaded
    /* 0x04 */ u32 _04;  // Id of this archive
    /* 0x08 */ s32 _08;
    /* 0x0C */ u8 _0C[0xC];
};

// TODO Starts the script functions that show the battle, and waits for them when asked to.
// size: 0x8
class Unk80176B1C {
public:
    Unk80176B1C();
    ~Unk80176B1C();

    s32 fn_80176920(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
    void fn_801769A0(s32 thread);
    void fn_80176A10(s32 arg0, s32 arg1);
    void fn_80176B14(u8 arg0);
    void fn_80176BC8();
    void fn_80176C04();
    s32 fn_80176C84(s32 arg0, s32 arg1, BOOL wait);
    s32 fn_80176CEC(s32 arg0, s32 arg1, s32 arg2, BOOL wait);
    s32 fn_80176D58(s32 arg0, s32 arg1, s32 arg2, BOOL wait);
    s32 fn_80176DC4(s32 arg0, BOOL wait);
    s32 fn_80176E2C(s32 arg0, BOOL wait);

private:
    /* 0x0 */ s32 _0;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5;
    /* 0x6 */ u8 _6;
    /* 0x7 */ u8 _unk7[0x1];
};

int fn_80170EE8(Unk80170EE8 *arg0, Unk80035CB0 *arg1);
