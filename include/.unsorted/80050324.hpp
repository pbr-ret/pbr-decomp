#pragma once

#include "gs/GScolor.hpp"
#include "gs/GSmath.hpp"

#include <revolution.h>
#include <revolution/kpad.h>

class GSobject;
struct Unk80058FD4;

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

// The buttons to go to from a button of Unk800513B8, by id. 0 is none.
// size: 0x8
struct Unk80051FB4 {
    /* 0x0 */ u16 mUp;
    /* 0x2 */ u16 mLeft;
    /* 0x4 */ u16 mRight;
    /* 0x6 */ u16 mDown;
};

// size: 0x28
struct Unk800513B8_228 {
    Unk800513B8_228() {}

    /* 0x00 */ GSvec2 mCorners[4];
    /* 0x20 */ Unk80051FB4 mLinks;
};

// TODO The buttons of a menu, by id, with the pointers of the Wii Remotes.
// size: 0x11C8
class Unk800513B8 {
public:
    Unk800513B8();
    ~Unk800513B8();

    // TODO Name: draws the pointers and their trails.
    void fn_800514A8();
    // TODO Name: draws a pointer at a position.
    void fn_8005183C(GSvec2 *position, u8 alpha);
    // TODO Name: updates and returns the position of the pointer of a Wii Remote on the screen.
    GSvec2 fn_80051954(u8 channel);
    // TODO Name: sets the corners of a button.
    void fn_80051AC0(u32 id, Unk80058FD4 *quad);
    // TODO Name: gives the corners of a button.
    void fn_80051B14(u32 id, Unk80058FD4 *quad);
    // TODO Name: returns the id of the button under the pointer of a Wii Remote, or 0.
    int fn_80051B68(int channel);
    // TODO Name: returns whether a point is in the quadrilateral of 4 corners.
    BOOL fn_80051BEC(GSvec2 *point, GSvec2 *corners);
    // TODO Name: reads the first Wii Remote and returns the distance to the sensor bar.
    f32 fn_80051CEC();
    // TODO Name: reads the first Wii Remote and returns the acceleration along x.
    f32 fn_80051E3C();
    // TODO Name: sets the links of a button.
    void fn_80051F90(u32 id, int up, int left, int right, int down);
    // TODO Name: returns the links of a button.
    Unk80051FB4 *fn_80051FB4(u32 id);
    // TODO Name: adds a position to the trail of a pointer.
    void fn_80051FD4(GSvec2 *position, u8 channel);

private:
    /* 0x000 */ GSvec2 mPositions[2];
    /* 0x010 */ s32 _010;
    /* 0x014 */ GSvec2 mTrails[2][8];
    /* 0x094 */ KPADStatus _094;
    /* 0x118 */ u8 _unk118[0x110];
    /* 0x228 */ Unk800513B8_228 mButtons[100];
};

void fn_80054158();
void fn_800541AC();

// TODO Loads and shows one of four scenes.
// size: 0x78
class Unk80475338 {
public:
    /* 0x00 */ u8 _unk00[0x3C];
    /* 0x3C */ GSobject *_3c;
    /* 0x40 */ u8 _unk40[0x38];

    // TODO Name: frees the current scene, then loads the scene arg0, 0 to 3.
    void fn_80054A34(int arg0);
    // TODO Name: shows the scene that fn_80054A34 loaded.
    void fn_80054E58();
    // TODO Name: frees the scene.
    void fn_80055064();
    // TODO Name: returns the object of the scene.
    GSobject *fn_80055278();
};

/* 0x80475338 */ extern Unk80475338 lbl_80475338;
