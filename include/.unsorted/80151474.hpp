#pragma once

#include <revolution/types.h>

struct Unk80151474 {
    /* 0x00 */ u8 unk00[0xC4];
    /* 0xC4 */ u16 _C4;
    // size: unknown
};

/* lbl_8063D590 */ extern Unk80151474 *lbl_8063D590;

void fn_80151474();
void fn_801517F8();
BOOL fn_801531D4();
