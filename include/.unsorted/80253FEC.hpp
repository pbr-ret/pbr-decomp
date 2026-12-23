#pragma once

#include <revolution/types.h>

// The part of an element that fn_8025402C reads.
// size: >= 0xA
struct Unk8025402C {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u8 _2;
    /* 0x3 */ u8 _3;
    /* 0x4 */ u8 _4;
    /* 0x5 */ u8 _5;
    /* 0x6 */ u8 _unk6[0x2];
    /* 0x8 */ s16 _8;
};

// An element of a layout, read by fn_802540F8.
// size: >= 0x58
struct Unk802540F8 {
    /* 0x00 */ u8 _unk00[0x8];
    /* 0x08 */ u32 _08;
    /* 0x0C */ Unk8025402C _0c;
    /* 0x16 */ u8 _unk16[0x22];
    // The x of the four corners, then their y.
    /* 0x38 */ f32 _38[8];
};
