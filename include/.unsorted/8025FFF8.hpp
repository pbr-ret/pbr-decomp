#pragma once

#include <revolution/types.h>

namespace gsapi {

// Packet that names what is transferred.
// size: 0x4C
struct Unk80260394 {
    /* 0x00 */ u16 mType;
    /* 0x02 */ u16 mSize;
    /* 0x04 */ u16 _04; // id of the transfer
    /* 0x06 */ u16 _06; // length of the name
    /* 0x08 */ u32 _08; // size of the transfer
    /* 0x0C */ char _0C[0x40];
};

} // namespace gsapi
