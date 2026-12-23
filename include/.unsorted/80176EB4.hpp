#pragma once

#include <revolution/types.h>

s32 fn_80176EB4(u16 *dst, const u16 *src, u32 maxLength);
// TODO Name; converts a text of at most length characters, terminator included, and returns the number of characters
u32 fn_80177080(u16 *dst, const void *src, u32 length);
s32 fn_8017714C(char *dst, const u16 *src, s32 size);
s32 fn_8017722C(char *dst, const u16 *src, s32 size);
