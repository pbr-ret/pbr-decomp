#pragma once

#include <revolution/types.h>
#include <revolution/wpad.h>

// The library is C code.
extern "C" {
void ResultCallback(s32 chan, s32 result);
void fn_802B2D4C(s32 chan, s32 result);
void fn_802B2EBC(s32 chan, s32 result);
void fn_802B2FFC(s32 chan, s32 result);
void fn_802B3034(s32 chan, s32 result);
s32 fn_802B306C(s32 chan, void *data, u16 length, u16 offset, WPADCallback callback);
s32 fn_802B341C(s32 chan, void *data, u16 length, u16 offset, WPADCallback callback);
s32 WPADReadMemoryAsync(s32 chan, void *data, u16 length, u32 address, WPADCallback callback);
s32 fn_802B363C(s32 chan, void *data, u16 length, u32 address, WPADCallback callback);
s32 fn_802B3708(s32 chan, u16 **title);
void fn_802B37A8(const u16 *title);
}
