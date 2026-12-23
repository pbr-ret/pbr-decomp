#pragma once

#include <revolution/types.h>

// An element of the array of 32 at 0x8048D068.
// size: 0x3C
struct Unk8048D068 {
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01;
    /* 0x02 */ u8 _02;
    /* 0x03 */ u8 _03;
    /* 0x04 */ u16 species;
    /* 0x06 */ u8 _06;
    /* 0x07 */ u8 _07;
    /* 0x08 */ u32 _08;
    /* 0x0C */ u16 _0C;
    /* 0x0E */ u8 _0E;
    /* 0x0F */ u8 _0F;
    /* 0x10 */ u32 _10;
    /* 0x14 */ u16 _14;
    /* 0x16 */ u16 _16;
    /* 0x18 */ u8 _18;
    /* 0x19 */ u8 _19;
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u16 nickname[16];
};

// TODO The archives of the DS data, opened by fn_8016EFD8.
// size: 0xA4
class Unk8016EFCC {
public:
    Unk8016EFCC();
    s32 fn_8016EFD8(u32 narcId, const char *directory, const char *fileName);

private:
    /* 0x00 */ u8 _unk00[0xA0];
    /* 0xA0 */ s32 _A0;
};

extern Unk8016EFCC *lbl_8063F1D8;

void fn_8016F230();
void fn_8016F314();
void fn_8016F384();
u8 *fn_8016F3FC(u32 *size);
const u16 *fn_8016F628(u16 offset);
Unk8048D068 *fn_8016F634(u8 battler);
void fn_8016FA30();
void fn_8016FA44(u32 arg0);
