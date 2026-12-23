#pragma once

#include <revolution/types.h>

// Header of a packet in the buffer of Unk8025D7CC.
// size: 0x8, followed by the data
struct Unk8025D808 {
    /* 0x0 */ u8 mMagic; // 0x77, cleared by Dispose
    /* 0x1 */ u8 _1;
    /* 0x2 */ u16 _2; // size of the packet with its header, 8-byte aligned
    /* 0x4 */ u16 mSize;
    /* 0x6 */ u16 _6; // offset of the data from the end of the header, always 0
    /* 0x8 */ u8 mData[];
};

// Ring buffer of packets with an 8-byte header. Peek, Next and Dispose come from the "...: Bad Magic" strings.
// size: 0x20
class Unk8025D7CC {
public:
    void fn_8025D7CC(void *buffer, u32 size);
    s32 fn_8025D7F8();
    s32 fn_8025D800();
    void *fn_8025D808(u16 size, u8 arg1);
    void *Peek(u16 *size, u8 *arg1);
    void *Next(u16 *size, u8 *arg1);
    s32 Dispose();

    /* 0x00 */ u8 *_00; // start of the buffer
    /* 0x04 */ u8 *_04; // end of the buffer
    /* 0x08 */ u8 *_08; // oldest packet, the next one Dispose removes
    /* 0x0C */ u8 *_0C; // next packet Next returns
    /* 0x10 */ u8 *_10; // where the next packet is written
    /* 0x14 */ u8 *_14; // end of the last packet before the wrap, or of the buffer
    /* 0x18 */ s32 _18;
    /* 0x1C */ s32 _1C;
};
