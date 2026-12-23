#pragma once

#include <revolution/types.h>

// The library is C code.
extern "C" {
s32 NCDSetNwc24Permission(BOOL permission);
s32 fn_802F4D18();
s32 fn_802F4FE8(s32 arg0, s32 arg1);
void fn_802F5198(void *arg0);
}
