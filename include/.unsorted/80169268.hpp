#pragma once

#include <revolution/types.h>

// A message and the five blocks sent with it. fn_80169560 packs them one after the other behind a copy of the
// structure, in which the pointers become offsets.
// size: 0x30
struct Unk8016950C {
    /* 0x00 */ u32 _00;
    /* 0x04 */ u8 _04;
    /* 0x05 */ u8 _05;
    /* 0x06 */ u8 _06;
    /* 0x07 */ u8 _07;
    /* 0x08 */ void *_08;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ void *_10;
    /* 0x14 */ u32 _14;
    /* 0x18 */ void *_18;
    /* 0x1C */ u32 _1C;
    /* 0x20 */ void *_20;
    /* 0x24 */ u32 _24;
    /* 0x28 */ void *_28;
    /* 0x2C */ u32 _2C;
};

void fn_801694A0();
s32 fn_801696B8(u32 arg0, Unk8016950C *arg1, s32 arg2);
