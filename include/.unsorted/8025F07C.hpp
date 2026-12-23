#pragma once

#include <revolution/types.h>

namespace gsapi {

// Packet of types 12 and 13.
// size: 0x6
struct Unk8025F134 {
    /* 0x0 */ u16 mType;
    /* 0x2 */ u16 mSize;
    /* 0x4 */ u16 _4; // id of the transfer
};

} // namespace gsapi
