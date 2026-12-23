#pragma once

#include <revolution/types.h>

struct Unk80058EA0;

// size: 0x196C
struct Unk80165894 {
    /* 0x0000 */ u8 _unk0[0x84C];
    /* 0x084C */ u32 _84C;
    /* 0x0850 */ u8 _unk850[0x4];
    /* 0x0854 */ u32 _854;
    /* 0x0858 */ u32 _858;
    /* 0x085C */ u32 _85C;
    /* 0x0860 */ s32 _860;
    /* 0x0864 */ u8 _unk864[0x1018];
    /* 0x187C */ BOOL _187C;
    /* 0x1880 */ Unk80058EA0 *_1880;
    /* 0x1884 */ u8 _unk1884[0xE8];
};

u32 fn_80166AB4(Unk80165894 *arg0);
u32 fn_80166ABC(Unk80165894 *arg0);
u32 fn_80166AC4(Unk80165894 *arg0);
u32 fn_80166ACC(Unk80165894 *arg0);
void fn_80166C3C(Unk80165894 *arg0, const void *arg1);
Unk80058EA0 *fn_80166D20(Unk80165894 *arg0);
s32 fn_80166D44(Unk80165894 *arg0);
