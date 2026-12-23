#pragma once

#include <revolution/types.h>

struct Unk800F8AC4 {
    /* 0x00 */ u8 unk00[0xCC];
    /* 0xCC */ u32 _CC;
    // size: unknown
};

/* lbl_8063D530 */ extern Unk800F8AC4 *lbl_8063D530;

void fn_800F8B04();
void fn_80101C18();
