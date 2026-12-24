#pragma once

#include ".unsorted/8022D72C.hpp"

#include <revolution/types.h>

struct Unk8002A3F4;

namespace GSscript {

// A script. The name is the RTTI name of the base class of AppScript.
// size: 0x98C
class Tiga {
public:
    /* 0x000 */ u8 _unk0[0x914];
    /* 0x914 */ Unk8002A3F4 *_914;
    /* 0x918 */ u8 _unk918[0x28];
    /* 0x940 */ s32 _940;
    // The pointer to the vtable is at 0x988
    /* 0x944 */ u8 _unk944[0x48];

    // TODO Name; runs a function of the script, with argCount arguments
    s32 fn_8022A2B4(s32 function, Unk8022DD34 *args, s32 argCount, s32 arg3);
    // TODO Name; returns the id of a function of the script
    s32 fn_8022D02C(const char *name);
};

} // namespace GSscript
