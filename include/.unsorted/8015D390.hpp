#pragma once

#include <revolution/types.h>

// Object returned by fn_8015F690.
// size: >= 0x50
struct Unk8015F690 {
    /* 0x00 */ u8 _unk00[0x48];
    /* 0x48 */ s32 _48;
    /* 0x4C */ s32 _4c;
};

Unk8015F690 *fn_8015F690();
void fn_8015F758(f64 arg0);
f64 fn_8015F7A0();
void fn_80161164();
