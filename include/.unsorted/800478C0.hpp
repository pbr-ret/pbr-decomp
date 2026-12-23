#pragma once

#include ".unsorted/80048728.hpp"

#include <revolution/types.h>

// Playing effect sequence.
// size: 0x38
class Unk800478E4 {
public:
    /* 0x00 */ u32 _00; // flags, bit 0: in use
    /* 0x04 */ u8 _unk04[0x4];
    /* 0x08 */ u32 _08; // number of elements of _30
    /* 0x0C */ f32 _0c;
    /* 0x10 */ u8 _unk10[0x8];
    /* 0x18 */ f32 _18;
    /* 0x1C */ f32 _1c;
    /* 0x20 */ u32 _20;
    /* 0x24 */ Unk80048728 *_24;
    /* 0x28 */ u8 _unk28[0x4];
    /* 0x2C */ void *_2c;
    /* 0x30 */ void **_30;
    /* 0x34 */ void *_34;

    Unk800478E4();
    ~Unk800478E4();

    void fn_80047AA8();
    void fn_80048350(f32 deltaTime);
};
