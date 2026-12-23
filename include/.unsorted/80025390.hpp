#pragma once

#include ".unsorted/8022D72C.hpp"

#include <revolution/types.h>

// Name known from RTTI; derives from GSscript::Tiga.
// size: 0xAA0
class AppScript {
public:
    /* 0x000 */ u8 _unk0[0x9A0];
    // Where the commands convert a value to a string
    /* 0x9A0 */ char _9A0[0x100];
};

BOOL fn_80027ECC();
// TODO Name; writes the value to buffer and returns it
char *fn_800283B0(Unk8022DD34 *value, char *buffer);

// Out of line in unit 800284B0 as fn_8002A570.
inline char *toString(Unk8022DD34 *value, char *buffer) {
    if (value->_0 == 3) {
        return value->_4.asString;
    }
    return fn_800283B0(value, buffer);
}
