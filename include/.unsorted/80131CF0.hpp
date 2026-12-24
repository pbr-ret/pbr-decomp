#pragma once

#include <revolution/types.h>

struct Unk80131CF0 {
    /* 0x00 */ u8 unk00[0x70];
    /* 0x70 */ u32 _70;
    // size: unknown
};

/* lbl_8063D568 */ extern Unk80131CF0 *lbl_8063D568;

void fn_80131CF0();
void fn_801332E8(u32 arg0);
void fn_80133344();
BOOL fn_8013A818(u8 arg0);
