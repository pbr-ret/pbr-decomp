#pragma once

#include ".unsorted/8022910C.hpp"

#include <revolution/types.h>

// size: 0xAA0
struct Unk80025390 : public Unk80228A54 {
    Unk80025390();

    void fn_800254EC(u32 fsysId, u32 fileId);
    bool fn_80027B4C(char *buffer, s32 size, const char *format, Unk8022898C *args); // like snprintf

    /* 0x98C */ u32 _98C; // id of the archive of the script
    /* 0x990 */ u32 _990; // id of the script file
    /* 0x994 */ u32 _994;
    /* 0x998 */ u8 _unk998[0x108]; // passed to fn_80032E60 by the constructor
};

BOOL fn_80027ECC();
