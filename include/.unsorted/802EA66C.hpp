#pragma once

#include <revolution/nand.h>

// The library is C code.
extern "C" {
s32 fn_802EA66C(u32 reqBlocks, u32 reqInodes, u32 *answer, NANDCallback callback, NANDCommandBlock *block);
}
