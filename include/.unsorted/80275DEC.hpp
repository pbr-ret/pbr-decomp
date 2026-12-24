#pragma once

#include <revolution/types.h>

// The library is C code.
extern "C" {
BOOL ProbeBarnacle(s32 chan, u32 dev, u32 *revision);
}
