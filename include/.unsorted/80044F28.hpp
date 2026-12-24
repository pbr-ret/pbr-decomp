#pragma once

#include "gs/GSmath.hpp"

#include <revolution/types.h>

struct Unk80036F88;

// The object reached through _04 of an Unk80044F28.
// TODO Probably an Unk80036F88: fn_80045B00 returns this pointer for 0x80 to 0x83, and fn_800475DC
// reads 0x51C of the result.
// size: >= 0x51E
struct Unk8000BCB0 {
    /* 0x000 */ u8 _unk000[0x51C];
    /* 0x51C */ u16 _51c;
};

// A place on the field.
// size: 0x44
struct Unk80044F28 {
    /* 0x00 */ u8 _unk00[0x4];
    /* 0x04 */ Unk8000BCB0 *_04;
    /* 0x08 */ u8 _unk08[0x3C];
};

// size: 0x16C
struct Unk8063EAB8 {
    /* 0x000 */ s32 _000;
    /* 0x004 */ u8 _unk004[0x8];
    /* 0x00C */ Unk80044F28 _00C[4];
    /* 0x11C */ u8 _unk11C[0x50];
};

Unk8063EAB8 *fn_80045590();
void fn_800456BC(Unk8063EAB8 *arg0);
void fn_80045728(Unk8063EAB8 *arg0, s32 arg1, Unk80036F88 *arg2, Unk80036F88 *arg3, Unk80036F88 *arg4);
void fn_8004577C(Unk8063EAB8 *arg0, s32 index, u16 arg2, s32 arg3, s32 arg4, const u8 *arg5);
Unk80036F88 *fn_80045B00(const Unk8063EAB8 *arg0, s32 arg1, s32 arg2);
// TODO Name; both give the position and the yaw of a place on the field, or return FALSE
BOOL fn_80045B88(Unk8063EAB8 *arg0, u32 index, GSvec *position, f32 *yaw);
BOOL fn_80045C18(Unk8063EAB8 *arg0, s32 index, GSvec *position, f32 *yaw, BOOL arg4);
void fn_80045CFC(Unk8063EAB8 *arg0, s32 arg1);
void fn_800463B4(Unk8063EAB8 *arg0);
void fn_80046458(Unk8063EAB8 *arg0);
void fn_800464B0(Unk8063EAB8 *arg0, u8 arg1, s32 arg2);
void fn_80046860(Unk8063EAB8 *arg0);
void fn_80046928(Unk8063EAB8 *arg0, u8 arg1, s32 arg2);
// TODO Name; index is the place of the object, 0 to 3
void fn_80046F00(Unk8063EAB8 *arg0, s32 index, BOOL arg2);
void fn_80046F9C(Unk8063EAB8 *arg0, BOOL arg1);
void fn_800470B4(Unk8063EAB8 *arg0, s32 arg1);
void fn_8004746C(Unk8063EAB8 *arg0);
