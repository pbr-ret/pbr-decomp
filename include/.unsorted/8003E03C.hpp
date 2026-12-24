#pragma once

#include <revolution/types.h>

struct Unk80032E60;
struct Unk80036F88;

// size: 0x90
struct Unk8063EA80 {
    /* 0x00 */ u8 _unk0[0xC];
    /* 0x0C */ Unk80032E60 *_c;
    /* 0x10 */ u8 _unk10[0x80];
};

void fn_8003E158();
Unk8063EA80 *fn_8003E15C();
// TODO Name; creates a model in a free entry of _10, or returns NULL
Unk80036F88 *fn_8003E1BC(Unk8063EA80 *arg0);
// TODO Name; frees the object if it is one of the 32 at _10
void fn_8003E238(Unk8063EA80 *arg0, Unk80036F88 *object);
void fn_8003E388(Unk8063EA80 *arg0, Unk80032E60 *arg1);
Unk80032E60 *fn_8003E42C(Unk8063EA80 *arg0);
u16 fn_8003E434(Unk8063EA80 *arg0, u32 arg1, u16 arg2);
// TODO Name; index of the table row for a species, or -1
s32 fn_8003E544(Unk8063EA80 *arg0, u16 species, u8 arg2, u32 arg3);
// TODO Name; a size class (0 to 6) of the species, or -1
s32 fn_8003E610(Unk8063EA80 *arg0, u16 species);
// TODO Name; a value of the species that fn_80039718 compares with 100 to 2000, or -1
s32 fn_8003E660(Unk8063EA80 *arg0, u16 species);
// TODO Name; fsys id of the model of a species, or 0
u32 fn_8003E698(Unk8063EA80 *arg0, u16 species, u8 arg2, u16 arg3);
// TODO Name; file id of the model of a species, or 0
u32 fn_8003E6E0(Unk8063EA80 *arg0, u16 species, u8 arg2, u8 arg3, u16 arg4);
// TODO Name; index of the node of a species that has the role kind, or -1
s32 fn_8003E750(Unk8063EA80 *arg0, u16 species, s32 kind, u8 arg3, u8 arg4);
// TODO Name; index of the animation of a species that has the role kind
u32 fn_8003E7C4(Unk8063EA80 *arg0, u16 species, s32 kind, u8 arg3, u8 arg4);
