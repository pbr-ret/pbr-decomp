#pragma once

#include "gs/GScolor.hpp"

#include <revolution.h>

namespace eftseq {

// Name known from RTTI (instances for float, GSvec, GScolor<unsigned char> and GScolor<float>).
// size: 0x1C + 2 * sizeof(T)
template <typename T>
class AnimNode {
public:
    // The offsets are those of the instances for float and GScolor<unsigned char>.
    /* 0x00 */ u32 _00;
    /* 0x04 */ T _04;
    /* 0x08 */ T _08;
    /* 0x0C */ T *_0c;
    /* 0x10 */ f32 _10;
    /* 0x14 */ f32 _14;
    /* 0x18 */ u32 _18;
    /* 0x1C */ u32 _1c;

    AnimNode();

    // TODO Name; the update moves *out from from to to in duration, with the easing curve chosen by easing (0 to 8)
    BOOL fn_8005033C(const T &from, const T &to, T *out, u32 easing, f32 duration);
    // TODO Name; stops the animation without touching the animated value
    void fn_80050388();

    // vtable pointer: 0x20
    // TODO Name; the per-frame update, returns whether the animated value was written
    /* 0x8 */ virtual BOOL fn_80050394(f32 deltaTime);
};

// Name known from RTTI.
// size: 0x60
class AnimNodeShake : public AnimNode<f32> {
public:
    /* 0x24 */ f32 _24;
    /* 0x28 */ s32 _28;
    /* 0x2C */ s32 _2c;
    /* 0x30 */ f32 _30;
    /* 0x34 */ u8 _34;
    /* 0x35 */ u8 _35;
    /* 0x38 */ f32 _38;
    /* 0x3C */ AnimNode<f32> _3c;

    AnimNodeShake();

    // TODO Name; arg0 is doubled and divides the duration arg6
    BOOL fn_80050E7C(s32 arg0, f32 *arg1, u32 arg2, u8 arg3, u8 arg4, f32 arg5, f32 arg6);

    /* 0x8 */ virtual BOOL fn_80050394(f32 deltaTime);
};

// Name known from RTTI.
// size: 0xC0
class AnimNodeSpring : public AnimNode<f32> {
public:
    /* 0x24 */ f32 _24;
    /* 0x28 */ f32 _28;
    /* 0x2C */ f32 _2c;
    /* 0x30 */ f32 _30;
    /* 0x34 */ f32 _34;
    /* 0x38 */ f32 _38;
    /* 0x3C */ AnimNode<f32> _3c;
    /* 0x60 */ AnimNodeShake _60;

    AnimNodeSpring();

    // TODO Name; starts _3c for arg5, then _60 for arg6
    BOOL fn_80051134(s32 arg0, f32 *arg1, u32 arg2, BOOL arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8);

    /* 0x8 */ virtual BOOL fn_80050394(f32 deltaTime);
};

} // namespace eftseq

extern "C" {
void fn_80050BE0(u8 *p);
}
