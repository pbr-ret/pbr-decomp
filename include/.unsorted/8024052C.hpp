#pragma once

#include "gs/GSmath.hpp"
#include "gs/render/GSrenderTarget.hpp"

#include <revolution/gx.h>

class GScamera;

// The render target with id 2, built by fn_8024052C.
// size: 0x1D0
class Unk80242A00 : public GSrenderTarget {
public:
    using GSrenderTarget::_c;

    /* 0x020 */ s32 _20;
    /* 0x024 */ GScamera *_24;
    /* 0x028 */ u8 _unk28[0x11];
    /* 0x039 */ u8 _39;
    /* 0x03A */ u8 _unk3a[0x2A];
    /* 0x064 */ GScamera *_64;
    /* 0x068 */ u8 _unk68[0x11];
    /* 0x079 */ u8 _79;
    /* 0x07A */ u8 _unk7a[0x2E];
    /* 0x0A8 */ s32 _a8;
    /* 0x0AC */ f32 _ac;
    /* 0x0B0 */ f32 _b0;
    /* 0x0B4 */ f32 _b4;
    /* 0x0B8 */ f32 _b8;
    /* 0x0BC */ f32 _bc;
    /* 0x0C0 */ f32 _c0;
    /* 0x0C4 */ GXColor _c4;
    /* 0x0C8 */ u32 _c8;
    /* 0x0CC */ u8 _unkcc[0x104];

    // TODO Name; the only camera to draw with
    void setCamera(GScamera *camera) {
        _20 = 0;
        _c = reinterpret_cast<u32>(camera);
    }

    // TODO Name; sets _20, except to 2 while the word at 0xA4 is 0: _20 is then reset and FALSE returned
    BOOL fn_80242A00(s32 arg0);
    // TODO Name; sets the viewport of camera index, clamped to the screen, and the bytes at 0x39 and 0x3A
    void fn_80242A3C(s32 index, u8 arg1, u8 arg2, f32 x, f32 y, f32 w, f32 h);
    // TODO Name; fills the viewport of camera index, the whole screen for some values of _20
    void fn_80242B88(u16 index, f32 *x, f32 *y, f32 *w, f32 *h);
    // TODO Name; fills the viewport of camera index, scaled to the screen
    void fn_80242BF4(u16 index, f32 *x, f32 *y, f32 *w, f32 *h);
    // TODO Name; takes two points on the borders of the screen, in the 0 to 1 range
    void fn_80242CD0(const GSvec2 *arg0, const GSvec2 *arg1);
    // TODO Name; sets _c8 to 1
    void fn_80243538(u16 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5);

    // TODO The type of GSrenderTarget::_c is not settled: the placeholder
    // code stores cameras and other values in it.
    GScamera *getCamera(u32 index) {
        return _20 == 0 ? reinterpret_cast<GScamera *>(_c) : (index == 0 ? _24 : _64);
    }
};
