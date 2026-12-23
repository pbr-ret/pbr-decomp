#pragma once

#include <revolution/types.h>

// A chunk of a file read by CChank.
// size: unknown
struct Unk8022494CChunk {
    /* 0x00 */ char mTag[4];
    /* 0x04 */ u32 mSize; // includes this header
    /* 0x08 */ s32 mIndex;
};

// The header of a file read by CChank. The chunks follow it.
// size: 0x10
struct Unk8022494CHeader {
    /* 0x00 */ char mTag[4];
    /* 0x04 */ u32 mSize; // of the whole file
    /* 0x08 */ u8 _unk08[0x8];
};

// Finds the chunks of a file in memory. The name is from its RTTI.
// size: 0x10
class CChank {
private:
    /* 0x00 */ const Unk8022494CHeader *mFile;
    /* 0x04 */ const Unk8022494CChunk *mEnd;
    /* 0x08 */ s32 mCount; // number of chunks

public:
    /* 0x0C */ // vtable
    CChank();
    virtual ~CChank();

    const Unk8022494CChunk *fn_80224964(const char *tag, s32 index);
    bool fn_80224A00(const Unk8022494CHeader *file, const char *tag);
};
