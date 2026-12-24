#pragma once

#include <revolution/types.h>

struct Unk801581B8 {
    /* 0x00 */ u8 unk00[0x1C];
    /* 0x1C */ u8 _1C;
    // size: unknown
};

/* lbl_8063D5A0 */ extern Unk801581B8 *lbl_8063D5A0;

void fn_801581B8();
void fn_80158208(s32 arg0, const u16 *arg1, u8 arg2);
void fn_801582DC();
void fn_80158364();
BOOL fn_80158438();
