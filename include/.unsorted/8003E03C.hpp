#pragma once

#include <revolution/types.h>

struct Unk80032E60;
struct Unk80036F88;
class Unk80390F10;
class Unk80391620;

// Owner of the Pokemon models.
// size: 0x90
struct Unk8063EA80 {
    /* 0x00 */ u32 _0;
    /* 0x04 */ Unk80390F10 *_4; // table of the models
    /* 0x08 */ Unk80391620 *_8; // table of the species
    /* 0x0C */ Unk80032E60 *_c;
    /* 0x10 */ Unk80036F88 *_10[32];

    Unk8063EA80();
};

void fn_8003E03C();
// TODO Name; frees all objects
void fn_8003E0A0();
void fn_8003E124();
void fn_8003E158();
Unk8063EA80 *fn_8003E15C();
// TODO Name; creates an object in a free place, or returns NULL
Unk80036F88 *fn_8003E1BC(Unk8063EA80 *arg0);
// TODO Name; frees the object if it is one of the 32 at _10
void fn_8003E238(Unk8063EA80 *arg0, Unk80036F88 *object);
// TODO Name; number of objects whose model comes from the fsys
s32 fn_8003E2F4(Unk8063EA80 *arg0, u32 fsysId);
void fn_8003E388(Unk8063EA80 *arg0, Unk80032E60 *arg1);
Unk80032E60 *fn_8003E42C(Unk8063EA80 *arg0);
u16 fn_8003E434(Unk8063EA80 *arg0, u32 arg1, u16 arg2);
// TODO Name; the per-frame update
void fn_8003E4B8(Unk8063EA80 *arg0, f32 deltaTime);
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
