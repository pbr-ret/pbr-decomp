#pragma once

#include <revolution/types.h>

// Watches whether the controllers in use are connected, and stops the game when one is missing.
// size: 0x20
struct Unk8000748C {
    /* 0x00 */ u8 _00;  // whether the check is on
    /* 0x01 */ u8 _01;  // whether some floors turn the check off
    /* 0x02 */ u8 _02;  // whether the game is stopped
    /* 0x04 */ u16 _04; // number of checks in a row that found a controller missing
    /* 0x06 */ u8 _06;  // set by fn_800074D4 for one check
    /* 0x08 */ u8 _unk08[0x4];
    /* 0x0C */ u16 _0C; // bit n: controller n is in use
    /* 0x10 */ u32 _10; // volumes to turn down; bit 0: sound groups 0 and 1, bit 1: group 5
    /* 0x14 */ f32 _14; // volume of groups 0 and 1 before the stop
    /* 0x18 */ f32 _18; // volume of group 5 before the stop
    /* 0x1C */ f32 _1C;

    Unk8000748C();

    BOOL fn_800075D0();
    void fn_8000764C();
    void fn_800077C0();
    void fn_800077CC();
    void fn_80007890(BOOL resume);
};

void fn_8000748C();
void fn_800074C0();
void fn_800074D4();
void fn_800074E8();
void fn_80007500();
void fn_80007524(s32 channel, BOOL inUse);
void fn_80007564(u8 v);
u32 fn_80007578(u32 v);
