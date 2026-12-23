#pragma once

#include <revolution/types.h>

// Header of a block of PacketAlloc. The blocks follow each other in the buffer and neighbours are linked.
// size: 0x20, followed by the data
struct Unk8025D404 {
    /* 0x00 */ Unk8025D404 *mNext;
    /* 0x04 */ u32 _04;  // always 0xD185
    /* 0x08 */ u32 _08;  // size of the block with its header
    /* 0x0C */ u32 _0C;  // size asked for, or size of the data of a free block
    /* 0x10 */ BOOL _10; // in use
    /* 0x14 */ Unk8025D404 *mPrev;
    /* 0x18 */ u16 mTag;
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u32 _1C;
};

// Best-fit allocator over a buffer of blocks with a 0x20-byte header. Class and method names come from the
// "PacketAlloc::..." strings.
// size: 0x10
class PacketAlloc {
public:
    void fn_8025D3B8(void *buffer, u32 size);
    void *fn_8025D404(u32 size, u16 tag);
    u32 AllocSize(void *ptr);
    u16 Tag(void *ptr);
    void Free(void *ptr);

    /* 0x0 */ Unk8025D404 *_0; // first block
    /* 0x4 */ void *_4;        // end of the buffer
    /* 0x8 */ s32 _8;          // "nblocks" in the messages of Free
    /* 0xC */ s32 _C;          // "allocated" in the messages of Free
};
