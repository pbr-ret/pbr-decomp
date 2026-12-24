#pragma once

#include <revolution/mem.h>
#include <revolution/types.h>

// Results of the MP library. Names from the strings of fn_8025E518.
enum {
    MP_RESULT_OK                     = 0,
    MP_RESULT_FATAL_ERROR            = -1,
    MP_RESULT_ILLEGAL_STATE          = -236,
    MP_RESULT_BUSY                   = -237,
    MP_RESULT_NOT_ALLOWED            = -238,
    MP_RESULT_NOT_ENOUGH_RESOURCE    = -239,
    MP_RESULT_NOT_ENOUGH_MEMORY      = -240,
    MP_RESULT_ALREADY_IN_USE         = -250,
    MP_RESULT_ILLEGAL_PARAMETER      = -255,
    MP_RESULT_CLOSED                 = -256,
    MP_RESULT_WD_CLOSED              = 0x80008000,
    MP_RESULT_WD_ILLEGAL_PARAMETER   = 0x80008001,
    MP_RESULT_WD_UNAVAILABLE_COMMAND = 0x80008002,
    MP_RESULT_WL_FAILURE             = 0x80008003,
    MP_RESULT_WD_INSUFFICIENT_BUFFER = 0x80008004,
    MP_RESULT_WD_FAIL_IOBUF          = 0x80008005,
    MP_RESULT_WD_ALREADY_IN_USE      = 0x80008006,
};

void fn_8025E348();
u32 fn_8025E370();
u32 fn_8025E3D4();
void fn_8025E40C(MEMHeapHandle heap);
void *fn_8025E414(u32 size, s32 align);
void *fn_8025E474(u32 size);
void *fn_8025E47C(u32 size);
void fn_8025E4D0(void *block);
char *fn_8025E4E8();
char *fn_8025E518(s32 result);
char *fn_8025E6C0(u32 code);
u16 fn_8025E78C(const void *data, s32 size);
u16 *fn_8025E7D8(u16 *dst, const u16 *src, s32 count);
s32 fn_8025E80C(const u16 *str1, const u16 *str2, s32 count);
