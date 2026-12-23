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

// An entry of Unk80169268.
// size: 0x8, followed by the message and, 4-byte aligned, the next entry
struct Unk80169268Entry {
    /* 0x0 */ u32 _0; // UNK_80169268_MAGIC
    /* 0x4 */ u32 _4; // size of the message
    /* 0x8 */ u8 _8[];
};

// The buffer sent as "pseudo:fight/wcompack_chain": messages waiting to be sent, one after the other.
// size: 0xC, followed by the entries
struct Unk80169268 {
    /* 0x0 */ u32 _0; // UNK_80169268_MAGIC
    /* 0x4 */ u32 _4; // number of entries
    /* 0x8 */ u32 _8; // number of entries the receiver has read
    /* 0xC */ u8 _C[];
};

const u32 UNK_80169268_MAGIC = 'PBRC';

s32 fn_80169268(void *message, u32 size);
void fn_801693B0(void *arg0, void *arg1);
void fn_801694A0();
u32 fn_8016950C(Unk8016950C *arg0);
void fn_80169560(Unk8016950C *arg0, Unk8016950C *arg1);
s32 fn_801696B8(u32 arg0, Unk8016950C *arg1, s32 arg2);
