#pragma once

#include <revolution/types.h>

struct BoxPokemon;

struct Unk80151474 {
    /* 0x00 */ u8 unk00[0xC4];
    /* 0xC4 */ u16 _C4;
    // size: unknown
};

/* lbl_8063D590 */ extern Unk80151474 *lbl_8063D590;

u32 fn_80155784(u8 *places, u8 slot, u8 side);
void fn_801558F0(u32 arg0, BoxPokemon *boxMon);
