#pragma once

#include <revolution/types.h>

// The data of "pseudo:battle/params".
// size: 0x8
struct Unk80167430 {
    /* 0x0 */ u32 _0; // result of fn_80168AFC
    /* 0x4 */ u32 _4; // result of fn_80168B0C
};

s32 fn_80167298(u16 idx, const char *name, s32 size);
s32 fn_801672A0(const char *name, s32 size, s32 arg2);
s32 fn_80167354(const char *name, void *buffer, s32 size, s32 arg3);
s32 fn_801673C4(const char *name, s32 size, s32 arg2);
s32 fn_801673D8(const char *name, void *buffer, s32 size, s32 arg3);
s32 fn_8016741C(const char *name, s32 size, s32 arg2);
s32 fn_80167430(const char *name, void *buffer, s32 size, s32 arg3);
s32 fn_8016747C(const char *name, s32 size, s32 arg2);
s32 fn_80167490(const char *name, void *buffer, s32 size, s32 arg3);
s32 fn_801674E4(u16 idx, const char *name, s32 size);
s32 fn_801675B8(u8 idx, const char *name, void *data, s32 size);
s32 fn_80167670(const char *name, s32 size);
s32 fn_80167734(const char *name, void *buffer, s32 size);
