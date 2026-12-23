#pragma once

#include <revolution/types.h>

u32 fn_8025E370();
void *fn_8025E414(u32 size, u32 align);
void *fn_8025E474(u32 size);
u16 *fn_8025E7D8(u16 *dst, const u16 *src, s32 count);

extern "C" {
void fn_8025E4D0(void *block);

// TODO Replace with proper imports
void fn_8025E47C(u32 a);
}
