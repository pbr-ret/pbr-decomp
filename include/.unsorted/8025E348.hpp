#pragma once

#include <revolution/mem.h>
#include <revolution/types.h>

void fn_8025E348();
u32 fn_8025E370();
void fn_8025E40C(MEMHeapHandle heap);
void *fn_8025E414(u32 size, u16 align);
void *fn_8025E474(u32 size);
void *fn_8025E47C(u32 size);
void fn_8025E4D0(void *block);
char *fn_8025E4E8();
u16 fn_8025E78C(const void *data, s32 size);
u16 *fn_8025E7D8(u16 *dst, const u16 *src, s32 count);
s32 fn_8025E80C(const u16 *str1, const u16 *str2, s32 count);
