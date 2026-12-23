#pragma once

#include <revolution/types.h>

struct Unk8013A930 {
    /* 0x000 */ u32 _00;
    /* 0x004 */ u8 unk004[0x680];
    /* 0x684 */ u32 _684;
    /* 0x688 */ u8 unk688[0x50];
    /* 0x6D8 */ u32 _6D8;
    /* 0x6DC */ u32 _6DC;
    // size: unknown
};

/* lbl_8063EFA8 */ extern Unk8013A930 *lbl_8063EFA8;

void fn_8013A930();
