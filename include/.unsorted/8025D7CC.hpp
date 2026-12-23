#pragma once

#include <revolution/types.h>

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

    /* 0x00 */ u8 *_00;
    /* 0x04 */ u8 *_04;
    /* 0x08 */ u8 *_08;
    /* 0x0C */ u8 *_0C;
    /* 0x10 */ u8 *_10;
    /* 0x14 */ u8 *_14;
    /* 0x18 */ s32 _18;
    /* 0x1C */ s32 _1C;
};
