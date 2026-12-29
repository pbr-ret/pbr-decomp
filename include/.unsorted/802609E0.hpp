#pragma once

#include <revolution/types.h>

namespace gsapi {

// Packet of types 3 and 4.
// size: >= 0x10
struct Unk80260FA0 {
    /* 0x00 */ u16 mType;
    /* 0x02 */ u16 mSize;
    /* 0x04 */ u16 _04; // id of the transfer
    /* 0x06 */ u16 _06; // size of the data
    /* 0x08 */ u32 _08;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ u8 mData[];
};

} // namespace gsapi
