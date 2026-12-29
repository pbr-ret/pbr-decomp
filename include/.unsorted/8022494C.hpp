#pragma once

#include <revolution/types.h>

// The header of a block of a script file. The data of the block follows it.
// size: 0x10
struct Unk80224964 {
    // Name
    /* 0x0 */ char _0[4];
    // Size, with the header
    /* 0x4 */ s32 _4;
    // Index among the blocks of the same name
    /* 0x8 */ s32 _8;
    /* 0xC */ u8 _unkC[0x4];
    /* 0x10 */ u8 _10[];
};

// The blocks of a script file. The name comes from the RTTI.
// size: 0x10
class CChank {
public:
    // The file, or NULL
    /* 0x0 */ u8 *_0;
    // The end of the file
    /* 0x4 */ u8 *_4;
    // Number of blocks
    /* 0x8 */ s32 _8;

    // vtable pointer: 0xC
    /* 0x08 */ virtual ~CChank();
};

// TODO Name; the block with a name of four letters and an index, or NULL
Unk80224964 *fn_80224964(CChank *blocks, const char *name, s32 index);
