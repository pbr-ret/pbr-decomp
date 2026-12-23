#pragma once

#include <revolution/types.h>

struct Unk80151474 {
    /* 0x00 */ u8 unk00[0xC4];
    /* 0xC4 */ u16 _C4;
    // size: unknown
};

/* lbl_8063D590 */ extern Unk80151474 *lbl_8063D590;

void *fn_80155784(u8 *arg0, int arg1, int arg2);
