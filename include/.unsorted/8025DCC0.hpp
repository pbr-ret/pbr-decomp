#pragma once

#include <revolution/types.h>

u32 fn_8025DCC0(const u16 *data, s32 size);

// Stream cipher for packets, chained on the previous word and closed by a checksum.
// size: 0xC
class Unk8025DD34 {
public:
    void fn_8025DD0C(u32 seed);
    u32 fn_8025DD14();
    void fn_8025DD34(u16 key);
    void fn_8025DD3C(u16 seed);
    u16 fn_8025DD44(const u16 *src, u16 size, u16 *dst, u16 dstSize);
    u16 fn_8025DE44(const u16 *src, u16 *dst, s32 size);

    /* 0x0 */ u32 _0; // state of the generator fn_8025DD14
    /* 0x4 */ u8 _unk4[0x4];
    /* 0x8 */ u16 _8; // previous word of the encrypted packet
    /* 0xA */ u16 _A; // key
};
